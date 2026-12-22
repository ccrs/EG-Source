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
#include "Containers.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptedEscortAI.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include <array>
#include <utility>
#include <vector>

enum TribunalOfAgesMisc
{
    SAY_LOW_HEALTH = 1,
    SAY_DEATH,
    SAY_ESCORT_START = 4,
    SAY_SPAWN_DWARF,
    SAY_SPAWN_TROGG,
    SAY_SPAWN_OOZE,
    SAY_SPAWN_EARTHEN,
    SAY_EVENT_INTRO_1,
    SAY_EVENT_INTRO_2,
    SAY_EVENT_A_1,
    SAY_EVENT_A_3,
    SAY_EVENT_B_1,
    SAY_EVENT_B_3,
    SAY_EVENT_C_1,
    SAY_EVENT_C_3,
    SAY_EVENT_D_1,
    SAY_EVENT_D_3,
    SAY_EVENT_END_01,
    SAY_EVENT_END_02,
    SAY_EVENT_END_04,
    SAY_EVENT_END_06,
    SAY_EVENT_END_08,
    SAY_EVENT_END_10,
    SAY_EVENT_END_12,
    SAY_EVENT_END_14,
    SAY_EVENT_END_16,
    SAY_EVENT_END_18,
    SAY_EVENT_END_20,
    SAY_VICTORY_SJONNIR_1,
    SAY_VICTORY_SJONNIR_2,
    SAY_ENTRANCE_MEET,
    SAY_ENTRANCE_MEET_SESSION_ENDED,

    SAY_EVENT_INTRO_3_ABED = 0,
    SAY_EVENT_C_2_ABED,
    SAY_EVENT_D_2_ABED,
    SAY_EVENT_D_4_ABED,
    SAY_EVENT_END_03_ABED,
    SAY_EVENT_END_05_ABED,
    SAY_EVENT_END_07_ABED,
    SAY_EVENT_END_21_ABED,

    SAY_EVENT_A_2_KADD = 0,
    SAY_EVENT_END_09_KADD,
    SAY_EVENT_END_11_KADD,
    SAY_EVENT_END_13_KADD,

    SAY_EVENT_B_2_MARN = 0,
    SAY_EVENT_END_15_MARN,
    SAY_EVENT_END_17_MARN,
    SAY_EVENT_END_19_MARN,

    SPELL_STEALTH = 58506,
    SPELL_BRANN_HEALTH_CHECKER = 51810,
    SPELL_TRIBUNAL_CRITERIA_MARKER = 59046,
    SPELL_GLARE_OF_THE_TRIBUNAL = 50988,
    SPELL_DARK_MATTER_GROWTH = 51000,
    SPELL_DARK_MATTER_START = 51001,
    SPELL_SUMMON_DARK_MATTER_TARGET = 51003,
    SPELL_DARK_MATTER = 51012,
    SPELL_SUMMON_SEARING_GAZE_TARGET = 51146,
    SPELL_SUMMON_DARK_RUNE_PROTECTOR = 51780,
    SPELL_SUMMON_DARK_RUNE_SHADOWCASTER = 51050,
    SPELL_SUMMON_IRON_GOLEM_CUSTODIAN = 51051,
    SPELL_KILL_TRIBUNAL_ADD = 51289,
    SPELL_LIGHTNING_CHANNEL_1 = 50626,
    SPELL_LIGHTNING_CHANNEL_2 = 50639,
    SPELL_LIGHTNING_CHANNEL_3 = 50640,

    GOSSIP_MENU_START = 9669,
    GOSSIP_TEXT_START = 13100,
    GOSSIP_MENU_PROGRESS = 9670,
    GOSSIP_TEXT_PROGRESS = 13101,
    GOSSIP_MENU_END_TRIBUNAL = 10206,
    GOSSIP_TEXT_END_TRIBUNAL = 14176,
    GOSSIP_MENU_SJONNIR = 10012,
    GOSSIP_TEXT_SJONNIR = 13883,
    GOSSIP_OPTION_FIRST = 0,

    PATH_ESCORT_BRANN = 224562,

    ACTION_ACTIVATE_KADDRAK = 1,
    ACTION_ACTIVATE_MARNAK,
    ACTION_ACTIVATE_ABEDNEUM,
    ACTION_STOP_ADDS,
    ACTION_FINISH,
    ACTION_DARK_MATTER,

