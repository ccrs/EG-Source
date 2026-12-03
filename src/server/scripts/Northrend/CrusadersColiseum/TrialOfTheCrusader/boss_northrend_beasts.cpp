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

#include "trial_of_the_crusader.h"
#include "Containers.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "LootMgr.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "Vehicle.h"
#include <algorithm>
#include <cmath>
#include <utility>

enum NorthrendBeastsMisc
{
    EMOTE_JORMUNGAR_ENRAGE = 0,
    SAY_PARALYTIC_TOXIN,

    EMOTE_TRAMPLE_ROAR = 0,
    EMOTE_TRAMPLE_FAIL,
    EMOTE_TRAMPLE_ENRAGE,

    SPELL_IMPALE = 66331,
    SPELL_STAGGERING_STOMP = 66330,
    SPELL_TANKING_GORMOK = 66415,
    SPELL_TANKING_GORMOK_MARK = 66414,
    SPELL_GRAB_SNOBOLD = 66341,
    SPELL_SNOBOLD_LAUNCH_TRIGGER = 66344,

    SPELL_JUMP_TO_HAND = 66342,
    SPELL_SNOBOLD_TARGETING = 66343,
    SPELL_JUMP_TO_PLAYER = 67580,
    SPELL_RISING_ANGER = 66636,
    SPELL_SNOBOLLED = 66406,
    SPELL_HEAD_CRACK = 66407,
    SPELL_BATTER = 66408,
    SPELL_FIRE_BOMB = 66313,
    SPELL_FIRE_BOMB_TARGETING = 66337,
    SPELL_FIRE_BOMB_AURA = 66318,
    SPELL_RIDE_GORMOK = 43671,
    SPELL_FULL_HEAL = 17683,

    SPELL_SNOBOLD_CARRIER_443 = 66270,
    SPELL_SNOBOLD_CARRIER_444 = 66273,
    SPELL_SNOBOLD_CARRIER_445 = 66274,
    SPELL_SNOBOLD_CARRIER_496 = 68260,
    SPELL_SNOBOLD_CARRIER_497 = 68273,
    SPELL_SNOBOLD_CARRIER_498 = 68275,
    SPELL_SNOBOLD_CARRIER_499 = 68276,
    SPELL_SUMMON_MOBILE_BURROW_TARGET = 66980,
    SPELL_SUMMON_SESSILE_BURROW_TARGET = 66981,

    SPELL_SWEEP = 66794,
    SPELL_SUMMON_SLIME_POOL = 66883,
    SPELL_EMERGE_TO_SESSILE = 66947,
    SPELL_EMERGE_TO_MOBILE = 66949,
    SPELL_SUBMERGE_MOBILE = 66948,
    SPELL_SUBMERGE_SESSILE = 66936,
    SPELL_ENRAGE = 68335,
    SPELL_CHURNING_GROUND = 66969,
    SPELL_CHURNING_GROUND_SESSILE = 68302,
    SPELL_HATE_TO_ZERO = 63984,
    SPELL_ACIDMAW_TRANSFORM_TO_MOBILE = 66970,
    SPELL_DREADSCALE_TRANSFORM_TO_SESSILE = 66971,
    SPELL_ACID_SPIT = 66880,
    SPELL_PARALYTIC_SPRAY = 66901,
    SPELL_PARALYTIC_BITE = 66824,
    SPELL_ACID_SPEW = 66818,
    SPELL_PARALYSIS = 66830,
    SPELL_PARALYTIC_TOXIN = 66823,
    SPELL_BURNING_BITE = 66879,
    SPELL_MOLTEN_SPEW = 66821,
    SPELL_FIRE_SPIT = 66796,
    SPELL_BURNING_SPRAY = 66902,
    SPELL_BURNING_BILE = 66869,
    SPELL_SLIME_POOL = 66882,
    SPELL_PACIFY_SELF = 19951,

    SPELL_FEROCIOUS_BUTT = 66770,
    SPELL_MASSIVE_CRASH = 66683,
    SPELL_WHIRL = 67345,
    SPELL_ARCTIC_BREATH = 66688,
    SPELL_TRAMPLE = 66734,
    SPELL_FROTHING_RAGE = 66759,
    SPELL_STAGGERED_DAZE = 66758,
    SPELL_FURIOUS_CHARGE_TRIGGER = 66732,
    SPELL_ROAR = 66736,
    SPELL_JUMP_BACK = 66733,
    SPELL_SURGE_OF_ADRENALINE = 68667,
    SPELL_BERSERK = 26662,
    SPELL_WORMS_KILLED_IN_10_SECONDS = 68523,

    ACTION_GORMOK_DEFEATED = 1,
    ACTION_JORMUNGAR_DEFEATED,
    ACTION_ICEHOWL_DEFEATED,
    ACTION_ICEHOWL_FILL_LOOT,
    ACTION_ENCOUNTER_FAILED,
    ACTION_JORMUNGAR_ENRAGE,
    ACTION_SNOBOLD_GRABBED,
    ACTION_SNOBOLD_LEAVE_GORMOK,
    ACTION_SNOBOLD_RETURN,
    ACTION_TRAMPLE_HIT,
    ACTION_TRAMPLE_MISS,

    DATA_BERSERK = 1,
    DATA_OTHER_BEASTS_DEFEATED,
    DATA_LAUNCHED_SNOBOLD,
    DATA_SNOBOLD_CARRIER,
    DATA_CHARGE_TARGET,

    GROUP_STAGE = 1,
    GROUP_GORMOK_TIMER,
    GROUP_JORMUNGARS_TIMER,
    GROUP_SNOBOLD,

    POINT_INITIAL_MOVEMENT = 1,
    POINT_BURROW,
    POINT_CENTER,
    POINT_CHARGE,

    SPLINE_CHAIN_INITIAL_MOVEMENT = 1
};

static Position const ColiseumCenterPosition(563.61f, 139.99f, 394.78f, 0.0f);

struct boss_northrend_beastsAI : public BossAI
{
    boss_northrend_beastsAI(Creature* creature, bool walkIn = false) : BossAI(creature, DATA_NORTHREND_BEASTS), _walkIn(walkIn) { }

