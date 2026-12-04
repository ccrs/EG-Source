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
#include "GameObject.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <array>

enum OnyxiaMisc
{
    SAY_AGGRO = 0,
    SAY_KILL,
    SAY_PHASE_2_TRANS,
    SAY_PHASE_3_TRANS,
    EMOTE_BREATH,

    SPELL_WING_BUFFET = 18500,
    SPELL_FLAME_BREATH = 18435,
    SPELL_CLEAVE = 68868,
    SPELL_TAIL_SWEEP = 68867,
    SPELL_FIREBALL = 18392,
    SPELL_BELLOWING_ROAR = 18431,
    SPELL_SUMMON_LAIR_GUARD = 68968,
    SPELL_BREATH_NORTH_TO_SOUTH = 17086,
    SPELL_BREATH_SOUTH_TO_NORTH = 18351,
    SPELL_BREATH_EAST_TO_WEST = 18576,
    SPELL_BREATH_WEST_TO_EAST = 18609,
    SPELL_BREATH_SE_TO_NW = 18564,
    SPELL_BREATH_NW_TO_SE = 18584,
    SPELL_BREATH_SW_TO_NE = 18596,
    SPELL_BREATH_NE_TO_SW = 18617,

    SPELL_VISUAL_DEEP_BREATH = 4919,
    SPELL_VISUAL_DEEP_BREATH_CHAIN = 4880,

    NPC_LAIRGUARD = 36561,
    NPC_WORLD_TRIGGER = 22515,

    ACHIEV_TIMED_START_EVENT = 6601,

    POINT_LIFTOFF = 8,
    POINT_TAKEOFF,
    POINT_LAND,
    POINT_TURN_AROUND,

    GROUP_GROUND = 1,
    GROUP_AIR
};

struct OnyxiaAirPoint
{
    Position Destination;
    uint32 BreathSpell;
};

static std::array<OnyxiaAirPoint, 8> const AirPoints =
{
    {
        { { -33.5561f, -182.682f, -56.9457f }, SPELL_BREATH_WEST_TO_EAST },
        { { -31.4963f, -250.123f, -55.1278f }, SPELL_BREATH_EAST_TO_WEST },
        { { 6.8951f, -180.246f, -55.896f }, SPELL_BREATH_NW_TO_SE },
        { { 10.2191f, -247.912f, -55.896f }, SPELL_BREATH_NE_TO_SW },
        { { -63.5156f, -240.096f, -55.477f }, SPELL_BREATH_SE_TO_NW },
        { { -58.2509f, -189.020f, -55.790f }, SPELL_BREATH_SW_TO_NE },
        { { -65.8444f, -213.809f, -55.2985f }, SPELL_BREATH_SOUTH_TO_NORTH },
        { { 22.8763f, -217.152f, -55.0548f }, SPELL_BREATH_NORTH_TO_SOUTH }
    }
};

static std::array<Position, 2> const WhelpSpawnPositions =
{
    {
        { -30.127f, -254.463f, -89.440f },
        { -30.817f, -177.106f, -89.258f }
    }
};

static Position const MiddleRoomPosition(-23.6155f, -215.357f, -55.7344f);
static Position const Phase2Position(-80.924f, -214.299f, -82.942f);
static Position const Phase2FloatingPosition(-80.924f, -214.299f, -57.942f);
static Position const LairGuardTriggerPosition(-145.950f, -212.831f, -68.659f);

struct boss_onyxia : public BossAI
{
    boss_onyxia(Creature* creature) : BossAI(creature, DATA_ONYXIA)
    {
        Initialize();
    }

    void Initialize()
    {
        _tankGuid.Clear();
        _lairGuardTriggerGuid.Clear();
        _phase = PHASE_START;
        _airPoint = urand(0, 5);
        _whelpCount = 0;
        _isMoving = false;
    }

    void Reset() override
    {
        Initialize();
        SetCombatMovement(true);
        _Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SetData(DATA_ONYXIA_PHASE, _phase);
        instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
    }