    POINT_DARK_MATTER_TARGET = 1,
    POINT_SJONNIR_DOOR,
    POINT_SJONNIR_ENTRANCE,
    POINT_SJONNIR_CONSOLE,
    POINT_SJONNIR_DEFEATED,

    GROUP_ADDS = 1,
    GROUP_SESSION,

    PHASE_IDLE = 1,
    PHASE_ESCORT,
    PHASE_WAITING,
    PHASE_TRIBUNAL,
    PHASE_UNLOCKED,
    PHASE_SESSION,
    PHASE_LEAVING,
    PHASE_DOOR,
    PHASE_OPENING,
    PHASE_FIGHT,
    PHASE_DEFEATED
};

static constexpr std::array<uint32, 6> HallsOfStoneTribunalEyes =
{
    DATA_KADDRAK_EYE,
    DATA_KADDRAK_TRIBUNAL_EYE,
    DATA_MARNAK_EYE,
    DATA_MARNAK_TRIGGER_EYE,
    DATA_ABEDNEUM_EYE,
    DATA_ABEDNEUM_TRIGGER_EYE
};

static constexpr std::array<std::pair<uint32, uint32>, 3> HallsOfStoneLightningChannels =
{{
    { DATA_LIGHTNING_CONSTRUCT_1, SPELL_LIGHTNING_CHANNEL_1 },
    { DATA_LIGHTNING_CONSTRUCT_2, SPELL_LIGHTNING_CHANNEL_2 },
    { DATA_LIGHTNING_CONSTRUCT_3, SPELL_LIGHTNING_CHANNEL_3 }
}};

static Position const HallsOfStoneBrannSjonnirDoorPanelPosition = { 1202.9099f, 667.049f, 196.24275f };
static Position const HallsOfStoneBrannSjonnirEntrancePosition = { 1256.3298f, 667.028f, 189.6078f };
static Position const HallsOfStoneBrannSjonnirConsolePosition = { 1308.3298f, 666.755f, 189.62263f, 0.104719758f };
static Position const HallsOfStoneBrannSjonnirDefeatedPosition = { 1304.2399f, 667.208f, 189.62279f, 3.147236f };