    void Reset() override { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->MoveAlongSplineChain(POINT_INITIAL_MOVEMENT, SPLINE_CHAIN_INITIAL_MOVEMENT, _walkIn);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetCombatPulseDelay(5);
        DoZoneInCombat();
        if (Creature* stalker = instance->GetCreature(DATA_BEASTS_COMBAT_STALKER))
            if (stalker->AI()->GetData(DATA_BERSERK))
                DoCastSelf(SPELL_BERSERK, true);
        ScheduleTasks();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        NotifyStalker(ACTION_ENCOUNTER_FAILED);
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff, [this]
        {
            DoMeleeAttackIfReady();
        });
    }

protected:
    void EngageAfter(Milliseconds delay)
    {
        DoAddEvent(delay, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            instance->SetData(DATA_BEAST_ENGAGED, 0);
            me->SetImmuneToPC(false);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            return true;
        }));
    }

    void NotifyStalker(int32 action)
    {
        if (Creature* stalker = instance->GetCreature(DATA_BEASTS_COMBAT_STALKER))
            stalker->AI()->DoAction(action);
    }

private:
    bool const _walkIn;
};

struct boss_gormok : public boss_northrend_beastsAI
{
    boss_gormok(Creature* creature) : boss_northrend_beastsAI(creature) { }

    void JustAppeared() override
    {
        boss_northrend_beastsAI::JustAppeared();
        me->SetCorpseDelay(12, true);
        DoCastSelf(SPELL_TANKING_GORMOK, true);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == SPLINE_CHAIN_MOTION_TYPE && pointId == POINT_INITIAL_MOVEMENT)
            EngageAfter(7s);
    }

    void JustEngagedWith(Unit* who) override
    {
        boss_northrend_beastsAI::JustEngagedWith(who);
        summons.DoZoneInCombat(NPC_SNOBOLD_VASSAL);
    }

    void ScheduleTasks() override
    {
        scheduler.Schedule(10s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_IMPALE);
            context.Repeat(10s);
        })
        .Schedule(15s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_STAGGERING_STOMP);
            context.Repeat(21s, 22s);
        })
        .Schedule(20s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_GRAB_SNOBOLD);
            context.Repeat(20s, 21s);
        });
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_LAUNCHED_SNOBOLD)
            return;

        scheduler.Schedule(1s, [this, guid](TaskContext /*context*/)
        {
            if (Creature* snobold = ObjectAccessor::GetCreature(*me, guid))
                DoCast(snobold, SPELL_SNOBOLD_LAUNCH_TRIGGER, true);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        summons.DoAction(ACTION_SNOBOLD_LEAVE_GORMOK, EntryCheckPredicate(NPC_SNOBOLD_VASSAL));
        NotifyStalker(ACTION_GORMOK_DEFEATED);
    }
};

struct npc_snobold_vassal : public ScriptedAI
{
    npc_snobold_vassal(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _melee(false)
    {
        SetCombatMovement(false);
    }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_SNOBOLD_CARRIER)
            return;

        _scheduler.CancelAll();
        _melee = true;
        _carrierGUID = guid;
        if (Unit* carrier = ObjectAccessor::GetUnit(*me, _carrierGUID))
            AttackStart(carrier);

        _scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_SNOBOLLED, true);
        });
        ScheduleMeleeAbilities();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatPulseDelay(5);
        if (!_melee)
        {
            _scheduler.CancelGroup(GROUP_SNOBOLD);
            ScheduleFireBomb(10s);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SNOBOLD_GRABBED:
                _scheduler.CancelAll();
                _scheduler.Schedule(8s, [this](TaskContext context)
                {
                    if (me->GetVehicleBase())
                        context.Repeat(1s);
                    else
                        DoAction(ACTION_SNOBOLD_RETURN);
                });
                break;
            case ACTION_SNOBOLD_LEAVE_GORMOK:
                if (me->IsAlive() && !_melee)
                {
                    _scheduler.CancelAll();
                    AttackFreely();
                }
                break;
            case ACTION_SNOBOLD_RETURN:
                _carrierGUID.Clear();
                _melee = false;
                if (!me->IsAlive())
                    break;

                _scheduler.CancelAll();
                _scheduler.Schedule(1s, [this](TaskContext context)
                {
                    if (!me->IsAlive())
                        return;

                    Creature* gormok = _instance->GetCreature(DATA_GORMOK_THE_IMPALER);
                    if (!gormok || !gormok->IsAlive())
                    {
                        AttackFreely();
                        return;
                    }

                    SetCombatMovement(false);
                    me->AttackStop();
                    me->GetThreatManager().ResetAllThreat();
                    if (me->CastSpell(gormok, SPELL_RIDE_GORMOK, true) != SPELL_CAST_OK)
                    {
                        context.Repeat(1s);
                        return;
                    }

                    context.Schedule(1s, [this](TaskContext /*context*/)
                    {
                        DoCastSelf(SPELL_FULL_HEAL, true);
                    });
                    ScheduleFireBomb(10s);
                });
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_carrierGUID.IsEmpty())
        {
            if (!me->IsAlive())
                return;

            Unit* carrier = ObjectAccessor::GetUnit(*me, _carrierGUID);
            if (!carrier)
            {
                DoAction(ACTION_SNOBOLD_RETURN);
                return;
            }

            if (me->GetVictim() != carrier)
                AttackStart(carrier);
            if (me->GetVictim())
                DoMeleeAttackIfReady();
            return;
        }

        if (!UpdateVictim())
            return;

        if (_melee)
            DoMeleeAttackIfReady();
    }

