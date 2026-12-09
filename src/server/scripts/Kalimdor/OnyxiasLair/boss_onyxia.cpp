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
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <array>

enum OnyxiaMisc
{
    SAY_AGGRO = 0,
    SAY_KILL,
    SAY_PHASE_2_TRANS,
    SAY_PHASE_3_TRANS,
    EMOTE_BREATH,
    SAY_BOUNDARY_EVADE,

    SPELL_WING_BUFFET = 18500,
    SPELL_FLAME_BREATH = 18435,
    SPELL_CLEAVE = 68868,
    SPELL_TAIL_SWEEP = 68867,
    SPELL_FIREBALL = 18392,
    SPELL_BELLOWING_ROAR = 18431,
    SPELL_DEEP_BREATH_TIMER = 68800,
    SPELL_SUMMON_LAIR_GUARD = 68968,
    SPELL_SUMMON_ONYXIAN_WHELP = 20172,
    SPELL_HEATED_GROUND = 22191,
    SPELL_BREATH_NORTH_TO_SOUTH = 17086,
    SPELL_BREATH_SOUTH_TO_NORTH = 18351,
    SPELL_BREATH_EAST_TO_WEST = 18576,
    SPELL_BREATH_WEST_TO_EAST = 18609,
    SPELL_BREATH_NE_TO_SW = 18564,
    SPELL_BREATH_SE_TO_NW = 18584,
    SPELL_BREATH_SW_TO_NE = 18596,
    SPELL_BREATH_NW_TO_SE = 18617,

    SPELL_VISUAL_DEEP_BREATH = 4919,
    SPELL_VISUAL_DEEP_BREATH_CHAIN = 4880,

    NPC_LAIR_GUARD = 36561,
    NPC_WORLD_TRIGGER = 22515,

    GO_ONYXIA_EGG = 176511,

    ACHIEV_TIMED_START_EVENT = 6601,

    PHASE_START = 1,
    PHASE_BREATH,
    PHASE_END,

    POINT_GROUND_SOUTH = 8,
    POINT_TAKEOFF,
    POINT_LAND,

    GROUP_GROUND = 1,
    GROUP_AIR,
    GROUP_LAIR_GUARD,
    GROUP_WHELP_RESPAWN
};

struct OnyxiaAirPoint
{
    Position Destination;
    uint32 BreathSpell;
};

static std::array<OnyxiaAirPoint, 8> const AirPoints =
{
    {
        { { 25.16067f, -216.08244f, -58.92215f, 3.2004213f }, SPELL_BREATH_NORTH_TO_SOUTH },
        { { 12.422047f, -242.43831f, -60.561646f, 2.6292219f }, SPELL_BREATH_NE_TO_SW },
        { { -14.978153f, -245.48346f, -60.375755f, 2.0324559f }, SPELL_BREATH_EAST_TO_WEST },
        { { -63.786427f, -235.2712f, -60.19681f, 0.5779157f }, SPELL_BREATH_SE_TO_NW },
        { { -75.387505f, -215.21892f, -58.02298f, 0.0075448f }, SPELL_BREATH_SOUTH_TO_NORTH },
        { { -64.04101f, -188.51236f, -59.439896f, 5.549744f }, SPELL_BREATH_SW_TO_NE },
        { { -15.713689f, -181.3027f, -62.038284f, 4.2037554f }, SPELL_BREATH_WEST_TO_EAST },
        { { 11.944992f, -180.16212f, -60.27321f, 3.9242017f }, SPELL_BREATH_NW_TO_SE }
    }
};

static std::array<Position, 10> const RookeryPositions =
{
    {
        { -102.75786f, -198.85912f, -93.76155f, 5.131268f },
        { -107.54872f, -198.04468f, -93.883644f, 4.433136f },
        { -112.76325f, -196.49747f, -92.722244f, 0.261799f },
        { -117.191f, -196.107f, -92.73233f, 0.034907f },
        { -99.41064f, -198.543f, -93.59504f, 5.864306f },
        { -104.5892f, -233.16988f, -94.13f, 6.248279f },
        { -107.39845f, -230.61523f, -93.882454f, 1.448623f },
        { -110.02973f, -233.42484f, -93.29275f, 4.694936f },
        { -113.6534f, -231.24023f, -92.559586f, 2.565634f },
        { -115.66789f, -234.56912f, -92.65229f, 0.663225f }
    }
};