// 28234 - Tribunal of the Ages
struct npc_tribuna_controller : public ScriptedAI
{
    npc_tribuna_controller(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
        _scheduler.Schedule(11s, 17s, [this](TaskContext context)
        {
            std::vector<uint32> channels;
            for (auto const& [constructType, spellId] : HallsOfStoneLightningChannels)
                if (Creature* construct = _instance->GetCreature(constructType))
                    if (construct->IsAlive())
                        channels.push_back(spellId);

            if (!channels.empty())
                DoCastSelf(Trinity::Containers::SelectRandomContainerElement(channels));

            context.Repeat(11s, 17s);
        });
        _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_KADDRAK), false);
        _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_MARNAK), false);
        _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_ABEDNEUM), false);
        _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_SKY_FLOOR), false);
        _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_TRIBUNAL_CONSOLE), false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ACTIVATE_KADDRAK:
                _scheduler.Schedule(2s, [this](TaskContext context)
                {
                    if (Creature* eye = _instance->GetCreature(DATA_KADDRAK_EYE))
                        eye->CastSpell(nullptr, SPELL_GLARE_OF_THE_TRIBUNAL);
                    context.Repeat(2s, 3s);
                })
                .Schedule(2s, [this](TaskContext context)
                {
                    if (Creature* eye = _instance->GetCreature(DATA_KADDRAK_TRIBUNAL_EYE))
                        eye->CastSpell(nullptr, SPELL_GLARE_OF_THE_TRIBUNAL);
                    context.Repeat(2s, 3s);
                })
                .Schedule(10s, GROUP_ADDS, [this](TaskContext context)
                {
                    if (Creature* stalker = _instance->GetCreature(DATA_PROTECTOR_STALKER))
                        for (uint8 i = 0; i < 3; ++i)
                            stalker->CastSpell(stalker, SPELL_SUMMON_DARK_RUNE_PROTECTOR, true);
                    context.Repeat(DUNGEON_MODE(31000ms, 23500ms), DUNGEON_MODE(32000ms, 24000ms));
                });
                break;
            case ACTION_ACTIVATE_MARNAK:
                _scheduler.Schedule(1s, 2s, [this](TaskContext context)
                {
                    if (Creature* darkMatter = _instance->GetCreature(DATA_DARK_MATTER))
                        darkMatter->AI()->DoAction(ACTION_DARK_MATTER);
                    context.Repeat(31s, 32s);
                })
                .Schedule(8s, GROUP_ADDS, [this](TaskContext context)
                {
                    if (Creature* stalker = _instance->GetCreature(DATA_STORMCALLER_STALKER))
                        for (uint8 i = 0; i < 2; ++i)
                            stalker->CastSpell(stalker, SPELL_SUMMON_DARK_RUNE_SHADOWCASTER, true);
                    context.Repeat(DUNGEON_MODE(41s, 31s), DUNGEON_MODE(42s, 33s));
                });
                break;
            case ACTION_ACTIVATE_ABEDNEUM:
                _scheduler.Schedule(1s, [this](TaskContext context)
                {
                    if (Creature* eye = _instance->GetCreature(DATA_ABEDNEUM_EYE))
                        eye->CastSpell(nullptr, SPELL_SUMMON_SEARING_GAZE_TARGET);
                    context.Repeat(16s, 17s);
                })
                .Schedule(12s, GROUP_ADDS, [this](TaskContext context)
                {
                    if (Creature* stalker = _instance->GetCreature(DATA_CUSTODIAN_STALKER))
                        stalker->CastSpell(stalker, SPELL_SUMMON_IRON_GOLEM_CUSTODIAN, true);
                    context.Repeat(DUNGEON_MODE(45s, 31s), DUNGEON_MODE(46s, 32s));
                });
                break;
            case ACTION_STOP_ADDS:
                _scheduler.CancelGroup(GROUP_ADDS);
                break;
            case ACTION_FINISH:
                _scheduler.CancelAll();
                EndFight();
                break;
            case ACTION_TRIBUNAL_RESET:
                if (Creature* darkMatter = _instance->GetCreature(DATA_DARK_MATTER))
                    darkMatter->DespawnOrUnsummon(0s, 5s);
                Reset();
                EndFight();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void EndFight()
    {
        for (uint32 eyeType : HallsOfStoneTribunalEyes)
            if (Creature* eye = _instance->GetCreature(eyeType))
                eye->CastSpell(eye, SPELL_KILL_TRIBUNAL_ADD);

        _scheduler.Schedule(7s, [this](TaskContext /*context*/)
        {
            ForceCombatStop(_instance->GetCreature(DATA_KADDRAK_TRIBUNAL_EYE));
        });
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
};

// 28235 - Dark Matter
struct EG_npc_tribunal_dark_matter : public ScriptedAI
{
    EG_npc_tribunal_dark_matter(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_DARK_MATTER)
            DoCastSelf(SPELL_DARK_MATTER_START);
    }

    void OnChannelFinished(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_DARK_MATTER_START)
            DoCastSelf(SPELL_SUMMON_DARK_MATTER_TARGET);
    }

    void SpellHitTarget(WorldObject* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_SUMMON_DARK_MATTER_TARGET)
            return;

        me->GetMotionMaster()->MovePoint(POINT_DARK_MATTER_TARGET, target->GetPosition());
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_DARK_MATTER_TARGET)
            return;

        DoCastSelf(SPELL_DARK_MATTER);
        me->RemoveAurasDueToSpell(SPELL_DARK_MATTER_GROWTH);
        me->DespawnOrUnsummon(2s, 5s);
    }
};

// 28070 - Brann Bronzebeard
struct npc_brann_hos : public EscortAI
{
    npc_brann_hos(Creature* creature) : EscortAI(creature), _instance(creature->GetInstanceScript())
    {
        Initialize();
        SetDespawnAtEnd(false);
        SetDespawnAtFar(false);
    }

    void Initialize()
    {
        _phase = PHASE_IDLE;
        _lowHP = false;
    }

    void Reset() override
    {
        if (HasEscortState(STATE_ESCORT_ESCORTING))
            return;

        Initialize();
        _scheduler.CancelAll();

        if (_instance->GetBossState(DATA_TRIBUNAL_OF_AGES) != DONE)
            _instance->SetBossState(DATA_TRIBUNAL_OF_AGES, NOT_STARTED);

        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE_2);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EscortAI::EnterEvadeMode(why);