private:
    void AttackFreely()
    {
        _melee = true;
        SetCombatMovement(true);
        DoZoneInCombat();
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
        ScheduleMeleeAbilities();
    }

    void ScheduleMeleeAbilities()
    {
        _scheduler.Schedule(1500ms, GROUP_SNOBOLD, [this](TaskContext context)
        {
            Unit* target = _carrierGUID.IsEmpty() ? me->GetVictim() : ObjectAccessor::GetUnit(*me, _carrierGUID);
            SpellCastResult const result = target ? DoCast(target, SPELL_HEAD_CRACK) : SPELL_FAILED_BAD_TARGETS;
            if (_melee)
            {
                if (result == SPELL_CAST_OK)
                    context.Repeat(30s);
                else
                    context.Repeat(500ms);
            }
        })
        .Schedule(5s, GROUP_SNOBOLD, [this](TaskContext context)
        {
            Unit* target = ObjectAccessor::GetUnit(*me, _carrierGUID);
            if (!target || !target->IsNonMeleeSpellCast(false))
            {
                target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit* unit)
                {
                    return unit->IsNonMeleeSpellCast(false) && me->IsWithinCombatRange(unit, 5.0f);
                });
            }

            SpellCastResult const result = target ? DoCast(target, SPELL_BATTER) : SPELL_FAILED_BAD_TARGETS;
            if (_melee)
            {
                if (result == SPELL_CAST_OK)
                    context.Repeat(8s, 10s);
                else
                    context.Repeat(500ms);
            }
        });
    }

    void ScheduleFireBomb(Seconds minDelay)
    {
        _scheduler.Schedule(minDelay, 22s, GROUP_SNOBOLD, [this](TaskContext context)
        {
            DoCastSelf(SPELL_FIRE_BOMB_TARGETING, true);
            context.Repeat(21s, 30s);
        });
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
    ObjectGuid _carrierGUID;
    bool _melee;
};

struct npc_fire_bomb : public ScriptedAI
{
    npc_fire_bomb(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        DoCastSelf(SPELL_FIRE_BOMB_AURA);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};

struct npc_beasts_combat_stalker : public ScriptedAI
{
    npc_beasts_combat_stalker(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _jormungarsDefeated(0), _berserk(false), _gormokDefeated(false), _icehowlDefeated(false), _failed(false) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatPulseDelay(5);
        DoZoneInCombat();
        _instance->SetBossState(DATA_NORTHREND_BEASTS, IN_PROGRESS);
        if (Creature* controller = _instance->GetCreature(DATA_BEASTS_CONTROLLER))
            controller->CastSpell(controller, SPELL_APPLY_VEHICLE_PERIODIC, true);

        _scheduler.Schedule(IsHeroic() ? 9min : 15min, GROUP_STAGE, [this](TaskContext /*context*/)
        {
            _berserk = true;
            for (uint32 const data : { DATA_GORMOK_THE_IMPALER, DATA_ACIDMAW, DATA_DREADSCALE, DATA_ICEHOWL })
                if (Creature* beast = _instance->GetCreature(data))
                    if (beast->IsAlive() && beast->IsEngaged())
                        beast->CastSpell(beast, SPELL_BERSERK, true);
        });

        if (IsHeroic())
        {
            _scheduler.Schedule(162s, GROUP_GORMOK_TIMER, [this](TaskContext /*context*/)
            {
                _instance->SetData(DATA_BEASTS_STAGE, BEASTS_STAGE_JORMUNGARS);
            })
            .Schedule(327s, GROUP_JORMUNGARS_TIMER, [this](TaskContext /*context*/)
            {
                _instance->SetData(DATA_BEASTS_STAGE, BEASTS_STAGE_ICEHOWL);
            });
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        FailEncounter();
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_BERSERK:
                return _berserk;
            case DATA_OTHER_BEASTS_DEFEATED:
                return _gormokDefeated && _jormungarsDefeated == 2;
            default:
                return 0;
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_GORMOK_DEFEATED:
                _gormokDefeated = true;
                _scheduler.CancelGroup(GROUP_GORMOK_TIMER);
                _instance->SetData(DATA_BEASTS_STAGE, BEASTS_STAGE_JORMUNGARS);
                break;
            case ACTION_JORMUNGAR_DEFEATED:
                ++_jormungarsDefeated;
                if (_jormungarsDefeated == 1)
                {
                    _firstJormungarDeath = GameTime::Now();
                    for (uint32 const data : { DATA_ACIDMAW, DATA_DREADSCALE })
                        if (Creature* jormungar = _instance->GetCreature(data))
                            if (jormungar->IsAlive())
                                jormungar->AI()->DoAction(ACTION_JORMUNGAR_ENRAGE);
                }
                else
                {
                    if (GameTime::Now() - *_firstJormungarDeath <= 10s)
                        DoCastSelf(SPELL_WORMS_KILLED_IN_10_SECONDS, true);
                    _scheduler.CancelGroup(GROUP_JORMUNGARS_TIMER);
                    _instance->SetData(DATA_BEASTS_STAGE, BEASTS_STAGE_ICEHOWL);
                }
                break;
            case ACTION_ICEHOWL_DEFEATED:
                _icehowlDefeated = true;
                break;
            case ACTION_ENCOUNTER_FAILED:
                FailEncounter();
                return;
            default:
                return;
        }

        if (_gormokDefeated && _jormungarsDefeated == 2 && _icehowlDefeated)
        {
            if (Creature* icehowl = _instance->GetCreature(DATA_ICEHOWL))
                icehowl->AI()->DoAction(ACTION_ICEHOWL_FILL_LOOT);
            _instance->UpdateEncounterStateForKilledCreature(NPC_ICEHOWL, me);
            _instance->SetBossState(DATA_NORTHREND_BEASTS, DONE);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat())
        {
            FailEncounter();
            return;
        }

        _scheduler.Update(diff);
    }

private:
    void FailEncounter()
    {
        if (_failed || _instance->GetBossState(DATA_NORTHREND_BEASTS) != IN_PROGRESS)
            return;

        _failed = true;
        _instance->SetBossState(DATA_NORTHREND_BEASTS, FAIL);
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
    Optional<TimePoint> _firstJormungarDeath;
    uint8 _jormungarsDefeated;
    bool _berserk;
    bool _gormokDefeated;
    bool _icehowlDefeated;
    bool _failed;
};

struct JormungarData
{
    bool StartsMobile;
    uint32 TransformSpell;
    uint32 BiteSpell;
    uint32 SpewSpell;
    uint32 SpitSpell;
    uint32 SpraySpell;
    Seconds BiteRepeatMin;
    Seconds BiteRepeatMax;
    Seconds SprayMin;
    Seconds SprayMax;
};

static JormungarData const DreadscaleData = { true, SPELL_DREADSCALE_TRANSFORM_TO_SESSILE, SPELL_BURNING_BITE, SPELL_MOLTEN_SPEW, SPELL_FIRE_SPIT, SPELL_BURNING_SPRAY, 15s, 16s, 16s, 20s };
static JormungarData const AcidmawData = { false, SPELL_ACIDMAW_TRANSFORM_TO_MOBILE, SPELL_PARALYTIC_BITE, SPELL_ACID_SPEW, SPELL_ACID_SPIT, SPELL_PARALYTIC_SPRAY, 25s, 30s, 9s, 11s };

struct boss_jormungarAI : public boss_northrend_beastsAI
{
    boss_jormungarAI(Creature* creature, JormungarData const& data) : boss_northrend_beastsAI(creature), _data(data), _mobile(data.StartsMobile), _submerged(false), _enraged(false) { }

