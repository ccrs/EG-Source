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

#include "halls_of_stone.h"
#include "AreaBoundary.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MapUtils.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TaskScheduler.h"
#include <string_view>
#include <unordered_map>

enum HOSInstanceMisc
{
    EVENT_BRANN_ACHIEVEMENT_FAIL = 20645,

    GROUP_TRIBUNAL_WIPE_CHECK = 1,
    GROUP_SJONNIR_WIPE_CHECK
};

ObjectData const creatureData[] =
{
    { NPC_KRYSTALLUS,               DATA_KRYSTALLUS             },
    { NPC_MAIDEN_OF_GRIEF,          DATA_MAIDEN_OF_GRIEF        },
    { NPC_SJONNIR_THE_IRONSHAPER,   DATA_SJONNIR_THE_IRONSHAPER },
    { NPC_DARK_MATTER,              DATA_DARK_MATTER            },
    { 0,                            0                           } // END
};

ObjectData const gameObjectData[] =
{
    { GO_KADDRAK,               DATA_GO_KADDRAK             },
    { GO_MARNAK,                DATA_GO_MARNAK              },
    { GO_ABEDNEUM,              DATA_GO_ABEDNEUM            },
    { GO_TRIBUNAL_CONSOLE,      DATA_GO_TRIBUNAL_CONSOLE    },
    { GO_TRIBUNAL_SKY_FLOOR,    DATA_GO_SKY_FLOOR           },
    { GO_TRIBUNAL_CHEST,        DATA_GO_TRIBUNAL_CHEST      },
    { GO_TRIBUNAL_CHEST_HERO,   DATA_GO_TRIBUNAL_CHEST      },
    { GO_SJONNIR_DOOR,          DATA_GO_SJONNIR_DOOR        },
    { GO_SJONNIR_CONSOLE,       DATA_GO_SJONNIR_CONSOLE     },
    { 0,                        0                           } // END
};

BossBoundaryData const boundaries =
{
    { DATA_TRIBUNAL_OF_AGES, new CircleBoundary(Position(909.745f, 345.068f), 120.0f) },
    { DATA_SJONNIR_THE_IRONSHAPER, new RectangleBoundary(1206.56f, 1341.4185f, 579.9434f, 753.9599f) }
};

static std::unordered_map<std::string_view, uint32> const HallsOfStoneActors =
{
    { "HoSTribunalKaddrak", DATA_KADDRAK },
    { "HoSTribunalKaddrakEye", DATA_KADDRAK_EYE },
    { "HoSTribunalKaddrakTribunalEye", DATA_KADDRAK_TRIBUNAL_EYE },
    { "HoSTribunalMarnak", DATA_MARNAK },
    { "HoSTribunalMarnakEye", DATA_MARNAK_EYE },
    { "HoSTribunalMarnakTriggerEye", DATA_MARNAK_TRIGGER_EYE },
    { "HoSTribunalAbedneum", DATA_ABEDNEUM },
    { "HoSTribunalAbedneumEye", DATA_ABEDNEUM_EYE },
    { "HoSTribunalAbedneumTriggerEye", DATA_ABEDNEUM_TRIGGER_EYE },
    { "HoSTribunalController", DATA_TRIBUNAL_OF_THE_AGES },
    { "HoSTribunalProtectorStalker", DATA_PROTECTOR_STALKER },
    { "HoSTribunalStormcallerStalker", DATA_STORMCALLER_STALKER },
    { "HoSTribunalCustodianStalker", DATA_CUSTODIAN_STALKER },
    { "HoSTribunalBrann", DATA_BRANN_TRIBUNAL },
    { "HoSTribunalLightningConstruct1", DATA_LIGHTNING_CONSTRUCT_1 },
    { "HoSTribunalLightningConstruct2", DATA_LIGHTNING_CONSTRUCT_2 },
    { "HoSTribunalLightningConstruct3", DATA_LIGHTNING_CONSTRUCT_3 },
    { "HoSSjonnirBrann", DATA_BRANN_SJONNIR }
};

class instance_halls_of_stone : public InstanceMapScript
{
    public:
        instance_halls_of_stone() : InstanceMapScript(HoSScriptName, 599) { }

        struct instance_halls_of_stone_InstanceMapScript : public InstanceScript
        {
            instance_halls_of_stone_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _brannSpankinNew(true)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadBossBoundaries(boundaries);
                LoadObjectData(creatureData, gameObjectData);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                InstanceScript::OnCreatureCreate(creature);

                if (uint32 const* type = Trinity::Containers::MapGetValuePtr(HallsOfStoneActors, creature->GetStringId(StringIdType::Spawn)))
                    AddObject(creature, *type, true);
            }