        if (_phase == PHASE_TRIBUNAL)
            DoCastSelf(SPELL_BRANN_HEALTH_CHECKER, true);
    }

    void JustDied(Unit* killer) override
    {
        _scheduler.CancelAll();
        Talk(SAY_DEATH);

        if (_instance->GetBossState(DATA_TRIBUNAL_OF_AGES) != DONE)
            _instance->SetBossState(DATA_TRIBUNAL_OF_AGES, FAIL);

        EscortAI::JustDied(killer);
    }

    void WaypointReached(uint32 waypointId, uint32 /*pathId*/) override
    {
        switch (waypointId)
        {
            case 13:
                SetEscortPaused(true);
                Talk(SAY_EVENT_INTRO_1);
                _scheduler.Schedule(4s, [this](TaskContext /*context*/)
                {
                    _phase = PHASE_WAITING;
                    me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                    me->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
                });
                break;
            case 17:
                SetEscortPaused(true);
                Talk(SAY_EVENT_INTRO_2);
                me->SetEmoteState(EMOTE_STATE_USE_STANDING);
                _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_TRIBUNAL_CONSOLE), true);
                _scheduler.Schedule(5s, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_INTRO_3_ABED);
                })
                .Schedule(15s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_A_1);
                })
                .Schedule(22s, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_KADDRAK, SAY_EVENT_A_2_KADD);
                })
                .Schedule(33s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_A_3);
                    if (Creature* controller = _instance->GetCreature(DATA_TRIBUNAL_OF_THE_AGES))
                        controller->AI()->DoAction(ACTION_ACTIVATE_KADDRAK);
                })
                .Schedule(93s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_B_1);
                })
                .Schedule(96s, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_MARNAK, SAY_EVENT_B_2_MARN);
                })
                .Schedule(104s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_B_3);
                    if (Creature* controller = _instance->GetCreature(DATA_TRIBUNAL_OF_THE_AGES))
                        controller->AI()->DoAction(ACTION_ACTIVATE_MARNAK);
                })
                .Schedule(192s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_C_1);
                })
                .Schedule(197s, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_C_2_ABED);
                })
                .Schedule(204s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_C_3);
                    if (Creature* controller = _instance->GetCreature(DATA_TRIBUNAL_OF_THE_AGES))
                        controller->AI()->DoAction(ACTION_ACTIVATE_ABEDNEUM);
                })
                .Schedule(296s, [this](TaskContext /*context*/)
                {
                    _phase = PHASE_UNLOCKED;
                    Talk(SAY_EVENT_D_1);
                    me->RemoveAurasDueToSpell(SPELL_BRANN_HEALTH_CHECKER);
                    me->SetImmuneToNPC(true);
                })
                .Schedule(301s, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_D_2_ABED);
                    if (Creature* controller = _instance->GetCreature(DATA_TRIBUNAL_OF_THE_AGES))
                        controller->AI()->DoAction(ACTION_STOP_ADDS);
                    DoCastSelf(SPELL_TRIBUNAL_CRITERIA_MARKER, true);
                    _instance->SetBossState(DATA_TRIBUNAL_OF_AGES, DONE);
                    me->SetRegenerateHealth(true);
                })
                .Schedule(307s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_D_3);
                    if (Creature* controller = _instance->GetCreature(DATA_TRIBUNAL_OF_THE_AGES))
                        controller->AI()->DoAction(ACTION_FINISH);
                })
                .Schedule(314s, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_D_4_ABED);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_TRIBUNAL_CONSOLE), false);
                    me->SetEmoteState(EMOTE_ONESHOT_NONE);
                    SetEscortPaused(false);
                })
                .Schedule(315s, [this](TaskContext /*context*/)
                {
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_ABEDNEUM), true);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_SKY_FLOOR), true);
                })
                .Schedule(323s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_01);
                })
                .Schedule(328s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_02);
                })
                .Schedule(333s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_END_03_ABED);
                })
                .Schedule(340s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_04);
                })
                .Schedule(351500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_END_05_ABED);
                })
                .Schedule(363s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_06);
                })
                .Schedule(367500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_END_07_ABED);
                })
                .Schedule(390s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_08);
                })
                .Schedule(397500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_KADDRAK, SAY_EVENT_END_09_KADD);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_KADDRAK), true);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_ABEDNEUM), false);
                })
                .Schedule(416s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_10);
                })
                .Schedule(421500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_KADDRAK, SAY_EVENT_END_11_KADD);
                })
                .Schedule(442s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_12);
                })
                .Schedule(444500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_KADDRAK, SAY_EVENT_END_13_KADD);
                })
                .Schedule(464s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_14);
                })
                .Schedule(474500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_MARNAK, SAY_EVENT_END_15_MARN);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_MARNAK), true);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_KADDRAK), false);
                })
                .Schedule(481s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_16);
                })
                .Schedule(487500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_MARNAK, SAY_EVENT_END_17_MARN);
                })
                .Schedule(513s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_18);
                })
                .Schedule(536500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    TalkFace(DATA_MARNAK, SAY_EVENT_END_19_MARN);
                })
                .Schedule(540s, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    Talk(SAY_EVENT_END_20);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_MARNAK), false);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_SKY_FLOOR), false);
                })
                .Schedule(548500ms, GROUP_SESSION, [this](TaskContext /*context*/)
                {
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_ABEDNEUM), true);
                    EndSession(SAY_ENTRANCE_MEET);
                });
                break;
            case 18:
                if (_phase == PHASE_LEAVING)
                    break;

                SetEscortPaused(true);
                me->SetFacingTo(3.926991f);
                _phase = PHASE_SESSION;
                me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
                break;
            case 20:
                me->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void UpdateEscortAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_lowHP && HealthBelowPct(30))
        {
            Talk(SAY_LOW_HEALTH);
            _lowHP = true;
        }
        else if (_lowHP && !HealthBelowPct(30))
            _lowHP = false;

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

    bool OnGossipHello(Player* player) override
    {
        if (me->IsQuestGiver())
            player->PrepareQuestMenu(me->GetGUID());

        switch (_phase)
        {
            case PHASE_IDLE:
                InitGossipMenuFor(player, GOSSIP_MENU_START);
                AddGossipItemFor(player, GOSSIP_MENU_START, GOSSIP_OPTION_FIRST, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
                SendGossipMenuFor(player, GOSSIP_TEXT_START, me->GetGUID());
                break;
            case PHASE_WAITING:
                InitGossipMenuFor(player, GOSSIP_MENU_PROGRESS);
                AddGossipItemFor(player, GOSSIP_MENU_PROGRESS, GOSSIP_OPTION_FIRST, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
                SendGossipMenuFor(player, GOSSIP_TEXT_PROGRESS, me->GetGUID());
                break;
            case PHASE_SESSION:
            case PHASE_LEAVING:
                InitGossipMenuFor(player, GOSSIP_MENU_END_TRIBUNAL);
                AddGossipItemFor(player, GOSSIP_MENU_END_TRIBUNAL, GOSSIP_OPTION_FIRST, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
                SendGossipMenuFor(player, GOSSIP_TEXT_END_TRIBUNAL, me->GetGUID());
                break;
            default:
                InitGossipMenuFor(player, GOSSIP_MENU_PROGRESS);
                SendGossipMenuFor(player, GOSSIP_TEXT_PROGRESS, me->GetGUID());
                break;
        }

        return true;
    }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);

        switch (menuId)
        {
            case GOSSIP_MENU_START:
                if (_phase != PHASE_IDLE)
                    break;

                _phase = PHASE_ESCORT;
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE_2);
                SetEscortPaused(false);
                LoadPath(PATH_ESCORT_BRANN);
                Start(true, player->GetGUID(), nullptr, true);
                Talk(SAY_ESCORT_START);
                break;
            case GOSSIP_MENU_PROGRESS:
                if (_phase != PHASE_WAITING)
                    break;

                _phase = PHASE_TRIBUNAL;
                _instance->SetBossState(DATA_TRIBUNAL_OF_AGES, IN_PROGRESS);
                me->SetRegenerateHealth(false);
                me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
                me->SetReactState(REACT_PASSIVE);
                DoCastSelf(SPELL_BRANN_HEALTH_CHECKER, true);
                SetEscortPaused(false);
                break;
            case GOSSIP_MENU_END_TRIBUNAL:
                if (_phase == PHASE_SESSION)
                    EndSession(SAY_ENTRANCE_MEET_SESSION_ENDED);
                else if (_phase == PHASE_LEAVING)
                    TalkFace(DATA_ABEDNEUM, SAY_EVENT_END_21_ABED);
                break;
            default:
                break;
        }

        return true;
    }