    void ScheduleTasks() override
    {
        if (_mobile)
        {
            scheduler.Schedule(5s, GROUP_STAGE, [this](TaskContext context)
            {
                DoCastVictim(_data.BiteSpell);
                context.Repeat(_data.BiteRepeatMin, _data.BiteRepeatMax);
            })
            .Schedule(10s, GROUP_STAGE, [this](TaskContext context)
            {
                DoCastAOE(_data.SpewSpell);
                context.Repeat(21s, 22s);
            })
            .Schedule(14s, GROUP_STAGE, [this](TaskContext context)
            {
                DoCastSelf(SPELL_SUMMON_SLIME_POOL);
                context.Repeat(12s, 13s);
            });
        }
        else
        {
            scheduler.Schedule(_data.SprayMin, _data.SprayMax, GROUP_STAGE, [this](TaskContext context)
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f))
                    DoCast(target, _data.SpraySpell);
                context.Repeat(21s, 22s);
            })
            .Schedule(16s, GROUP_STAGE, [this](TaskContext context)
            {
                DoCastAOE(SPELL_SWEEP);
                context.Repeat(17s, 18s);
            });
        }

        scheduler.Schedule(45s, GROUP_STAGE, [this](TaskContext context)
        {
            context.CancelGroup(GROUP_STAGE);
            _submerged = true;
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
            me->GetMotionMaster()->Clear();
            me->StopMoving();
            DoCastSelf(_mobile ? SPELL_SUBMERGE_MOBILE : SPELL_SUBMERGE_SESSILE);
            if (Creature* controller = instance->GetCreature(DATA_BEASTS_CONTROLLER))
                controller->CastSpell(controller, _mobile ? SPELL_SUMMON_SESSILE_BURROW_TARGET : SPELL_SUMMON_MOBILE_BURROW_TARGET, true);

            Position destination = ColiseumCenterPosition;
            if (Creature* burrowTarget = instance->GetCreature(_mobile ? DATA_SESSILE_BURROW_TARGET : DATA_MOBILE_BURROW_TARGET))
                destination = burrowTarget->GetPosition();

            scheduler.Schedule(_mobile ? 1200ms : 2400ms, [this, destination](TaskContext context)
            {
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->RemoveAurasDueToSpell(SPELL_CHURNING_GROUND_SESSILE);
                DoCastSelf(SPELL_CHURNING_GROUND, true);
                context.Schedule(1200ms, [this, destination](TaskContext /*context*/)
                {
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    me->GetMotionMaster()->MovePoint(POINT_BURROW, { .Destination = destination, .Velocity = 12.0f });
                })
                .Schedule(12s, [this](TaskContext /*context*/)
                {
                    MovementInform(POINT_MOTION_TYPE, POINT_BURROW);
                });
            });
        });
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || pointId != POINT_BURROW || !_submerged)
            return;

        _submerged = false;
        _mobile = !_mobile;
        if (_mobile == _data.StartsMobile)
            me->RemoveAurasDueToSpell(_data.TransformSpell);
        else
            DoCastSelf(_data.TransformSpell, true);
        me->RemoveAurasDueToSpell(_mobile ? SPELL_SUBMERGE_SESSILE : SPELL_SUBMERGE_MOBILE);
        if (!_mobile)
            me->SetControlled(true, UNIT_STATE_ROOT);

        DoCastSelf(_mobile ? SPELL_EMERGE_TO_MOBILE : SPELL_EMERGE_TO_SESSILE);
        scheduler.Schedule(_mobile ? 2800ms : 3250ms, [this](TaskContext context)
        {
            me->RemoveAurasDueToSpell(SPELL_CHURNING_GROUND);
            DoCastAOE(SPELL_HATE_TO_ZERO, true);
            ResetThreatList();
            if (!_mobile)
                DoCastSelf(SPELL_CHURNING_GROUND_SESSILE, true);

            context.Schedule(_mobile ? 1ms : 1200ms, [this](TaskContext /*context*/)
            {
                me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
                me->SetReactState(REACT_AGGRESSIVE);
                ScheduleTasks();
            });
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_JORMUNGAR_ENRAGE || _enraged)
            return;

        _enraged = true;
        DoAddEvent(2s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            if (!me->IsAlive())
                return true;

            if (!_submerged)
                me->InterruptNonMeleeSpells(false);
            DoCastSelf(SPELL_ENRAGE, true);
            Talk(EMOTE_JORMUNGAR_ENRAGE);
            return true;
        }));
    }

    void JustDied(Unit* /*killer*/) override
    {
        NotifyStalker(ACTION_JORMUNGAR_DEFEATED);
        me->DespawnOrUnsummon(3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff, [this]
        {
            if (me->HasReactState(REACT_PASSIVE))
                return;

            if (_mobile)
                DoMeleeAttackIfReady();
            else
                DoCastVictim(_data.SpitSpell);
        });
    }

private:
    JormungarData const& _data;
    bool _mobile;
    bool _submerged;
    bool _enraged;
};