    void ScheduleTasks() override
    {
        ScheduleGroundAbilities(10s, 20s);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_WORLD_TRIGGER)
        {
            summons.Summon(summon);
            return;
        }

        BossAI::JustSummoned(summon);

        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
            summon->AI()->AttackStart(target);

        switch (summon->GetEntry())
        {
            case NPC_WHELP:
                ++_whelpCount;
                break;
            case NPC_LAIRGUARD:
                summon->SetFarVisible(true);
                break;
            default:
                break;
        }
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_KILL);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        switch (type)
        {
            case POINT_MOTION_TYPE:
                if (id < AirPoints.size())
                    _isMoving = false;
                else if (id == POINT_LIFTOFF)
                    me->SetFacingTo(me->GetOrientation() + float(M_PI), true, POINT_TURN_AROUND);
                break;
            case FACE_MOTION_TYPE:
                if (id != POINT_TURN_AROUND)
                    break;

                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->GetMotionMaster()->MoveTakeoff(POINT_TAKEOFF, Phase2FloatingPosition);
                Talk(SAY_PHASE_2_TRANS);
                instance->SetData(DATA_ONYXIA_PHASE, _phase);
                if (Creature* trigger = me->SummonCreature(NPC_WORLD_TRIGGER, LairGuardTriggerPosition, TEMPSUMMON_MANUAL_DESPAWN))
                    _lairGuardTriggerGuid = trigger->GetGUID();
                scheduler.Schedule(5s, GROUP_AIR, [this](TaskContext context)
                {
                    for (Position const& position : WhelpSpawnPositions)
                        me->SummonCreature(NPC_WHELP, position, TEMPSUMMON_CORPSE_DESPAWN);

                    if (_whelpCount < RAID_MODE(20, 40))
                    {
                        context.Repeat(500ms);
                        return;
                    }

                    _whelpCount = 0;
                    context.Repeat(90s);
                })
                .Schedule(15s, GROUP_AIR, [this](TaskContext context)
                {
                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, _lairGuardTriggerGuid))
                        trigger->CastSpell(trigger, SPELL_SUMMON_LAIR_GUARD, CastSpellExtraArgs(true).SetOriginalCaster(me->GetGUID()));
                    context.Repeat(30s);
                })
                .Schedule(75s, GROUP_AIR, [this](TaskContext context)
                {
                    if (_isMoving)
                    {
                        context.Repeat(1s);
                        return;
                    }

                    if (me->IsNonMeleeSpellCast(false))
                        me->InterruptNonMeleeSpells(false);

                    Talk(EMOTE_BREATH);
                    DoCastSelf(AirPoints[_airPoint].BreathSpell);
                    context.Repeat(75s);
                })
                .Schedule(10s, GROUP_AIR, [this](TaskContext context)
                {
                    if (_isMoving)
                    {
                        context.Repeat(500ms);
                        return;
                    }

                    _airPoint = (_airPoint + urand(1, AirPoints.size() - 1)) % AirPoints.size();
                    MoveToAirPoint();
                    _isMoving = true;
                    context.Repeat(25s);
                })
                .Schedule(18s, GROUP_AIR, [this](TaskContext context)
                {
                    if (_isMoving)
                    {
                        context.Repeat(1s);
                        return;
                    }

                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoCast(target, SPELL_FIREBALL);
                    context.Repeat(8s);
                });
                break;
            case EFFECT_MOTION_TYPE:
                if (id == POINT_TAKEOFF)
                    MoveToAirPoint();
                else if (id == POINT_LAND)
                {
                    me->SetCanFly(false);
                    me->SetDisableGravity(false);
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Unit* tank = ObjectAccessor::GetUnit(*me, _tankGuid))
                        me->GetMotionMaster()->MoveChase(tank);
                    else if (Unit* target = SelectTarget(SelectTargetMethod::MinDistance, 0))
                        me->GetMotionMaster()->MoveChase(target);

                    ScheduleGroundAbilities(15s, 30s);
                    scheduler.Schedule(5s, GROUP_GROUND, [this](TaskContext context)
                    {
                        DoCastSelf(SPELL_BELLOWING_ROAR);
                        context.Repeat(30s);
                    });
                }
                break;
            default:
                break;
        }
    }

    void SpellHitTarget(WorldObject* target, SpellInfo const* spellInfo) override
    {
        if (target->GetTypeId() != TYPEID_PLAYER || (spellInfo->SpellVisual[0] != SPELL_VISUAL_DEEP_BREATH && spellInfo->SpellVisual[0] != SPELL_VISUAL_DEEP_BREATH_CHAIN))
            return;

        instance->SetData(DATA_SHE_DEEP_BREATH_MORE, FAIL);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_phase == PHASE_START && HealthBelowPct(65))
        {
            if (Unit* victim = me->GetVictim())
                _tankGuid = victim->GetGUID();
            _phase = PHASE_BREATH;
            SetCombatMovement(false);
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            scheduler.CancelGroup(GROUP_GROUND);
            me->GetMotionMaster()->MovePoint(POINT_LIFTOFF, Phase2Position);
            return;
        }

        if (_phase == PHASE_BREATH && HealthBelowPct(40))
        {
            _phase = PHASE_END;
            instance->SetData(DATA_ONYXIA_PHASE, _phase);
            Talk(SAY_PHASE_3_TRANS);
            SetCombatMovement(true);
            _isMoving = false;
            scheduler.CancelGroup(GROUP_AIR);
            me->GetMotionMaster()->MoveLand(POINT_LAND, me->GetHomePosition());
            return;
        }

        scheduler.Update(diff, [this]
        {
            if (_phase != PHASE_BREATH)
                DoMeleeAttackIfReady();
        });
    }