private:
    void TalkFace(uint32 face, uint8 text)
    {
        if (Creature* speaker = _instance->GetCreature(face))
            speaker->AI()->Talk(text);
    }

    void EndSession(uint8 farewell)
    {
        _phase = PHASE_LEAVING;
        _scheduler.CancelGroup(GROUP_SESSION);
        TalkFace(DATA_ABEDNEUM, SAY_EVENT_END_21_ABED);
        Talk(farewell);
        _scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_STEALTH);
            SetEscortPaused(false);
        })
        .Schedule(5s, [this](TaskContext /*context*/)
        {
            _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_KADDRAK), false);
            _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_MARNAK), false);
            _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_ABEDNEUM), false);
            _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_SKY_FLOOR), false);
        });
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
    uint8 _phase;
    bool _lowHP;
};

// 28070 - Brann Bronzebeard
struct EG_npc_brann_hos_sjonnir : public ScriptedAI
{
    EG_npc_brann_hos_sjonnir(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _phase(PHASE_DOOR)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void JustAppeared() override
    {
        if (_instance->GetBossState(DATA_SJONNIR_THE_IRONSHAPER) == DONE)
        {
            _phase = PHASE_DEFEATED;
            return;
        }

        GameObject* door = _instance->GetGameObject(DATA_GO_SJONNIR_DOOR);
        if (door && door->GetGoState() == GO_STATE_ACTIVE)
        {
            _phase = PHASE_OPENING;
            RevealAsQuestGiver();
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_SJONNIR_ENTRANCE, HallsOfStoneBrannSjonnirEntrancePosition);
            return;
        }

        DoCastSelf(SPELL_STEALTH, true);
        me->SetEmoteState(EMOTE_STATE_STEALTH_STAND);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SJONNIR_ENGAGED:
                _phase = PHASE_FIGHT;
                _scheduler.CancelAll();
                if (me->HasAura(SPELL_STEALTH))
                    RevealAsQuestGiver();
                _scheduler.Schedule(1s, [this](TaskContext /*context*/)
                {
                    me->SetWalk(false);
                    me->GetMotionMaster()->MovePoint(POINT_SJONNIR_CONSOLE, { .Destination = HallsOfStoneBrannSjonnirConsolePosition, .FinalOrientation = HallsOfStoneBrannSjonnirConsolePosition.GetOrientation() });
                });
                break;
            case ACTION_SJONNIR_IRON_TROGGS:
                Talk(SAY_SPAWN_TROGG);
                break;
            case ACTION_SJONNIR_MALFORMED_OOZES:
                Talk(SAY_SPAWN_OOZE);
                break;
            case ACTION_SJONNIR_EARTHEN_DWARVES:
                Talk(SAY_SPAWN_EARTHEN);
                break;
            case ACTION_SJONNIR_DEFEATED:
                _phase = PHASE_DEFEATED;
                _scheduler.CancelAll();
                if (me->HasAura(SPELL_STEALTH))
                    RevealAsQuestGiver();
                me->SetEmoteState(EMOTE_ONESHOT_NONE);
                me->GetMotionMaster()->MovePoint(POINT_SJONNIR_DEFEATED, HallsOfStoneBrannSjonnirDefeatedPosition);
                _scheduler.Schedule(12s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_VICTORY_SJONNIR_1);
                })
                .Schedule(24s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_VICTORY_SJONNIR_2);
                    me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                });
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_SJONNIR_DOOR:
                if (_phase != PHASE_OPENING)
                    break;

                me->SetEmoteState(EMOTE_STATE_USE_STANDING);
                _scheduler.Schedule(4s, [this](TaskContext /*context*/)
                {
                    me->SetEmoteState(EMOTE_ONESHOT_NONE);
                    _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_SJONNIR_DOOR), true);
                })
                .Schedule(6s, [this](TaskContext /*context*/)
                {
                    me->SetWalk(false);
                    me->GetMotionMaster()->MovePoint(POINT_SJONNIR_ENTRANCE, HallsOfStoneBrannSjonnirEntrancePosition);
                });
                break;
            case POINT_SJONNIR_ENTRANCE:
                me->SetEmoteState(EMOTE_STATE_READY_UNARMED);
                Talk(SAY_SPAWN_DWARF);
                break;
            case POINT_SJONNIR_CONSOLE:
                me->SetEmoteState(EMOTE_STATE_USE_STANDING);
                _instance->HandleGameObject(_instance->GetGuidData(DATA_GO_SJONNIR_CONSOLE), true);
                break;
            case POINT_SJONNIR_DEFEATED:
                if (Creature* sjonnir = _instance->GetCreature(DATA_SJONNIR_THE_IRONSHAPER))
                    me->SetFacingToObject(sjonnir);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

    bool OnGossipHello(Player* player) override
    {
        if (me->IsQuestGiver())
            player->PrepareQuestMenu(me->GetGUID());

        if (_phase == PHASE_DEFEATED && !player->PlayerTalkClass->GetQuestMenu().Empty())
        {
            player->SendPreparedQuest(me->GetGUID());
            return true;
        }

        InitGossipMenuFor(player, GOSSIP_MENU_SJONNIR);
        if (_phase == PHASE_DOOR)
            AddGossipItemFor(player, GOSSIP_MENU_SJONNIR, GOSSIP_OPTION_FIRST, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        SendGossipMenuFor(player, GOSSIP_TEXT_SJONNIR, me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);

        if (menuId != GOSSIP_MENU_SJONNIR || _phase != PHASE_DOOR)
            return true;

        _phase = PHASE_OPENING;
        _scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            RevealAsQuestGiver();
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(POINT_SJONNIR_DOOR, HallsOfStoneBrannSjonnirDoorPanelPosition);
        });
        return true;
    }