struct boss_dreadscale : public boss_jormungarAI
{
    boss_dreadscale(Creature* creature) : boss_jormungarAI(creature, DreadscaleData) { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == SPLINE_CHAIN_MOTION_TYPE && pointId == POINT_INITIAL_MOVEMENT)
        {
            DoAddEvent(3s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
            {
                if (Creature* controller = instance->GetCreature(DATA_BEASTS_CONTROLLER))
                    me->SetFacingToObject(controller);
                instance->SetData(DATA_SUMMON_ACIDMAW, 0);
                return true;
            }));
            EngageAfter(3s);
        }
        else
            boss_jormungarAI::MovementInform(type, pointId);
    }
};

struct boss_acidmaw : public boss_jormungarAI
{
    boss_acidmaw(Creature* creature) : boss_jormungarAI(creature, AcidmawData) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        DoCastSelf(SPELL_CHURNING_GROUND_SESSILE, true);
        EngageAfter(2400ms);
    }
};

struct npc_jormungars_slime_pool : public ScriptedAI
{
    npc_jormungars_slime_pool(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_SLIME_POOL, true);
        DoCastSelf(SPELL_PACIFY_SELF, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};

struct boss_icehowl : public boss_northrend_beastsAI
{
    boss_icehowl(Creature* creature) : boss_northrend_beastsAI(creature, true), _charging(false)
    {
        scheduler.SetValidator([]
        {
            return true;
        });
    }

    void ScheduleTasks() override
    {
        scheduler.Schedule(8s, [this](TaskContext context)
        {
            if (IsBusy())
            {
                context.Repeat(500ms);
                return;
            }

            DoCastVictim(SPELL_FEROCIOUS_BUTT);
            context.Repeat(12s, 13s);
        })
        .Schedule(15s, 16s, [this](TaskContext context)
        {
            if (IsBusy())
            {
                context.Repeat(500ms);
                return;
            }

            DoCastSelf(SPELL_WHIRL);
            context.Repeat(15s, 16s);
        })
        .Schedule(17s, 20s, [this](TaskContext context)
        {
            if (IsBusy())
            {
                context.Repeat(500ms);
                return;
            }

            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
            if (target && DoCast(target, SPELL_ARCTIC_BREATH) == SPELL_CAST_OK)
                context.Repeat(22s, 25s);
            else
                context.Repeat(1s);
        })
        .Schedule(35s, [this](TaskContext context)
        {
            if (IsBusy())
            {
                context.Repeat(500ms);
                return;
            }

            context.Repeat(52s, 57s);
            _charging = true;
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetMotionMaster()->MoveJump(ColiseumCenterPosition, 64.0f, 8.8f, POINT_CENTER);
            _chargeScheduler.Schedule(15s, [this](TaskContext /*context*/)
            {
                EndCharge();
            });
        });
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        switch (pointId)
        {
            case POINT_INITIAL_MOVEMENT:
                if (type == SPLINE_CHAIN_MOTION_TYPE)
                    EngageAfter(3s);
                break;
            case POINT_CENTER:
                if (type == EFFECT_MOTION_TYPE && _charging)
                {
                    DoCastSelf(SPELL_MASSIVE_CRASH);
                    _chargeScheduler.CancelAll();
                    _chargeScheduler.Schedule(4200ms, [this](TaskContext /*context*/)
                    {
                        _chargeTargetGUID.Clear();
                        DoCastSelf(SPELL_FURIOUS_CHARGE_TRIGGER, true);
                        if (_chargeTargetGUID.IsEmpty())
                            EndCharge();
                    });
                }
                break;
            case POINT_CHARGE:
                if (type == POINT_MOTION_TYPE && _charging)
                {
                    _chargeScheduler.CancelAll();
                    _chargeScheduler.Schedule(300ms, [this](TaskContext /*context*/)
                    {
                        DoCastSelf(SPELL_TRAMPLE);
                        EndCharge();
                    });
                }
                break;
            default:
                break;
        }
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_CHARGE_TARGET)
            return;

        _chargeTargetGUID = guid;
        me->SetTarget(guid);
        _chargeScheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (Creature* stalker = instance->GetCreature(DATA_FURIOUS_CHARGE))
            {
                me->SetTarget(stalker->GetGUID());
                DoCast(stalker, SPELL_ROAR);
            }
        })
        .Schedule(4s, [this](TaskContext /*context*/)
        {
            if (Creature* stalker = instance->GetCreature(DATA_FURIOUS_CHARGE))
            {
                me->SetFacingToObject(stalker);
                DoCast(stalker, SPELL_JUMP_BACK);
            }
        })
        .Schedule(6400ms, [this](TaskContext /*context*/)
        {
            me->SetTarget(ObjectGuid::Empty);
            Creature* stalker = instance->GetCreature(DATA_FURIOUS_CHARGE);
            if (!stalker)
            {
                EndCharge();
                return;
            }

            Position destination = stalker->GetPosition();
            float const angle = stalker->GetAbsoluteAngle(me);
            destination.m_positionX += 8.0f * std::cos(angle);
            destination.m_positionY += 8.0f * std::sin(angle);
            me->UpdateGroundPositionZ(destination.GetPositionX(), destination.GetPositionY(), destination.m_positionZ);
            me->GetMotionMaster()->MoveCharge(destination.GetPositionX(), destination.GetPositionY(), destination.GetPositionZ(), 71.5f, POINT_CHARGE, true);
        })
        .Schedule(10s, [this](TaskContext /*context*/)
        {
            EndCharge();
        });
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_TRAMPLE_HIT:
                DoCastSelf(SPELL_FROTHING_RAGE, true);
                Talk(EMOTE_TRAMPLE_ENRAGE);
                break;
            case ACTION_TRAMPLE_MISS:
                DoCastSelf(SPELL_STAGGERED_DAZE, true);
                Talk(EMOTE_TRAMPLE_FAIL);
                break;
            case ACTION_ICEHOWL_FILL_LOOT:
            {
                if (me->GetLootMode())
                    break;

                Player* lootOwner = me->GetLootRecipient();
                for (MapReference const& ref : me->GetMap()->GetPlayers())
                    if (!lootOwner && ref.GetSource() && me->isTappedBy(ref.GetSource()))
                        lootOwner = ref.GetSource();
                if (!lootOwner)
                    break;

                me->ResetLootMode();
                me->loot.clear();
                me->loot.FillLoot(me->GetCreatureTemplate()->lootid, LootTemplates_Creature, lootOwner, false, false, me->GetLootMode());
                me->loot.generateMoneyLoot(me->GetCreatureTemplate()->mingold, me->GetCreatureTemplate()->maxgold);
                me->SetDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
                break;
            }
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (damage < me->GetHealth())
            return;

        Creature* stalker = instance->GetCreature(DATA_BEASTS_COMBAT_STALKER);
        me->SetLootMode(!stalker || stalker->AI()->GetData(DATA_OTHER_BEASTS_DEFEATED) ? LOOT_MODE_DEFAULT : 0);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (!me->GetLootMode())
            instance->SetCompletedEncountersMask(instance->GetCompletedEncounterMask() & ~(1 << DATA_NORTHREND_BEASTS));
        NotifyStalker(ACTION_ICEHOWL_DEFEATED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _chargeScheduler.Update(diff);

        scheduler.Update(diff, [this]
        {
            if (!IsBusy())
                DoMeleeAttackIfReady();
        });
    }

