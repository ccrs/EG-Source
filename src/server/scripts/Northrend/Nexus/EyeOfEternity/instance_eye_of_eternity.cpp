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

#include "eye_of_eternity.h"
#include "AreaBoundary.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"

static Position const AlexstraszaSpawnPosition(854.551f, 1225.31f, 300.083f, 0.0f);
static Position const AlexstraszaOutroPosition(788.0663f, 1276.097f, 246.92046f, 2.489155f);

static ObjectData const EyeOfEternityCreatures[] =
{
    { NPC_MALYGOS, DATA_MALYGOS },
    { NPC_ALEXSTRASZA_BUNNY, DATA_ALEXSTRASZA_BUNNY_GUID },
    { NPC_ALEXSTRASZAS_GIFT, DATA_GIFT_BOX_BUNNY_GUID },
    { NPC_WORLD_TRIGGER_LARGE_AOI, DATA_WORLD_TRIGGER },
    { NPC_ALEXSTRASZA, DATA_ALEXSTRASZA },
    { 0, 0 }
};

static ObjectData const EyeOfEternityGameObjects[] =
{
    { GO_NEXUS_RAID_PLATFORM, DATA_PLATFORM },
    { GO_FOCUSING_IRIS_10, DATA_FOCUSING_IRIS },
    { GO_FOCUSING_IRIS_25, DATA_FOCUSING_IRIS },
    { GO_HEART_OF_MAGIC_10, DATA_HEART_OF_MAGIC },
    { GO_HEART_OF_MAGIC_25, DATA_HEART_OF_MAGIC },
    { 0, 0 }
};

BossBoundaryData const boundaries =
{
    { DATA_MALYGOS_EVENT, new CircleBoundary(Position(754.362f, 1301.609985f), 280.0) }
};