private:
    void RevealAsQuestGiver()
    {
        me->RemoveAurasDueToSpell(SPELL_STEALTH);
        me->SetEmoteState(EMOTE_ONESHOT_NONE);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_QUESTGIVER);
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
    uint8 _phase;
};

// 51774 - Taunt
class EG_spell_hos_taunt : public SpellScript
{
    PrepareSpellScript(EG_spell_hos_taunt);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ uint32(spellInfo->GetEffect(EFFECT_0).CalcValue()) });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* brann = GetHitUnit();
        brann->CastSpell(GetCaster(), uint32(GetEffectValue()), true);

        Creature* add = GetCaster()->ToCreature();
        if (!add)
            return;

        if (add->IsValidAttackTarget(brann))
            add->AI()->AttackStart(brann);
        else
            add->AI()->DoZoneInCombat();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_hos_taunt::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 51001 - Dark Matter
// 51136 - Searing Gaze
// 59867 - Searing Gaze
class EG_spell_hos_eye_beam : public SpellScript
{
    PrepareSpellScript(EG_spell_hos_eye_beam);

public:
    EG_spell_hos_eye_beam(uint32 eye, uint32 triggerEye) : SpellScript(), _eye(eye), _triggerEye(triggerEye) { }

private:
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        if (!instance)
        {
            targets.clear();
            return;
        }