private:
    bool IsBusy() const
    {
        return _charging || me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED);
    }

    void EndCharge()
    {
        _chargeScheduler.CancelAll();
        _charging = false;
        me->SetTarget(ObjectGuid::Empty);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    TaskScheduler _chargeScheduler;
    ObjectGuid _chargeTargetGUID;
    bool _charging;
};

// 66341 - Grab Snobold
class EG_spell_gormok_grab_snobold : public SpellScript
{
    PrepareSpellScript(EG_spell_gormok_grab_snobold);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_JUMP_TO_HAND });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return !target->ToUnit() || target->ToUnit()->GetVehicleBase() != caster;
        });

        auto itr = std::min_element(targets.begin(), targets.end(), [caster](WorldObject const* left, WorldObject const* right)
        {
            return std::make_pair(std::lround(caster->GetExactDist(left) * 10.0f), left->ToUnit()->GetTransSeat()) < std::make_pair(std::lround(caster->GetExactDist(right) * 10.0f), right->ToUnit()->GetTransSeat());
        });
        if (itr != targets.end())
            targets = { *itr };
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->GetAI()->DoAction(ACTION_SNOBOLD_GRABBED);
        GetHitUnit()->CastSpell(GetCaster(), SPELL_JUMP_TO_HAND, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_gormok_grab_snobold::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_gormok_grab_snobold::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66342 - Jump to Hand
class spell_gormok_jump_to_hand : public AuraScript
{
    PrepareAuraScript(spell_gormok_jump_to_hand);

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* snobold = GetCaster();
        Creature* gormok = GetTarget()->ToCreature();
        if (snobold && snobold->IsAlive() && gormok && gormok->IsAlive())
            gormok->AI()->SetGUID(snobold->GetGUID(), DATA_LAUNCHED_SNOBOLD);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_gormok_jump_to_hand::OnRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 66344 - Snobold Launch Trigger
class EG_spell_gormok_snobold_launch_trigger : public SpellScript
{
    PrepareSpellScript(EG_spell_gormok_snobold_launch_trigger);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SNOBOLD_TARGETING });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->CastSpell(GetHitUnit(), SPELL_SNOBOLD_TARGETING, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_gormok_snobold_launch_trigger::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66343 - Snobold Targeting
class EG_spell_gormok_snobold_targeting : public SpellScript
{
    PrepareSpellScript(EG_spell_gormok_snobold_targeting);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TANKING_GORMOK_MARK, SPELL_JUMP_TO_PLAYER, SPELL_RISING_ANGER });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || !unit->GetVehicleKit() || unit->HasAura(SPELL_JUMP_TO_PLAYER) || unit->HasAura(SPELL_TANKING_GORMOK_MARK);
        });
        Trinity::Containers::RandomResize(targets, 1);

        if (targets.empty())
            GetCaster()->GetAI()->DoAction(ACTION_SNOBOLD_RETURN);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_JUMP_TO_PLAYER, true);
        GetCaster()->CastSpell(nullptr, SPELL_RISING_ANGER, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_gormok_snobold_targeting::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_gormok_snobold_targeting::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 67580 - Jump to Player
class EG_spell_gormok_jump_to_player : public AuraScript
{
    PrepareAuraScript(EG_spell_gormok_jump_to_player);

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* snobold = GetCaster();
        if (!snobold)
            return;

        snobold->GetThreatManager().AddThreat(GetTarget(), 9999999.0f, GetSpellInfo(), true, true);
        snobold->GetAI()->SetGUID(GetTarget()->GetGUID(), DATA_SNOBOLD_CARRIER);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveNpcFlag(UNIT_NPC_FLAG_PLAYER_VEHICLE);
        if (Unit* snobold = GetCaster())
            snobold->GetAI()->DoAction(ACTION_SNOBOLD_RETURN);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(EG_spell_gormok_jump_to_player::OnApply, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_gormok_jump_to_player::OnRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 66337 - Fire Bomb Targeting
class EG_spell_gormok_fire_bomb_targeting : public SpellScript
{
    PrepareSpellScript(EG_spell_gormok_fire_bomb_targeting);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TANKING_GORMOK_MARK, SPELL_FIRE_BOMB });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* center = GetCaster()->GetVehicleBase();
        if (!center)
        {
            targets.clear();
            return;
        }

        targets.remove_if([](WorldObject const* target)
        {
            return !target->ToUnit() || target->ToUnit()->HasAura(SPELL_TANKING_GORMOK_MARK);
        });

        std::list<WorldObject*> rangedTargets = targets;
        rangedTargets.remove_if([center](WorldObject const* target)
        {
            return center->GetExactDist2d(target) < 19.0f;
        });

        if (!rangedTargets.empty())
            targets = rangedTargets;
        Trinity::Containers::RandomResize(targets, 1);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_FIRE_BOMB);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_gormok_fire_bomb_targeting::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_gormok_fire_bomb_targeting::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66422 - Assign Vehicle Record
class EG_spell_gormok_assign_vehicle_record : public SpellScript
{
    PrepareSpellScript(EG_spell_gormok_assign_vehicle_record);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitPlayer();
        if (!player || !player->IsAlive())
            return;

        uint32 spellId = SPELL_SNOBOLD_CARRIER_443;
        switch (player->GetRace())
        {
            case RACE_DWARF:
            case RACE_GNOME:
                spellId = SPELL_SNOBOLD_CARRIER_444;
                break;
            case RACE_TAUREN:
                spellId = SPELL_SNOBOLD_CARRIER_445;
                break;
            case RACE_BLOODELF:
                spellId = player->GetNativeGender() == GENDER_FEMALE ? SPELL_SNOBOLD_CARRIER_496 : SPELL_SNOBOLD_CARRIER_497;
                break;
            case RACE_UNDEAD_PLAYER:
                spellId = SPELL_SNOBOLD_CARRIER_498;
                break;
            case RACE_DRAENEI:
                spellId = player->GetNativeGender() == GENDER_FEMALE ? SPELL_SNOBOLD_CARRIER_499 : SPELL_SNOBOLD_CARRIER_445;
                break;
            default:
                break;
        }

        if (!player->GetVehicleKit())
            player->RemoveAurasDueToSpell(spellId);
        GetCaster()->CastSpell(player, spellId, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_gormok_assign_vehicle_record::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66270, 66273, 66274, 68260, 68273, 68275, 68276 - Snobold Carrier
class EG_spell_gormok_snobold_carrier : public AuraScript
{
    PrepareAuraScript(EG_spell_gormok_snobold_carrier);

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveNpcFlag(UNIT_NPC_FLAG_PLAYER_VEHICLE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(EG_spell_gormok_snobold_carrier::OnApply, EFFECT_0, SPELL_AURA_SET_VEHICLE_ID, AURA_EFFECT_HANDLE_REAL);
    }
};

// 66406 - Snobolled!
class spell_gormok_snobolled : public AuraScript
{
    PrepareAuraScript(spell_gormok_snobolled);

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        if (!GetTarget()->HasAura(SPELL_JUMP_TO_PLAYER))
            Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_gormok_snobolled::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 66823, 67618, 67619, 67620 - Paralytic Toxin
class spell_jormungars_paralytic_toxin : public AuraScript
{
    PrepareAuraScript(spell_jormungars_paralytic_toxin);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_PARALYSIS });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* caster = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        if (caster && caster->GetEntry() == NPC_ACIDMAW)
            caster->AI()->Talk(SAY_PARALYTIC_TOXIN, GetTarget());
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_PARALYSIS);
    }

    void CalculateSlow(AuraEffect const* aurEff, int32& amount, bool& canBeRecalculated)
    {
        if (!canBeRecalculated)
            amount = aurEff->GetAmount();

        canBeRecalculated = false;
    }

    void CalculateDamage(AuraEffect const* aurEff, int32& amount, bool& canBeRecalculated)
    {
        if (!canBeRecalculated)
            amount = aurEff->GetAmount();
        else
        {
            _baseDamage = amount;
            amount = std::lround(_baseDamage * 1.05f);
        }

        canBeRecalculated = false;
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        if (AuraEffect* damageEffect = GetEffect(EFFECT_1))
            damageEffect->ChangeAmount(std::lround(_baseDamage * std::pow(1.05f, aurEff->GetTickNumber() + 1)));

        AuraEffect* slowEffect = GetEffect(EFFECT_0);
        if (!slowEffect)
            return;

        slowEffect->ChangeAmount(std::max(slowEffect->GetAmount() - 10, -100));
        if (aurEff->GetTickNumber() >= 10 && !GetTarget()->HasAura(SPELL_PARALYSIS))
            GetTarget()->CastSpell(GetTarget(), SPELL_PARALYSIS, slowEffect);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_jormungars_paralytic_toxin::OnApply, EFFECT_0, SPELL_AURA_MOD_DECREASE_SPEED, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_jormungars_paralytic_toxin::OnRemove, EFFECT_0, SPELL_AURA_MOD_DECREASE_SPEED, AURA_EFFECT_HANDLE_REAL);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_jormungars_paralytic_toxin::CalculateSlow, EFFECT_0, SPELL_AURA_MOD_DECREASE_SPEED);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_jormungars_paralytic_toxin::CalculateDamage, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_jormungars_paralytic_toxin::HandlePeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DUMMY);
    }

    int32 _baseDamage = 0;
};

