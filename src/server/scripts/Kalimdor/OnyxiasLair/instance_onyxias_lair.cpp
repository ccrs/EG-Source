/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "onyxias_lair.h"
#include "AreaBoundary.h"
#include "GameObject.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MapUtils.h"
#include "ScriptMgr.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <map>

enum OnyxiasLairInstanceMisc
{
    SPELL_ERUPTION = 17731,

    GO_WHELP_SPAWNER = 176510,

    CRITERIA_MANY_WHELPS_10_PLAYER = 12565,
    CRITERIA_MANY_WHELPS_25_PLAYER = 12568,
    CRITERIA_DEEP_BREATH_10_PLAYER = 12566,
    CRITERIA_DEEP_BREATH_25_PLAYER = 12569,

    GROUP_MANY_WHELPS = 1,
    GROUP_ERUPTION
};

static BossBoundaryData const OnyxiasLairBoundaries =
{
    { DATA_ONYXIA, new CircleBoundary(Position(-34.3697f, -212.3296f), 100.0) }
};

static ObjectData const OnyxiasLairCreatures[] =
{
    { NPC_ONYXIA, DATA_ONYXIA },
    { 0, 0 }
};

class instance_onyxias_lair : public InstanceMapScript
{
    public:
        instance_onyxias_lair() : InstanceMapScript(OnyxiasLairScriptName, 249) { }

        struct instance_onyxias_lair_InstanceMapScript : public InstanceScript
        {
            instance_onyxias_lair_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _manyWhelpsCounter(0), _manyWhelpsHandleIt(false), _sheDeepBreathMore(true)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadBossBoundaries(OnyxiasLairBoundaries);
                LoadObjectData(OnyxiasLairCreatures, nullptr);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                InstanceScript::OnCreatureCreate(creature);

                if (creature->GetEntry() != NPC_WHELP)
                    return;

                creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                if (creature->IsSummon() && creature->ToTempSummon()->GetSummonerGUID().IsGameObject())
                    _hatchedWhelps.insert(creature->GetGUID());
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                InstanceScript::OnGameObjectCreate(go);

                if (IsLavaFissure(go))
                {
                    _lavaFissureReadyTimes.emplace(go->GetGUID(), 0);
                    return;
                }

                if (go->GetEntry() != GO_WHELP_SPAWNER)
                    return;

                ++_manyWhelpsCounter;
                _whelpSpawners.insert(go->GetGUID());
                _scheduler.Async([this, spawnerGuid = go->GetGUID()]
                {
                    if (GameObject* spawner = instance->GetGameObject(spawnerGuid))
                        spawner->CastSpell(nullptr, SPELL_SUMMON_ONYXIA_WHELP);
                });
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                InstanceScript::OnGameObjectRemove(go);

                if (IsLavaFissure(go))
                    _lavaFissureReadyTimes.erase(go->GetGUID());
                else if (go->GetEntry() == GO_WHELP_SPAWNER)
                    _whelpSpawners.erase(go->GetGUID());
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type != DATA_ONYXIA)
                    return true;

                switch (state)
                {
                    case IN_PROGRESS:
                        _scheduler.CancelGroup(GROUP_MANY_WHELPS);
                        _manyWhelpsHandleIt = false;
                        _sheDeepBreathMore = true;
                        break;
                    case NOT_STARTED:
                        _scheduler.CancelGroup(GROUP_ERUPTION);
                        for (ObjectGuid const& spawnerGuid : _whelpSpawners)
                            if (GameObject* spawner = instance->GetGameObject(spawnerGuid))
                                spawner->DespawnOrUnsummon();
                        _whelpSpawners.clear();
                        for (ObjectGuid const& whelpGuid : _hatchedWhelps)
                            if (Creature* whelp = instance->GetCreature(whelpGuid))
                                whelp->DespawnOrUnsummon();
                        _hatchedWhelps.clear();
                        break;
                    case DONE:
                        _scheduler.CancelGroup(GROUP_ERUPTION);
                        break;
                    default:
                        break;
                }
                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_ONYXIA_LIFTOFF:
                        _manyWhelpsCounter = 0;
                        _scheduler.Schedule(10s, GROUP_MANY_WHELPS, [this](TaskContext /*context*/)
                        {
                            _manyWhelpsHandleIt = _manyWhelpsCounter >= 50;
                        });
                        break;
                    case DATA_SHE_DEEP_BREATH_MORE:
                        if (data == FAIL)
                            _sheDeepBreathMore = false;
                        break;
                    default:
                        break;
                }
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                uint32* readyTime = Trinity::Containers::MapGetValuePtr(_lavaFissureReadyTimes, data);
                GameObject const* hitFissure = instance->GetGameObject(data);
                if ((type != DATA_LAVA_FISSURE_ROAR && type != DATA_LAVA_FISSURE_ERUPTION) || !readyTime || *readyTime > GameTime::GetGameTimeMS() || !hitFissure)
                    return;

                *readyTime = GameTime::GetGameTimeMS() + hitFissure->GetGOInfo()->trap.cooldown * IN_MILLISECONDS;
                _scheduler.Schedule(type == DATA_LAVA_FISSURE_ERUPTION ? 1s : 0s, GROUP_ERUPTION, [this, data](TaskContext /*context*/)
                {
                    GameObject* fissure = instance->GetGameObject(data);
                    if (!fissure)
                        return;

                    fissure->SendCustomAnim(fissure->GetGoAnimProgress());
                    fissure->CastSpell(fissure, SPELL_ERUPTION, CastSpellExtraArgs().SetOriginalCaster(GetObjectGuid(DATA_ONYXIA)));
                });
            }

            bool CheckAchievementCriteriaMeet(uint32 criteriaId, Player const* /*source*/, Unit const* /*target*/, uint32 /*miscValue1*/) override
            {
                switch (criteriaId)
                {
                    case CRITERIA_MANY_WHELPS_10_PLAYER:
                    case CRITERIA_MANY_WHELPS_25_PLAYER:
                        return _manyWhelpsHandleIt;
                    case CRITERIA_DEEP_BREATH_10_PLAYER:
                    case CRITERIA_DEEP_BREATH_25_PLAYER:
                        return _sheDeepBreathMore;
                    default:
                        return false;
                }
            }

            void Update(uint32 diff) override
            {
                _scheduler.Update(diff);
            }

        private:
            static bool IsLavaFissure(GameObject const* go)
            {
                return go->GetGoType() == GAMEOBJECT_TYPE_TRAP && go->GetGOInfo()->trap.spellId == SPELL_ERUPTION;
            }

            TaskScheduler _scheduler;
            std::map<ObjectGuid, uint32> _lavaFissureReadyTimes;
            GuidSet _hatchedWhelps;
            GuidSet _whelpSpawners;
            uint32 _manyWhelpsCounter;
            bool _manyWhelpsHandleIt;
            bool _sheDeepBreathMore;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_onyxias_lair_InstanceMapScript(map);
        }
};

void AddSC_instance_onyxias_lair()
{
    new instance_onyxias_lair();
}