private:
    void ScheduleGroundAbilities(Seconds wingBuffetMin, Seconds wingBuffetMax)
    {
        scheduler.Schedule(10s, 20s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastVictim(SPELL_FLAME_BREATH);
            context.Repeat(10s, 20s);
        })
        .Schedule(15s, 20s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastAOE(SPELL_TAIL_SWEEP);
            context.Repeat(15s, 20s);
        })
        .Schedule(2s, 5s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CLEAVE);
            context.Repeat(2s, 5s);
        })
        .Schedule(wingBuffetMin, wingBuffetMax, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastVictim(SPELL_WING_BUFFET);
            context.Repeat(15s, 30s);
        });
    }

    void MoveToAirPoint()
    {
        Position const& destination = AirPoints[_airPoint].Destination;
        me->GetMotionMaster()->MovePoint(_airPoint, { .Destination = destination, .FinalOrientation = destination.GetAbsoluteAngle(MiddleRoomPosition) });
    }

    ObjectGuid _tankGuid;
    ObjectGuid _lairGuardTriggerGuid;
    uint8 _phase;
    uint8 _airPoint;
    uint8 _whelpCount;
    bool _isMoving;
};

// 18431 - Bellowing Roar
// 17731, 69294 - Eruption
class EG_spell_onyxia_disturb_lava_fissure : public SpellScript
{
    PrepareSpellScript(EG_spell_onyxia_disturb_lava_fissure);

    void HandleDisturb(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (InstanceScript* instance = GetHitGObj()->GetInstanceScript())
            instance->SetGuidData(DATA_LAVA_FISSURE, GetHitGObj()->GetGUID());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_onyxia_disturb_lava_fissure::HandleDisturb, EFFECT_1, SPELL_EFFECT_ACTIVATE_OBJECT);
    }
};

void AddSC_boss_onyxia()
{
    RegisterOnyxiasLairCreatureAI(boss_onyxia);
    RegisterSpellScript(EG_spell_onyxia_disturb_lava_fissure);
}