// 66870, 67621, 67622, 67623 - Burning Bile
class spell_jormungars_burning_bile : public SpellScript
{
    PrepareSpellScript(spell_jormungars_burning_bile);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PARALYTIC_TOXIN });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_PARALYTIC_TOXIN, GetHitUnit()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_jormungars_burning_bile::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66882 - Slime Pool
class spell_jormungars_slime_pool : public AuraScript
{
    PrepareAuraScript(spell_jormungars_slime_pool);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ spellInfo->GetEffect(EFFECT_0).TriggerSpell });
    }

    void PeriodicTick(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        int32 const radius = static_cast<int32>(((aurEff->GetTickNumber() / 60.f) * 0.9f + 0.1f) * 10000.f * 2.f / 3.f);
        CastSpellExtraArgs args(aurEff);
        args.AddSpellMod(SPELLVALUE_RADIUS_MOD, radius);
        GetTarget()->CastSpell(nullptr, aurEff->GetSpellEffectInfo().TriggerSpell, args);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_jormungars_slime_pool::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 66901, 67615, 67616, 67617 - Paralytic Spray
// 66902, 67627, 67628, 67629 - Burning Spray
class spell_jormungars_snakes_spray : public SpellScript
{
    PrepareSpellScript(spell_jormungars_snakes_spray);

public:
    spell_jormungars_snakes_spray(uint32 spellId) : SpellScript(), _spellId(spellId) { }

private:
    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ _spellId });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (GetHitPlayer())
            GetCaster()->CastSpell(GetHitUnit(), _spellId, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_jormungars_snakes_spray::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    uint32 _spellId;
};