static Position const LiftoffWhelpPosition(-107.17814f, -232.05528f, -93.999115f, 6.248279f);
static Position const GroundSouthPosition(-66.3589f, -215.928f, -84.23904f, 0.0f);
static Position const TakeoffPosition(-66.3589f, -215.928f, -64.23904f, 0.0f);
static Position const LairGuardTriggerPosition(-134.40698f, -213.74207f, -70.19801f, 0.01745329f);
static Position const TunnelLairGuardPosition(-167.837936f, -200.549332f, -66.343231f, 5.598287f);

struct boss_onyxia : public BossAI
{
    boss_onyxia(Creature* creature) : BossAI(creature, DATA_ONYXIA)
    {
        Initialize();
    }

    void Initialize()
    {
        _rookeryWhelpGuids.fill(ObjectGuid::Empty);
        _phase = PHASE_START;
        _airPoint = 0;
        _firstAirStop = true;
        _landingPending = false;
        _whelpsRespawn = false;
    }

    void Reset() override
    {
        Initialize();
        SetCombatMovement(true);
        _Reset();
        _summonScheduler.CancelAll();
        me->SetReactState(REACT_AGGRESSIVE);
        instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
    }

    void JustReachedHome() override
    {
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        _JustReachedHome();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (why == EVADE_REASON_BOUNDARY)
            Talk(SAY_BOUNDARY_EVADE);

        BossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        Talk(SAY_AGGRO);
        instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
        instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
        SummonThroughTrigger(TunnelLairGuardPosition, SPELL_SUMMON_LAIR_GUARD);
    }