class instance_eye_of_eternity : public InstanceMapScript
{
public:
    instance_eye_of_eternity() : InstanceMapScript(EoEScriptName, 616) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_eye_of_eternity_InstanceMapScript(map);
    }

    struct instance_eye_of_eternity_InstanceMapScript : public InstanceScript
    {
        instance_eye_of_eternity_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _pokeInTheEyeValid(false)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadBossBoundaries(boundaries);
            LoadObjectData(EyeOfEternityCreatures, EyeOfEternityGameObjects);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (GetBossState(DATA_MALYGOS_EVENT) == DONE)
                player->CastSpell(player, SPELL_SUMMON_RED_DRAGON_BUDDY, true);
        }

        void OnPlayerLeave(Player* player) override
        {
            if (!player->IsAlive())
                player->SetControlled(false, UNIT_STATE_ROOT);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type != DATA_MALYGOS_EVENT)
                return true;

            switch (state)
            {
                case FAIL:
                    SummonIfMissing(_exitPortalGUID, GO_EXIT_PORTAL, _exitPortalPosition, _exitPortalRotation);
                    RestorePlatform();
                    _scheduler.Schedule(1s, [this](TaskContext context)
                    {
                        if (Creature* alexstraszaBunny = GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                            alexstraszaBunny->CastSpell(alexstraszaBunny, SPELL_DESPAWN_DRAKES, true);

                        if (context.GetRepeatCounter() < 4)
                            context.Repeat(1s);
                    });
                    break;
                case NOT_STARTED:
                    RestorePlatform();
                    break;
                case IN_PROGRESS:
                    _pokeInTheEyeValid = instance->GetPlayersCountExceptGMs() <= (instance->Is25ManRaid() ? 20u : 8u);
                    break;
                case DONE:
                    _scheduler.Schedule(2s, [this](TaskContext /*context*/)
                    {
                        if (GameObject* heartOfMagic = GetGameObject(DATA_HEART_OF_MAGIC))
                            heartOfMagic->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                    })
                    .Schedule(10s, [this](TaskContext /*context*/)
                    {
                        if (Creature* alexstraszaBunny = GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                            if (Creature* alexstrasza = alexstraszaBunny->SummonCreature(NPC_ALEXSTRASZA, AlexstraszaSpawnPosition, TEMPSUMMON_MANUAL_DESPAWN))
                                alexstrasza->AI()->SetData(DATA_START_ALEXSTRASZA_OUTRO, 1);
                    });
                    break;
                default:
                    break;
            }

            return true;
        }

        bool CheckAchievementCriteriaMeet(uint32 criteriaId, Player const* source, Unit const* target, uint32 miscValue1) override
        {
            switch (criteriaId)
            {
                case CRITERIA_A_POKE_IN_THE_EYE_10:
                case CRITERIA_A_POKE_IN_THE_EYE_25:
                    return _pokeInTheEyeValid;
                default:
                    return InstanceScript::CheckAchievementCriteriaMeet(criteriaId, source, target, miscValue1);
            }
        }

        void Update(uint32 diff) override
        {
            _scheduler.Update(diff);
        }

        void RestorePlatform()
        {
            GameObject* platform = GetGameObject(DATA_PLATFORM);
            if (!platform)
                return;

            platform->SetDestructibleState(GO_DESTRUCTIBLE_INTACT, nullptr, true);
            platform->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED, nullptr, true);
        }

        void SummonIfMissing(ObjectGuid const& guid, uint32 entry, Position const& position, QuaternionData const& rotation)
        {
            if (instance->GetGameObject(guid))
                return;

            if (Creature* alexstraszaBunny = GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                alexstraszaBunny->SummonGameObject(entry, position, rotation, 0s, GO_SUMMON_TIMED_DESPAWN);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_NEXUS_RAID_PLATFORM:
                    if (GetBossState(DATA_MALYGOS_EVENT) != DONE)
                        break;

                    _scheduler.Schedule(0s, [this](TaskContext /*context*/)
                    {
                        if (GameObject* platform = GetGameObject(DATA_PLATFORM))
                            platform->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);

                        if (GameObject* iris = GetGameObject(DATA_FOCUSING_IRIS))
                            iris->Delete();

                        if (GameObject* exitPortal = instance->GetGameObject(_exitPortalGUID))
                            exitPortal->Delete();

                        instance->SetZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_DEFAULT, LIGHT_OBSCURE_ARCANE_RUNES, 5ms);

                        if (Creature* giftBoxBunny = GetCreature(DATA_GIFT_BOX_BUNNY_GUID))
                        {
                            if (!instance->GetGameObject(_postKillExitPortalGUID))
                                giftBoxBunny->SummonGameObject(GO_EXIT_PORTAL, MalygosExitPortalPostKillPosition, QuaternionData::fromEulerAnglesZYX(MalygosExitPortalPostKillPosition.GetOrientation(), 0.0f, 0.0f), 0s, GO_SUMMON_TIMED_DESPAWN);

                            if (!GetGameObject(DATA_HEART_OF_MAGIC))
                                if (GameObject* heartOfMagic = giftBoxBunny->SummonGameObject(instance->Is25ManRaid() ? GO_HEART_OF_MAGIC_25 : GO_HEART_OF_MAGIC_10, MalygosHeartOfMagicPosition, QuaternionData(), 0s))
                                    heartOfMagic->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                        }

                        if (!GetCreature(DATA_ALEXSTRASZA))
                            if (Creature* alexstraszaBunny = GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                                alexstraszaBunny->SummonCreature(NPC_ALEXSTRASZA, AlexstraszaOutroPosition, TEMPSUMMON_MANUAL_DESPAWN);
                    });
                    break;
                case GO_FOCUSING_IRIS_10:
                case GO_FOCUSING_IRIS_25:
                    if (go->GetSpawnId())
                    {
                        _focusingIrisPosition = go->GetPosition();
                        _focusingIrisRotation = go->GetLocalRotation();
                    }
                    break;
                case GO_EXIT_PORTAL:
                    if (!go->GetSpawnId() && GetBossState(DATA_MALYGOS_EVENT) == DONE)
                    {
                        _postKillExitPortalGUID = go->GetGUID();
                        break;
                    }

                    _exitPortalGUID = go->GetGUID();
                    if (go->GetSpawnId())
                    {
                        _exitPortalPosition = go->GetPosition();
                        _exitPortalRotation = go->GetLocalRotation();
                    }
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (unit->GetTypeId() != TYPEID_PLAYER)
                return;

            GameObject* platform = GetGameObject(DATA_PLATFORM);
            if (!platform || platform->GetDestructibleState() != GO_DESTRUCTIBLE_DESTROYED)
                return;

            unit->SetControlled(true, UNIT_STATE_ROOT);
        }

        void ProcessEvent(WorldObject* /*obj*/, uint32 eventId, WorldObject* /*invoker*/) override
        {
            switch (eventId)
            {
                case EVENT_FOCUSING_IRIS:
                    if (GetBossState(DATA_MALYGOS_EVENT) != NOT_STARTED)
                        return;

                    if (Creature* alexstraszaBunny = GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                        alexstraszaBunny->CastSpell(alexstraszaBunny, SPELL_IRIS_OPENED);

                    _scheduler.Schedule(7s, [this](TaskContext /*context*/)
                    {
                        if (GameObject* iris = GetGameObject(DATA_FOCUSING_IRIS))
                            iris->Delete();
                    });

                    if (Creature* malygos = GetCreature(DATA_MALYGOS))
                        malygos->AI()->DoAction(ACTION_LAND_ENCOUNTER_START);

                    if (GameObject* exitPortal = instance->GetGameObject(_exitPortalGUID))
                        exitPortal->Delete();
                    break;
                case EVENT_DESTROY_PLATFORM:
                    if (GetBossState(DATA_MALYGOS_EVENT) != IN_PROGRESS)
                        return;

                    if (GameObject* platform = GetGameObject(DATA_PLATFORM))
                        platform->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);
                    break;
                default:
                    break;
            }
        }

        void SetData(uint32 data, uint32 /*value*/) override
        {
            switch (data)
            {
                case DATA_RESPAWN_IRIS:
                    SummonIfMissing(GetObjectGuid(DATA_FOCUSING_IRIS), instance->Is25ManRaid() ? GO_FOCUSING_IRIS_25 : GO_FOCUSING_IRIS_10, _focusingIrisPosition, _focusingIrisRotation);
                    break;
            }
        }

    private:
        ObjectGuid _exitPortalGUID;
        ObjectGuid _postKillExitPortalGUID;
        Position _focusingIrisPosition;
        Position _exitPortalPosition;
        QuaternionData _focusingIrisRotation;
        QuaternionData _exitPortalRotation;
        TaskScheduler _scheduler;
        bool _pokeInTheEyeValid;
    };
};

void AddSC_instance_eye_of_eternity()
{
    new instance_eye_of_eternity();
}