        ObjectGuid const eye = instance->GetGuidData(_eye);
        ObjectGuid const triggerEye = instance->GetGuidData(_triggerEye);
        targets.remove_if([this, eye, triggerEye](WorldObject* target)
        {
            return target != GetCaster() && target->GetGUID() != eye && target->GetGUID() != triggerEye;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_hos_eye_beam::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }

    uint32 _eye;
    uint32 _triggerEye;
};

class achievement_brann_spankin_new : public AchievementCriteriaScript
{
    public:
        achievement_brann_spankin_new() : AchievementCriteriaScript("achievement_brann_spankin_new") { }

        bool OnCheck(Player* player, Unit* /*target*/) override
        {
            InstanceScript* instance = player->GetInstanceScript();
            if (!instance)
                return false;

            return instance->GetData(DATA_BRANN_SPANKIN_NEW) != 0;
        }
};

void AddSC_halls_of_stone()
{
    RegisterHallsOfStoneCreatureAI(npc_brann_hos);
    RegisterHallsOfStoneCreatureAI(EG_npc_brann_hos_sjonnir);
    RegisterHallsOfStoneCreatureAI(npc_tribuna_controller);
    RegisterHallsOfStoneCreatureAI(EG_npc_tribunal_dark_matter);
    RegisterSpellScript(EG_spell_hos_taunt);
    RegisterSpellScriptWithArgs(EG_spell_hos_eye_beam, "EG_spell_hos_dark_matter_beam", DATA_MARNAK_EYE, DATA_MARNAK_TRIGGER_EYE);
    RegisterSpellScriptWithArgs(EG_spell_hos_eye_beam, "EG_spell_hos_searing_gaze_beam", DATA_ABEDNEUM_EYE, DATA_ABEDNEUM_TRIGGER_EYE);
    new achievement_brann_spankin_new();
}