// 66830 - Paralysis
class spell_jormungars_paralysis : public AuraScript
{
    PrepareAuraScript(spell_jormungars_paralysis);

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (InstanceScript* instance = GetTarget()->GetInstanceScript())
            if (instance->GetBossState(DATA_NORTHREND_BEASTS) == IN_PROGRESS)
                return;

        Remove();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_jormungars_paralysis::OnApply, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 66688 - Arctic Breath
class spell_icehowl_arctic_breath : public SpellScript
{
    PrepareSpellScript(spell_icehowl_arctic_breath);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ static_cast<uint32>(spellInfo->GetEffect(EFFECT_0).CalcValue()) });
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        caster->SetTarget(GetHitUnit()->GetGUID());
        caster->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
        caster->m_Events.AddEventAtOffset([caster]()
        {
            caster->SetTarget(caster->GetVictim() ? caster->GetVictim()->GetGUID() : ObjectGuid::Empty);
        }, 5s);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_icehowl_arctic_breath::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66732 - Furious Charge Trigger
class EG_spell_icehowl_furious_charge_trigger : public SpellScript
{
    PrepareSpellScript(EG_spell_icehowl_furious_charge_trigger);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ static_cast<uint32>(spellInfo->GetEffect(EFFECT_0).CalcValue()) });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Trinity::Containers::RandomResize(targets, 1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        caster->AI()->Talk(EMOTE_TRAMPLE_ROAR, GetHitUnit());
        caster->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
        caster->AI()->SetGUID(GetHitUnit()->GetGUID(), DATA_CHARGE_TARGET);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_icehowl_furious_charge_trigger::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_icehowl_furious_charge_trigger::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 66733 - Jump Back
class EG_spell_icehowl_jump_back : public SpellScript
{
    PrepareSpellScript(EG_spell_icehowl_jump_back);

    void HandleLeapBack(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* caster = GetCaster();
        float const angle = caster->GetOrientation() + float(M_PI);
        Position destination = caster->GetPosition();
        destination.m_positionX += 36.3f * std::cos(angle);
        destination.m_positionY += 36.3f * std::sin(angle);
        caster->UpdateGroundPositionZ(destination.GetPositionX(), destination.GetPositionY(), destination.m_positionZ);
        caster->GetMotionMaster()->LaunchMoveSpline([destination](Movement::MoveSplineInit& init)
        {
            init.MoveTo(destination.GetPositionX(), destination.GetPositionY(), destination.GetPositionZ(), false);
            init.SetParabolic(2.59f, 0.0f);
            init.SetVelocity(35.0f);
            init.SetOrientationFixed(true);
        }, 0, MOTION_PRIORITY_HIGHEST, EFFECT_MOTION_TYPE, MOTION_MODE_OVERRIDE);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_icehowl_jump_back::HandleLeapBack, EFFECT_1, SPELL_EFFECT_LEAP_BACK);
    }
};

// 66734 - Trample
class spell_icehowl_trample : public SpellScript
{
    PrepareSpellScript(spell_icehowl_trample);

    void CheckTargets(std::list<WorldObject*>& targets)
    {
        if (Creature* caster = GetCaster()->ToCreature())
            caster->AI()->DoAction(targets.empty() ? ACTION_TRAMPLE_MISS : ACTION_TRAMPLE_HIT);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_icehowl_trample::CheckTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 66683, 67660, 67661, 67662 - Massive Crash
class spell_icehowl_massive_crash : public AuraScript
{
    PrepareAuraScript(spell_icehowl_massive_crash);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_SURGE_OF_ADRENALINE });
    }

    void HandleSpeed(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (!GetTarget()->GetMap()->IsHeroic())
            GetTarget()->CastSpell(GetTarget(), SPELL_SURGE_OF_ADRENALINE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_icehowl_massive_crash::HandleSpeed, EFFECT_2, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_northrend_beasts()
{
    RegisterTrialOfTheCrusaderCreatureAI(boss_gormok);
    RegisterTrialOfTheCrusaderCreatureAI(npc_snobold_vassal);
    RegisterTrialOfTheCrusaderCreatureAI(npc_fire_bomb);
    RegisterTrialOfTheCrusaderCreatureAI(npc_beasts_combat_stalker);
    RegisterTrialOfTheCrusaderCreatureAI(boss_dreadscale);
    RegisterTrialOfTheCrusaderCreatureAI(boss_acidmaw);
    RegisterTrialOfTheCrusaderCreatureAI(npc_jormungars_slime_pool);
    RegisterTrialOfTheCrusaderCreatureAI(boss_icehowl);

    RegisterSpellScript(EG_spell_gormok_grab_snobold);
    RegisterSpellScript(spell_gormok_jump_to_hand);
    RegisterSpellScript(EG_spell_gormok_snobold_launch_trigger);
    RegisterSpellScript(EG_spell_gormok_snobold_targeting);
    RegisterSpellScript(EG_spell_gormok_jump_to_player);
    RegisterSpellScript(EG_spell_gormok_fire_bomb_targeting);
    RegisterSpellScript(EG_spell_gormok_assign_vehicle_record);
    RegisterSpellScript(EG_spell_gormok_snobold_carrier);
    RegisterSpellScript(spell_gormok_snobolled);
    RegisterSpellScript(spell_jormungars_paralytic_toxin);
    RegisterSpellScript(spell_jormungars_burning_bile);
    RegisterSpellScript(spell_jormungars_slime_pool);
    RegisterSpellScriptWithArgs(spell_jormungars_snakes_spray, "spell_jormungars_burning_spray", SPELL_BURNING_BILE);
    RegisterSpellScriptWithArgs(spell_jormungars_snakes_spray, "spell_jormungars_paralytic_spray", SPELL_PARALYTIC_TOXIN);
    RegisterSpellScript(spell_jormungars_paralysis);
    RegisterSpellScript(spell_icehowl_arctic_breath);
    RegisterSpellScript(EG_spell_icehowl_furious_charge_trigger);
    RegisterSpellScript(EG_spell_icehowl_jump_back);
    RegisterSpellScript(spell_icehowl_trample);
    RegisterSpellScript(spell_icehowl_massive_crash);
}