            void OnCreatureRemove(Creature* creature) override
            {
                InstanceScript::OnCreatureRemove(creature);

                if (uint32 const* type = Trinity::Containers::MapGetValuePtr(HallsOfStoneActors, creature->GetStringId(StringIdType::Spawn)))
                    AddObject(creature, *type, false);
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                InstanceScript::OnGameObjectCreate(go);

                switch (go->GetEntry())
                {
                    case GO_TRIBUNAL_CHEST:
                    case GO_TRIBUNAL_CHEST_HERO:
                        if (GetBossState(DATA_TRIBUNAL_OF_AGES) == DONE)
                            go->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                        break;
                    case GO_SJONNIR_DOOR:
                        go->SetGoState(GetBossState(DATA_SJONNIR_THE_IRONSHAPER) == DONE ? GO_STATE_ACTIVE : GO_STATE_READY);
                        break;
                    default:
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_TRIBUNAL_OF_AGES:
                        if (state != IN_PROGRESS)
                            _scheduler.CancelGroup(GROUP_TRIBUNAL_WIPE_CHECK);

                        switch (state)
                        {
                            case IN_PROGRESS:
                                _brannSpankinNew = true;
                                _scheduler.Schedule(5s, GROUP_TRIBUNAL_WIPE_CHECK, [this](TaskContext context)
                                {
                                    if (HasLivingPlayerInBoundary(DATA_TRIBUNAL_OF_AGES))
                                        context.Repeat();
                                    else
                                        SetBossState(DATA_TRIBUNAL_OF_AGES, FAIL);
                                });
                                break;
                            case FAIL:
                                if (Creature* controller = GetCreature(DATA_TRIBUNAL_OF_THE_AGES))
                                    controller->AI()->DoAction(ACTION_TRIBUNAL_RESET);
                                if (Creature* brann = GetCreature(DATA_BRANN_TRIBUNAL))
                                    brann->DespawnOrUnsummon(brann->IsAlive() ? 0s : 3s);
                                break;
                            case DONE:
                                _scheduler.Schedule(1s, [this](TaskContext /*context*/)
                                {
                                    if (GameObject* go = GetGameObject(DATA_GO_TRIBUNAL_CHEST))
                                        go->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                                });
                                break;
                            default:
                                break;
                        }
                        break;
                    case DATA_SJONNIR_THE_IRONSHAPER:
                        if (state != IN_PROGRESS)
                            _scheduler.CancelGroup(GROUP_SJONNIR_WIPE_CHECK);

                        switch (state)
                        {
                            case IN_PROGRESS:
                                _scheduler.Schedule(5s, GROUP_SJONNIR_WIPE_CHECK, [this](TaskContext context)
                                {
                                    if (HasLivingPlayerInBoundary(DATA_SJONNIR_THE_IRONSHAPER))
                                        context.Repeat();
                                    else if (Creature* sjonnir = GetCreature(DATA_SJONNIR_THE_IRONSHAPER))
                                        sjonnir->AI()->EnterEvadeMode(CreatureAI::EVADE_REASON_NO_HOSTILES);
                                });
                                HandleGameObject(GetGuidData(DATA_GO_SJONNIR_DOOR), false);
                                if (Creature* brann = GetCreature(DATA_BRANN_SJONNIR))
                                    brann->AI()->DoAction(ACTION_SJONNIR_ENGAGED);
                                break;
                            case DONE:
                                HandleGameObject(GetGuidData(DATA_GO_SJONNIR_DOOR), true);
                                HandleGameObject(GetGuidData(DATA_GO_SJONNIR_CONSOLE), false);
                                if (Creature* brann = GetCreature(DATA_BRANN_SJONNIR))
                                    brann->AI()->DoAction(ACTION_SJONNIR_DEFEATED);
                                break;
                            case FAIL:
                                if (GetBossState(DATA_TRIBUNAL_OF_AGES) == DONE)
                                    HandleGameObject(GetGuidData(DATA_GO_SJONNIR_DOOR), true);
                                HandleGameObject(GetGuidData(DATA_GO_SJONNIR_CONSOLE), false);
                                if (Creature* brann = GetCreature(DATA_BRANN_SJONNIR))
                                    brann->DespawnOrUnsummon(0s, 5s);
                                break;
                            default:
                                break;
                        }
                        break;
                    default:
                        break;
                }

                return true;
            }

            bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
            {
                if (_SkipCheckRequiredBosses(player))
                    return true;

                switch (bossId)
                {
                    case DATA_SJONNIR_THE_IRONSHAPER:
                        if (GetBossState(DATA_TRIBUNAL_OF_AGES) != DONE)
                            return false;
                        break;
                    default:
                        break;
                }

                return true;
            }

            void ProcessEvent(WorldObject* /*obj*/, uint32 eventId, WorldObject* /*invoker*/) override
            {
                if (eventId == EVENT_BRANN_ACHIEVEMENT_FAIL)
                    _brannSpankinNew = false;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_BRANN_SPANKIN_NEW)
                    return _brannSpankinNew ? 1 : 0;

                return 0;
            }

            void Update(uint32 diff) override
            {
                _scheduler.Update(diff);
            }

        private:
            bool HasLivingPlayerInBoundary(uint32 bossId) const
            {
                for (MapReference const& ref : instance->GetPlayers())
                    if (Player* player = ref.GetSource())
                        if (!player->IsGameMaster() && player->IsAlive() && CreatureAI::IsInBounds(*GetBossBoundary(bossId), player))
                            return true;

                return false;
            }

            TaskScheduler _scheduler;
            bool _brannSpankinNew;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_halls_of_stone_InstanceMapScript(map);
        }
};

void AddSC_instance_halls_of_stone()
{
    new instance_halls_of_stone();
}