    void ScheduleTasks() override
    {
        ScheduleGroundAbilities();
        scheduler.Schedule(10s, 20s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastVictim(SPELL_WING_BUFFET);
            context.Repeat(15s, 30s);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        switch (summon->GetEntry())
        {
            case NPC_LAIR_GUARD:
                if (_phase != PHASE_START)
                    DoZoneInCombat(summon);
                break;
            case NPC_WHELP:
            {
                auto rookery = std::find_if(RookeryPositions.begin(), RookeryPositions.end(), [summon](Position const& position)
                {
                    return summon->GetExactDist(position) < 1.0f;
                });
                if (rookery != RookeryPositions.end())
                    _rookeryWhelpGuids[std::distance(RookeryPositions.begin(), rookery)] = summon->GetGUID();

                std::list<GameObject*> eggs;
                summon->GetGameObjectListWithEntryInGrid(eggs, GO_ONYXIA_EGG, 4.0f);
                eggs.remove_if([summon](GameObject const* egg)
                {
                    return summon->GetExactDist(egg) > 4.0f;
                });
                if (eggs.empty())
                    break;

                eggs.sort(Trinity::ObjectDistanceOrderPred(summon));
                GuidVector eggGuids;
                for (GameObject const* egg : eggs)
                    eggGuids.push_back(egg->GetGUID());

                _summonScheduler.Schedule(500ms, [this, eggGuids](TaskContext /*context*/)
                {
                    for (ObjectGuid const& eggGuid : eggGuids)
                    {
                        GameObject* egg = ObjectAccessor::GetGameObject(*me, eggGuid);
                        if (!egg || !egg->isSpawned())
                            continue;

                        SummonThroughTrigger(egg->GetPosition(), SPELL_SUMMON_ONYXIA_WHELP);
                        egg->DespawnOrUnsummon();
                        return;
                    }
                });
                break;
            }
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        auto rookeryWhelp = std::find(_rookeryWhelpGuids.begin(), _rookeryWhelpGuids.end(), summon->GetGUID());
        if (!_whelpsRespawn || rookeryWhelp == _rookeryWhelpGuids.end())
            return;

        rookeryWhelp->Clear();
        _summonScheduler.Schedule(30s, 60s, GROUP_WHELP_RESPAWN, [this, rookery = std::distance(_rookeryWhelpGuids.begin(), rookeryWhelp)](TaskContext /*context*/)
        {
            SummonThroughTrigger(RookeryPositions[rookery], SPELL_SUMMON_ONYXIAN_WHELP);
        });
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
                if (_phase != PHASE_BREATH)
                    break;

                if (id == POINT_GROUND_SOUTH)
                {
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->GetMotionMaster()->MoveTakeoff(POINT_TAKEOFF, TakeoffPosition, 10.0f);
                    instance->SetData(DATA_ONYXIA_LIFTOFF, 0);
                    _whelpsRespawn = true;
                    for (Position const& position : RookeryPositions)
                        SummonThroughTrigger(position, SPELL_SUMMON_ONYXIAN_WHELP);
                    SummonThroughTrigger(LiftoffWhelpPosition, SPELL_SUMMON_ONYXIAN_WHELP);
                }
                else if (id < AirPoints.size())
                {
                    scheduler.Schedule(_firstAirStop ? 3250ms : 1400ms, GROUP_AIR, [this, fireballsBeforeMoving = urand(3, 5)](TaskContext context)
                    {
                        if (_landingPending && context.GetRepeatCounter())
                        {
                            _phase = PHASE_END;
                            context.CancelGroup(GROUP_AIR);
                            _summonScheduler.CancelGroup(GROUP_LAIR_GUARD);
                            Talk(SAY_PHASE_3_TRANS);
                            ResetThreatList();
                            Position landPosition = GroundSouthPosition;
                            float const groundZ = me->GetMapHeight(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                            if (groundZ > INVALID_HEIGHT)
                                landPosition.Relocate(me->GetPositionX(), me->GetPositionY(), groundZ);
                            me->GetMotionMaster()->MoveLand(POINT_LAND, landPosition, 2.5f);
                            return;
                        }

                        if (context.GetRepeatCounter() >= fireballsBeforeMoving)
                        {
                            MoveToAirPoint((_airPoint + (urand(0, 1) ? 1 : AirPoints.size() - 1)) % AirPoints.size(), 8.0f);
                            return;
                        }

                        if (context.GetRepeatCounter() >= 2 && me->HasAura(SPELL_DEEP_BREATH_TIMER))
                        {
                            me->RemoveAurasDueToSpell(SPELL_DEEP_BREATH_TIMER);
                            Talk(EMOTE_BREATH);
                            me->SetFacingTo(AirPoints[_airPoint].Destination.GetOrientation());
                            DoCastSelf(AirPoints[_airPoint].BreathSpell);
                            context.Schedule(8250ms, GROUP_AIR, [this](TaskContext /*context*/)
                            {
                                MoveToAirPoint((_airPoint + AirPoints.size() / 2) % AirPoints.size(), 24.0f);
                            });
                            return;
                        }

                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 200.0f, true))
                            DoCast(target, SPELL_FIREBALL);
                        context.Repeat(3600ms);
                    });
                    _firstAirStop = false;
                }
                break;
            case EFFECT_MOTION_TYPE:
                if (id == POINT_TAKEOFF)
                    MoveToAirPoint(0, 8.0f);
                else if (id == POINT_LAND)
                {
                    me->SetCanFly(false);
                    me->SetDisableGravity(false);
                    SetCombatMovement(true);
                    scheduler.Schedule(2s, GROUP_GROUND, [this](TaskContext /*context*/)
                    {
                        _whelpsRespawn = false;
                        _summonScheduler.CancelGroup(GROUP_WHELP_RESPAWN);
                        me->SetReactState(REACT_AGGRESSIVE);
                        DoCastSelf(SPELL_BELLOWING_ROAR);
                        ScheduleGroundAbilities();
                        scheduler.Schedule(22s, 26s, GROUP_GROUND, [this](TaskContext context)
                        {
                            DoCastSelf(SPELL_BELLOWING_ROAR);
                            context.Repeat(22s, 26s);
                        });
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

        if (_phase == PHASE_START && HealthBelowPct(65) && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            _phase = PHASE_BREATH;
            Talk(SAY_PHASE_2_TRANS);
            SetCombatMovement(false);
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            ResetThreatList();
            scheduler.CancelGroup(GROUP_GROUND);
            me->GetMotionMaster()->MovePoint(POINT_GROUND_SOUTH, { .Destination = GroundSouthPosition, .FinalOrientation = GroundSouthPosition.GetOrientation() });
            _summonScheduler.Schedule(46s, GROUP_LAIR_GUARD, [this](TaskContext context)
            {
                SummonThroughTrigger(LairGuardTriggerPosition, SPELL_SUMMON_LAIR_GUARD);
                context.Repeat(46s);
            });
            scheduler.Schedule(25s, 35s, GROUP_AIR, [this](TaskContext context)
            {
                DoCastSelf(SPELL_DEEP_BREATH_TIMER, true);
                context.Repeat(37s, 62s);
            });
            return;
        }

        if (_phase == PHASE_BREATH && HealthBelowPct(40))
            _landingPending = true;

        _summonScheduler.Update(diff);
        scheduler.Update(diff, [this]
        {
            if (_phase != PHASE_BREATH)
                DoMeleeAttackIfReady();
        });
    }

private:
    void ScheduleGroundAbilities()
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
        });
    }

    void MoveToAirPoint(uint8 airPoint, float velocity)
    {
        _airPoint = airPoint;
        Position const& destination = AirPoints[airPoint].Destination;
        me->GetMotionMaster()->MovePoint(airPoint, { .Destination = destination, .FinalOrientation = destination.GetOrientation(), .Velocity = velocity });
    }

    void SummonThroughTrigger(Position const& position, uint32 spellId)
    {
        if (Creature* trigger = me->SummonCreature(NPC_WORLD_TRIGGER, position, TEMPSUMMON_TIMED_DESPAWN, 3s))
            trigger->CastSpell(trigger, spellId, CastSpellExtraArgs().SetOriginalCaster(me->GetGUID()));
    }

    TaskScheduler _summonScheduler;
    std::array<ObjectGuid, 10> _rookeryWhelpGuids;
    uint8 _phase;
    uint8 _airPoint;
    bool _firstAirStop;
    bool _landingPending;
    bool _whelpsRespawn;
};

// 18431 - Bellowing Roar
// 17731, 69294 - Eruption
class EG_spell_onyxia_disturb_lava_fissure : public SpellScript
{
    PrepareSpellScript(EG_spell_onyxia_disturb_lava_fissure);

