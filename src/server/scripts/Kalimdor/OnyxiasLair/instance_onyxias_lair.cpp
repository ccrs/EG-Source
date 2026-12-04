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
#include "CellImpl.h"
#include "GameObject.h"
#include "GridNotifiersImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <map>
#include <queue>

enum OnyxiasLairInstanceMisc
{
    SPELL_ERUPTION = 17731,

    GO_WHELP_SPAWNER = 176510,

    CRITERIA_MANY_WHELPS_10_PLAYER = 12565,
    CRITERIA_MANY_WHELPS_25_PLAYER = 12568,
    CRITERIA_DEEP_BREATH_10_PLAYER = 12566,
    CRITERIA_DEEP_BREATH_25_PLAYER = 12569,

    GROUP_ERUPTION = 1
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

            void OnGameObjectCreate(GameObject* go) override
            {
                InstanceScript::OnGameObjectCreate(go);

                if (IsLavaFissure(go))
                {
                    _lavaFissures.emplace(go->GetGUID(), 0);
                    return;
                }

                if (go->GetEntry() != GO_WHELP_SPAWNER)
                    return;

                if (Creature* whelp = go->SummonCreature(NPC_WHELP, go->GetPosition(), TEMPSUMMON_CORPSE_DESPAWN))
                {
                    whelp->AI()->DoZoneInCombat();
                    ++_manyWhelpsCounter;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                InstanceScript::OnGameObjectRemove(go);

                if (IsLavaFissure(go))
                    _lavaFissures.erase(go->GetGUID());
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type == DATA_ONYXIA && state == IN_PROGRESS)
                    SetBossState(DATA_SHE_DEEP_BREATH_MORE, IN_PROGRESS);
                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_ONYXIA_PHASE:
                        if (data != PHASE_BREATH)
                            break;

                        _manyWhelpsHandleIt = false;
                        _manyWhelpsCounter = 0;
                        _scheduler.Schedule(10s, [this](TaskContext /*context*/)
                        {
                            _manyWhelpsHandleIt = _manyWhelpsCounter >= 50;
                        });
                        break;
                    case DATA_SHE_DEEP_BREATH_MORE:
                        if (data == IN_PROGRESS)
                            _sheDeepBreathMore = true;
                        else if (data == FAIL)
                            _sheDeepBreathMore = false;
                        break;
                    default:
                        break;
                }
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                if (type != DATA_FLOOR_ERUPTION_GUID)
                    return;

                _eruptingFissures = _lavaFissures;
                _eruptionQueue.push(data);
                _scheduler.CancelGroup(GROUP_ERUPTION);
                _scheduler.Schedule(2500ms, GROUP_ERUPTION, [this](TaskContext context)
                {
                    ObjectGuid fissureGuid = _eruptionQueue.front();
                    std::map<ObjectGuid, uint32>::iterator itr = _eruptingFissures.find(fissureGuid);
                    if (itr != _eruptingFissures.end())
                    {
                        uint32 const depth = itr->second;
                        do
                        {
                            if (GameObject* fissure = instance->GetGameObject(fissureGuid))
                            {
                                fissure->SendCustomAnim(fissure->GetGoAnimProgress());
                                fissure->CastSpell(fissure, SPELL_ERUPTION, CastSpellExtraArgs().SetOriginalCaster(GetObjectGuid(DATA_ONYXIA)));

                                std::list<GameObject*> nearbyObjects;
                                Trinity::GameObjectInRangeCheck check(fissure->GetPositionX(), fissure->GetPositionY(), fissure->GetPositionZ(), 15.0f);
                                Trinity::GameObjectListSearcher<Trinity::GameObjectInRangeCheck> searcher(fissure, nearbyObjects, check);
                                Cell::VisitGridObjects(fissure, searcher, SIZE_OF_GRIDS);
                                for (GameObject* nearbyObject : nearbyObjects)
                                {
                                    if (!IsLavaFissure(nearbyObject))
                                        continue;

                                    std::map<ObjectGuid, uint32>::iterator nearbyItr = _eruptingFissures.find(nearbyObject->GetGUID());
                                    if (nearbyItr == _eruptingFissures.end() || nearbyItr->second)
                                        continue;

                                    nearbyItr->second = depth + 1;
                                    _eruptionQueue.push(nearbyObject->GetGUID());
                                }
                            }

                            _eruptingFissures.erase(fissureGuid);
                            _eruptionQueue.pop();
                            if (_eruptionQueue.empty())
                                break;

                            fissureGuid = _eruptionQueue.front();
                            itr = _eruptingFissures.find(fissureGuid);
                        } while (itr != _eruptingFissures.end() && itr->second == depth);
                    }

                    if (!_eruptionQueue.empty())
                        context.Repeat(1s);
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
            std::map<ObjectGuid, uint32> _lavaFissures;
            std::map<ObjectGuid, uint32> _eruptingFissures;
            std::queue<ObjectGuid> _eruptionQueue;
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