    void FilterFissures(std::list<WorldObject*>& targets)
    {
        WorldObject* caster = GetSpell()->GetCaster();
        targets.remove_if([caster, radius = GetSpellInfo()->GetEffect(EFFECT_1).CalcRadius(caster)](WorldObject const* target)
        {
            return caster->GetExactDist(target) > radius;
        });
    }

    void HandleDisturb(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (InstanceScript* instance = GetHitGObj()->GetInstanceScript())
            instance->SetGuidData(_fissureData, GetHitGObj()->GetGUID());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_onyxia_disturb_lava_fissure::FilterFissures, EFFECT_1, TARGET_GAMEOBJECT_DEST_AREA);
        OnEffectHitTarget += SpellEffectFn(EG_spell_onyxia_disturb_lava_fissure::HandleDisturb, EFFECT_1, SPELL_EFFECT_ACTIVATE_OBJECT);
    }

    OnyxiasLairMisc _fissureData;

public:
    explicit EG_spell_onyxia_disturb_lava_fissure(OnyxiasLairMisc fissureData) : _fissureData(fissureData) { }
};

// 17086, 18351, 18564, 18576, 18584, 18596, 18609, 18617 - Breath
class EG_spell_onyxia_deep_breath : public SpellScript
{
    PrepareSpellScript(EG_spell_onyxia_deep_breath);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HEATED_GROUND });
    }

    void CastHeatedGround()
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_HEATED_GROUND, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(EG_spell_onyxia_deep_breath::CastHeatedGround);
    }
};

// 15750 - Rookery Whelp Spawn-in Spell
class EG_spell_rookery_whelp_spawn_in : public SpellScript
{
    PrepareSpellScript(EG_spell_rookery_whelp_spawn_in);

    void ClearNonAttackable()
    {
        GetCaster()->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(EG_spell_rookery_whelp_spawn_in::ClearNonAttackable);
    }
};

void AddSC_boss_onyxia()
{
    RegisterOnyxiasLairCreatureAI(boss_onyxia);
    RegisterSpellScriptWithArgs(EG_spell_onyxia_disturb_lava_fissure, "EG_spell_onyxia_bellowing_roar", DATA_LAVA_FISSURE_ROAR);
    RegisterSpellScriptWithArgs(EG_spell_onyxia_disturb_lava_fissure, "EG_spell_onyxia_eruption", DATA_LAVA_FISSURE_ERUPTION);
    RegisterSpellScript(EG_spell_onyxia_deep_breath);
    RegisterSpellScript(EG_spell_rookery_whelp_spawn_in);
}
