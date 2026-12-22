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
#include "ChaseMovementGenerator.h"
#include "CombatAI.h"
#include "Containers.h"
#include "CreatureTextMgr.h"
#include "G3DPosition.hpp"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GridNotifiers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "ScriptSystem.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SplineChain.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include <array>
#include <limits>

enum MalygosMisc
{
    EVENT_STOP_PORTAL_BEAM = 1,
    EVENT_RANDOM_PORTAL,
    EVENT_SAY_INTRO,
    EVENT_LAND_START_ENCOUNTER,
    EVENT_ARCANE_BREATH,
    EVENT_ARCANE_STORM,
    EVENT_VORTEX,
    EVENT_VORTEX_START,
    EVENT_VORTEX_SEATS,
    EVENT_VORTEX_LAND,
    EVENT_RELEASE_SPARKS,
    EVENT_POWER_SPARKS,
    EVENT_FLY_OUT_OF_PLATFORM,
    EVENT_DELAYED_REINFORCEMENTS,
    EVENT_PATHING_AROUND_PLATFORM,
    EVENT_SUMMON_ARCANE_BOMB,
    EVENT_MOVE_TO_POINT_SURGE_P_TWO,
    EVENT_MOVE_TO_DESTROY_POINT,
    EVENT_LIGHT_OBSCURE_SPACE,
    EVENT_DESTROY_PLATFORM_CHANNEL,
    EVENT_DESTROY_PLATFORM_BOOM,
    EVENT_MOVE_TO_P_THREE_POINT,
    EVENT_START_P_THREE,
    EVENT_ARCANE_PULSE,
    EVENT_SURGE_OF_POWER_P_THREE,
    EVENT_STATIC_FIELD,
    EVENT_PREVENT_SAY_SPAM_ON_KILL,
    EVENT_START_FIRST_RANDOM_PORTAL,

    EVENT_SPARK_DESCEND = 1,

    EVENT_START_PATH = 1,

    EVENT_ARCANE_SHOCK = 1,
    EVENT_HASTE_BUFF,
    EVENT_NUKE_DUMMY,

    EVENT_ARCANE_BARRAGE = 1,

    EVENT_CAST_RIDE_SPELL = 1,
    EVENT_CHECK_RIDER,

    PHASE_NOT_STARTED = 1,
    PHASE_ONE,
    PHASE_TWO,
    PHASE_THREE,

    SPELL_RANDOM_PORTAL = 56047,
    SPELL_PORTAL_BEAM = 56046,
    SPELL_BERSERK = 60670,
    SPELL_MALYGOS_BERSERK = 47008,
    SPELL_PORTAL_VISUAL_CLOSED = 55949,
    SPELL_SUMMON_POWER_SPARK = 56140,
    SPELL_POWER_SPARK_BUFF = 55852,
    SPELL_POWER_SPARK_MALYGOS = 56152,
    SPELL_ARCANE_BREATH = 56272,
    SPELL_ARCANE_STORM_P_I = 61693,
    SPELL_VORTEX_1 = 56237,
    SPELL_VORTEX_2 = 55873,
    SPELL_VORTEX_3 = 56105,
    SPELL_VORTEX_6 = 73040,
    SPELL_VORTEX_SEAT_1 = 55853,
    SPELL_VORTEX_SEAT_2 = 56263,
    SPELL_VORTEX_SEAT_3 = 56264,
    SPELL_VORTEX_SEAT_4 = 56265,
    SPELL_VORTEX_SEAT_5 = 56266,
    SPELL_VORTEX_SEAT_1_25 = 61071,
    SPELL_VORTEX_SEAT_2_25 = 61072,
    SPELL_VORTEX_SEAT_3_25 = 61073,
    SPELL_VORTEX_SEAT_4_25 = 61074,
    SPELL_VORTEX_SEAT_5_25 = 61075,
    SPELL_COOLDOWN_CREATURE_SPECIAL = 61207,
    SPELL_TELEPORT_VISUAL_ONLY = 41232,
    SPELL_ALIGN_DISK_AGGRO = 61210,
    SPELL_DUMMY_NUKE = 61215,
    SPELL_SUMMON_ARCANE_BOMB = 56429,
    SPELL_ARCANE_BOMB_TRIGGER = 56430,
    SPELL_ARCANE_BOMB_KNOCKBACK_DAMAGE = 56431,
    SPELL_ARCANE_OVERLOAD_1 = 56432,
    SPELL_SURGE_OF_POWER_P_II = 56505,
    SPELL_SURGE_OF_POWER_P_II_DAMAGE = 56548,
    SPELL_ARCANE_SHOCK = 57058,
    SPELL_HASTE = 57060,
    SPELL_HASTE_DISK = 63150,
    SPELL_ARCANE_BARRAGE = 56397,
    SPELL_ARCANE_BARRAGE_DAMAGE = 63934,
    SPELL_RIDE_RED_DRAGON_BUDDY = 56071,
    SPELL_RIDE_RED_DRAGON_TRIGGERED = 56072,
    SPELL_DESTROY_PLATFORM_CHANNEL = 58842,
    SPELL_DESTROY_PLATFORM_BOOM_VISUAL = 59084,
    SPELL_DESTROY_PLATFORM_EVENT = 59099,
    SPELL_CLEAR_ALL_DEBUFFS = 34098,
    SPELL_IMMUNE_CURSES = 64515,
    SPELL_STATIC_FIELD_MISSLE = 57430,
    SPELL_STATIC_FIELD_AURA = 57428,
    SPELL_ARCANE_PULSE = 57432,
    SPELL_SURGE_OF_POWER_PHASE_3_10 = 57407,
    SPELL_SURGE_OF_POWER_PHASE_3_25 = 60936,
    SPELL_SURGE_OF_POWER_WARNING_SELECTOR_25 = 60939,
    SPELL_ARCANE_STORM_P_III = 57459,
    SPELL_ARCANE_STORM_EXTRA_VISUAL = 57473,
    SPELL_ALEXSTRASZAS_GIFT_BEAM_VISUAL = 61023,

    POINT_NEAR_RANDOM_PORTAL_P_NONE = 1,
    POINT_LAND_APPROACH_P_NONE,
    POINT_LAND_P_ONE,
    POINT_VORTEX_P_ONE,
    POINT_LAND_AFTER_VORTEX_P_ONE,
    POINT_LIFT_IN_AIR_P_ONE,
    POINT_PHASE_ONE_TO_TWO_TRANSITION,
    POINT_FLY_OUT_OF_PLATFORM_P_TWO,
    POINT_SURGE_OF_POWER_P_TWO,
    POINT_DESTROY_PLATFORM_P_TWO,
    POINT_IDLE_P_THREE,
    POINT_SPARK_DESCENT,
    POINT_LIFT_P_TWO,
    POINT_DISK_PATH_END,
    POINT_SKYTALON_RISE,
    POINT_SKYTALON_LEAVE,

    ACTION_HANDLE_P_THREE_INTRO = 1,
    ACTION_HANDLE_RESPAWN,

    ACTION_SET_DISK_VICTIM_CHASE = 0,

    SAY_INTRO_EVENT = 0,
    SAY_START_P_ONE,
    SAY_DEEP_BREATH,
    SAY_KILLED_PLAYER_P_ONE,
    SAY_END_P_ONE,
    SAY_VORTEX = 7,
    SAY_KILLED_PLAYER_P_TWO,
    SAY_END_P_TWO,
    SAY_START_P_THREE,
    EMOTE_SURGE_OF_POWER_WARNING_P2 = 12,
    SAY_KILLED_PLAYER_P_THREE = 15,
    SAY_DEATH = 17,
    EMOTE_SURGE_OF_POWER_WARNING_P3,
    EMOTE_HIT_BERSERKER_TIMER,

    EMOTE_POWER_SPARK_SUMMONED = 0,

    ACHIEV_TIMED_START_EVENT = 20387,

    DATA_SUMMON_DEATHS = 0,
    DATA_SPARKS_HELD,

    DATA_LAST_TARGET_BARRAGE_GUID = 0,
    DATA_FIRST_SURGE_TARGET_GUID,

    NUM_MAX_SURGE_TARGETS = 3,

    SUMMON_GROUP_HOVER_DISKS = 1,
    SUMMON_GROUP_HOVER_DISKS_25 = 2,
    SUMMON_GROUP_HOVER_DISKS_25_DELAYED = 3,

    SPLINE_CHAIN_MELEE_HOVER_DISK_1 = 0,
    SPLINE_CHAIN_MELEE_HOVER_DISK_2 = 1,
    SPLINE_CHAIN_MELEE_HOVER_DISK_3 = 2,
    SPLINE_CHAIN_MELEE_HOVER_DISK_4 = 3
};

static Position const MalygosDestroyPlatformPosition(754.544f, 1301.71f, 320.0f);
static Position const MalygosVortexPosition(754.0f, 1302.0f, 286.0f);
static Position const MalygosVortexLandPosition(754.0f, 1302.0f, 266.1703f);
static Position const MalygosPlatformCenter(754.695f, 1301.66f, 266.17f);
static Position const MalygosFlyOutPosition(828.996f, 1298.84f, 300.0f);
static Position const MalygosPhaseThreeIdlePosition(755.681f, 1298.41f, 220.06f);
static Position const MalygosAlexstraszasGiftPosition(754.544f, 1301.71f, 220.0f, -0.750491f);

static constexpr std::array<uint32, 5> MalygosVortexSeatSpells =
{
    SPELL_VORTEX_SEAT_1,
    SPELL_VORTEX_SEAT_2,
    SPELL_VORTEX_SEAT_3,
    SPELL_VORTEX_SEAT_4,
    SPELL_VORTEX_SEAT_5
};

static constexpr std::array<uint32, 5> MalygosVortexSeatSpells25 =
{
    SPELL_VORTEX_SEAT_1_25,
    SPELL_VORTEX_SEAT_2_25,
    SPELL_VORTEX_SEAT_3_25,
    SPELL_VORTEX_SEAT_4_25,
    SPELL_VORTEX_SEAT_5_25
};

static std::array<Position, 16> const MalygosPhaseTwoRing =
{
    {
        { 839.92285f, 1245.245f, 283.2763f },
        { 827.34625f, 1221.818f, 283.2763f },
        { 803.2727f, 1203.8507f, 283.2763f },
        { 772.9372f, 1197.9811f, 283.2763f },
        { 732.11383f, 1200.647f, 283.2763f },
        { 693.8761f, 1217.9949f, 283.2763f },
        { 664.50385f, 1256.5388f, 283.2763f },
        { 650.14966f, 1303.4846f, 283.2763f },
        { 662.9109f, 1350.2909f, 283.2763f },
        { 677.6391f, 1377.6068f, 283.2763f },
        { 704.81976f, 1401.1621f, 283.2763f },
        { 755.2642f, 1417.0999f, 283.2763f },
        { 812.72986f, 1391.6719f, 283.2763f },
        { 848.2912f, 1358.6102f, 283.2763f },
        { 853.9227f, 1307.9115f, 283.2763f },
        { 847.1437f, 1265.5376f, 283.2763f }
    }
};

static std::array<Position, 18> const MalygosCasterDiskRing =
{
    {
        { 782.9821f, 1296.6520f, 282.1114f },
        { 779.5459f, 1287.2278f, 282.1393f },
        { 773.0028f, 1279.5200f, 282.4164f },
        { 764.3626f, 1274.4756f, 282.4731f },
        { 754.3961f, 1272.6392f, 282.4171f },
        { 744.4422f, 1274.4116f, 282.2221f },
        { 735.5749f, 1279.7422f, 281.9674f },
        { 729.2788f, 1287.1873f, 281.9943f },
        { 726.1191f, 1296.6881f, 282.2997f },
        { 725.9396f, 1306.5315f, 282.2448f },
        { 729.3045f, 1316.1224f, 281.9108f },
        { 735.8322f, 1323.6328f, 282.1887f },
        { 744.4616f, 1328.9985f, 281.9948f },
        { 754.4739f, 1330.6656f, 282.0490f },
        { 764.0740f, 1329.0533f, 281.9949f },
        { 772.8409f, 1323.9510f, 282.0770f },
        { 779.5085f, 1316.4122f, 281.9145f },
        { 782.8365f, 1306.7776f, 282.3035f }
    }
};

static constexpr std::array<uint16, 4> MalygosMeleeHoverDiskChains =
{
    SPLINE_CHAIN_MELEE_HOVER_DISK_1,
    SPLINE_CHAIN_MELEE_HOVER_DISK_2,
    SPLINE_CHAIN_MELEE_HOVER_DISK_3,
    SPLINE_CHAIN_MELEE_HOVER_DISK_4
};

struct boss_malygos : public BossAI
{
    boss_malygos(Creature* creature) : BossAI(creature, DATA_MALYGOS_EVENT)
    {
        Initialize();
        _despawned = instance->GetBossState(DATA_MALYGOS_EVENT) == FAIL;
        _phase = PHASE_NOT_STARTED;
    }

    void Initialize()
    {
        _summonDeaths = 0;
        _arcaneOverloadGUID.Clear();
        _lastHitByArcaneBarrageGUID.Clear();
        for (ObjectGuid& guid : _surgeTargetGUID)
            guid.Clear();

        _killSpamFilter = false;
        _executingVortex = false;
        _sparksHeld = false;
        _sparkPending = false;
    }

    void Reset() override
    {
        if (!_despawned)
            _Reset();

        Initialize();

        me->SetDisableGravity(true);
        me->SetCanFly(true);
        me->SetImmuneToAll(true);
        me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        if (_despawned)
            DoAction(ACTION_HANDLE_RESPAWN);

        SetPhase(PHASE_NOT_STARTED, true);
        me->SetReactState(REACT_PASSIVE);
        instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
        instance->SetBossState(DATA_MALYGOS_EVENT, NOT_STARTED);
    }

    uint32 GetData(uint32 data) const override
    {
        switch (data)
        {
            case DATA_SUMMON_DEATHS:
                return _summonDeaths;
            case DATA_SPARKS_HELD:
                return _sparksHeld;
        }

        return 0;
    }

    void SetData(uint32 data, uint32 value) override
    {
        if (data == DATA_SUMMON_DEATHS && _phase == PHASE_TWO && !_despawned)
        {
            _summonDeaths = value;

            if (_summonDeaths == (Is25ManRaid() ? 12 : 6))
                DoAction(ACTION_HANDLE_P_THREE_INTRO);
        }
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        if (type >= DATA_FIRST_SURGE_TARGET_GUID && type < DATA_FIRST_SURGE_TARGET_GUID + NUM_MAX_SURGE_TARGETS)
            return _surgeTargetGUID[type - DATA_FIRST_SURGE_TARGET_GUID];
        else if (type == DATA_LAST_TARGET_BARRAGE_GUID)
            return _lastHitByArcaneBarrageGUID;

        return ObjectGuid::Empty;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        switch (id)
        {
            case DATA_FIRST_SURGE_TARGET_GUID:
            case DATA_FIRST_SURGE_TARGET_GUID + 1:
            case DATA_FIRST_SURGE_TARGET_GUID + 2:
                _surgeTargetGUID[id - DATA_FIRST_SURGE_TARGET_GUID] = guid;
                break;
            case DATA_LAST_TARGET_BARRAGE_GUID:
                _lastHitByArcaneBarrageGUID = guid;
                break;
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_LAND_ENCOUNTER_START:
                events.CancelEventGroup(1);
                me->InterruptNonMeleeSpells(false);
                me->SetImmuneToAll(false);
                DoZoneInCombat();
                if (Creature* alexstraszaBunny = instance->GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                {
                    Position pos;
                    pos.m_positionZ = 291.7f;
                    alexstraszaBunny->GetNearPoint2D(nullptr, pos.m_positionX, pos.m_positionY, 30.0f, alexstraszaBunny->GetAbsoluteAngle(me));
                    me->GetMotionMaster()->MoveIdle();
                    me->GetMotionMaster()->MovePoint(POINT_LAND_APPROACH_P_NONE, pos, false);
                }
                break;
            case ACTION_HANDLE_P_THREE_INTRO:
                events.Reset();
                events.SetPhase(_phase);
                summons.DespawnEntry(NPC_HOVER_DISK_MELEE);
                summons.DespawnEntry(NPC_HOVER_DISK_CASTER);
                Talk(SAY_END_P_TWO);
                me->GetMap()->SetZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_DEFAULT, LIGHT_CHANGE_DIMENSIONS, 5ms);
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                events.ScheduleEvent(EVENT_MOVE_TO_DESTROY_POINT, 1ms, 0, PHASE_TWO);
                break;
            case ACTION_HANDLE_RESPAWN:
                instance->SetData(DATA_RESPAWN_IRIS, 0);
                _despawned = false;
                break;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_ARCANE_OVERLOAD)
            _arcaneOverloadGUID = summon->GetGUID();

        BossAI::JustSummoned(summon);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        Talk(SAY_START_P_ONE);
        instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
        instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);

        scheduler.Schedule(5s, [this](TaskContext context)
        {
            for (auto const& [guid, reference] : me->GetCombatManager().GetPvECombatRefs())
            {
                Unit* other = reference->GetOther(me);
                Player* player = other->GetCharmerOrOwnerPlayerOrPlayerItself();
                if ((other == player || other->GetVehicleKit()) && other->IsAlive() && player && player->IsAlive() && IsInBoundary(other))
                {
                    context.Repeat(5s);
                    return;
                }
            }

            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        DoCastSelf(SPELL_DESPAWN_DRAKES, true);
        summons.DespawnAll();
        me->GetMap()->SetZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_DEFAULT, LIGHT_DEFAULT, 1ms);
        instance->SetBossState(DATA_MALYGOS_EVENT, FAIL);
        me->DespawnOrUnsummon(0s, 30s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() != TYPEID_PLAYER && victim->GetEntry() != NPC_WYRMREST_SKYTALON)
            return;

        if (!_killSpamFilter)
        {
            switch (_phase)
            {
                case PHASE_ONE:
                    Talk(SAY_KILLED_PLAYER_P_ONE);
                    events.ScheduleEvent(EVENT_PREVENT_SAY_SPAM_ON_KILL, 5s, 0, _phase);
                    _killSpamFilter = true;
                    break;
                case PHASE_TWO:
                    Talk(SAY_KILLED_PLAYER_P_TWO);
                    events.ScheduleEvent(EVENT_PREVENT_SAY_SPAM_ON_KILL, 5s, 0, _phase);
                    _killSpamFilter = true;
                    break;
                case PHASE_THREE:
                    Talk(SAY_KILLED_PLAYER_P_THREE, victim);
                    events.ScheduleEvent(EVENT_PREVENT_SAY_SPAM_ON_KILL, 10s, 0, _phase);
                    _killSpamFilter = true;
                    break;
            }
        }
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_MALYGOS_BERSERK)
            Talk(EMOTE_HIT_BERSERKER_TIMER);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_NEAR_RANDOM_PORTAL_P_NONE:
                if (Creature* portal = me->FindNearestCreatureWithOptions(31.0f, { .CreatureId = NPC_PORTAL_TRIGGER, .IsAlive = true }))
                {
                    events.ScheduleEvent(EVENT_STOP_PORTAL_BEAM, 10s, 1, PHASE_NOT_STARTED);
                    events.ScheduleEvent(EVENT_RANDOM_PORTAL, 13s, 1, PHASE_NOT_STARTED);
                    DoCast(portal, SPELL_PORTAL_BEAM);
                }
                break;
            case POINT_LAND_APPROACH_P_NONE:
                me->GetMotionMaster()->MoveLand(POINT_LAND_P_ONE, { me->GetPositionX(), me->GetPositionY(), 267.2342f }, 10.0f);
                break;
            case POINT_LAND_P_ONE:
                me->SetDisableGravity(false);
                me->SetCanFly(false);
                me->GetMotionMaster()->MoveIdle();
                events.ScheduleEvent(EVENT_LAND_START_ENCOUNTER, 3s, 1, PHASE_NOT_STARTED);
                break;
            case POINT_LAND_AFTER_VORTEX_P_ONE:
                me->SetDisableGravity(false);
                me->SetCanFly(false);
                _executingVortex = false;
                _sparksHeld = false;
                me->SetReactState(REACT_AGGRESSIVE);
                DoCastSelf(SPELL_COOLDOWN_CREATURE_SPECIAL, true);
                if (_sparkPending)
                {
                    _sparkPending = false;
                    events.ScheduleEvent(EVENT_POWER_SPARKS, 1ms, 0, PHASE_ONE);
                }
                events.ScheduleEvent(EVENT_ARCANE_STORM, 7s, 9s, 0, PHASE_ONE);
                events.ScheduleEvent(EVENT_ARCANE_BREATH, 6s, 9s, 0, PHASE_ONE);
                break;
            case POINT_LIFT_IN_AIR_P_ONE:
                me->GetMotionMaster()->MovePoint(POINT_VORTEX_P_ONE, MalygosVortexPosition, false);
                break;
            case POINT_LIFT_P_TWO:
                me->GetMotionMaster()->MovePoint(POINT_PHASE_ONE_TO_TWO_TRANSITION, { me->GetPositionX(), me->GetPositionY(), 300.0f }, false);
                break;
            case POINT_PHASE_ONE_TO_TWO_TRANSITION:
                me->GetMap()->SetZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_DEFAULT, LIGHT_ARCANE_RUNES, 5ms);
                events.ScheduleEvent(EVENT_FLY_OUT_OF_PLATFORM, 17s, 0, PHASE_TWO);
                break;
            case POINT_FLY_OUT_OF_PLATFORM_P_TWO:
                me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
                if (Creature* alexstraszaBunny = instance->GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                    me->SetFacingToObject(alexstraszaBunny);
                DoCastSelf(SPELL_SUMMON_ARCANE_BOMB, true);
                events.ScheduleEvent(EVENT_SUMMON_ARCANE_BOMB, 2s, 3s, 0, PHASE_TWO);
                break;
            case POINT_SURGE_OF_POWER_P_TWO:
                Talk(EMOTE_SURGE_OF_POWER_WARNING_P2, instance->GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID));
                DoCastAOE(SPELL_SURGE_OF_POWER_P_II, true);
                events.ScheduleEvent(EVENT_PATHING_AROUND_PLATFORM, 9s, 0, PHASE_TWO);
                events.ScheduleEvent(EVENT_SUMMON_ARCANE_BOMB, 10s, 0, PHASE_TWO);
                break;
            case POINT_DESTROY_PLATFORM_P_TWO:
                events.ScheduleEvent(EVENT_LIGHT_OBSCURE_SPACE, 1s, 0, PHASE_TWO);
                break;
            case POINT_IDLE_P_THREE:
                me->SetControlled(true, UNIT_STATE_ROOT);
                events.ScheduleEvent(EVENT_START_P_THREE, 5s, 0, PHASE_TWO);
                break;
        }
    }

    void DamageTaken(Unit* /*cause*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (damage < me->GetHealth())
            return;

        if (_phase != PHASE_THREE)
            damage = me->GetHealth() - 1;
        else
            me->SetControlled(false, UNIT_STATE_ROOT);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        if (!me->IsInWorld() || (!UpdateVictim() && _phase != PHASE_NOT_STARTED))
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) && _phase != PHASE_NOT_STARTED)
            return;

        if (_phase == PHASE_ONE && !_executingVortex && me->GetHealthPct() <= 50.0f)
        {
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            SetPhase(PHASE_TWO, true);
            Talk(SAY_END_P_ONE);
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_START_FIRST_RANDOM_PORTAL:
                case EVENT_RANDOM_PORTAL:
                    DoCastAOE(SPELL_RANDOM_PORTAL, { SPELLVALUE_MAX_TARGETS,1 });
                    break;
                case EVENT_STOP_PORTAL_BEAM:
                    me->InterruptNonMeleeSpells(true);
                    break;
                case EVENT_LAND_START_ENCOUNTER:
                    if (Creature* alexstraszaBunny = instance->GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                        me->SetFacingToObject(alexstraszaBunny);
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                    DoCastSelf(SPELL_BERSERK);
                    SetPhase(PHASE_ONE, true);
                    break;
                case EVENT_SAY_INTRO:
                    Talk(SAY_INTRO_EVENT);
                    events.ScheduleEvent(EVENT_SAY_INTRO, 64s, 118s, 1, PHASE_NOT_STARTED);
                    break;
                case EVENT_VORTEX:
                    _executingVortex = true;
                    _sparksHeld = true;
                    Talk(SAY_VORTEX);
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    events.CancelEvent(EVENT_ARCANE_BREATH);
                    events.CancelEvent(EVENT_ARCANE_STORM);
                    LiftUp(POINT_LIFT_IN_AIR_P_ONE);
                    events.ScheduleEvent(EVENT_VORTEX_START, 6s, 0, PHASE_ONE);
                    events.ScheduleEvent(EVENT_VORTEX, 66s, 70s, 0, PHASE_ONE);
                    break;
                case EVENT_VORTEX_START:
                    if (Creature* worldTrigger = instance->GetCreature(DATA_WORLD_TRIGGER))
                        worldTrigger->CastSpell(worldTrigger, SPELL_VORTEX_2, true);
                    DoCastSelf(SPELL_VORTEX_1, true);
                    events.ScheduleEvent(EVENT_VORTEX_SEATS, 1200ms, 0, PHASE_ONE);
                    events.ScheduleEvent(EVENT_RELEASE_SPARKS, 10s, 0, PHASE_ONE);
                    events.ScheduleEvent(EVENT_VORTEX_LAND, 15s, 0, PHASE_ONE);
                    break;
                case EVENT_RELEASE_SPARKS:
                    _sparksHeld = false;
                    break;
                case EVENT_VORTEX_SEATS:
                    DoCastAOE(SPELL_VORTEX_3, true);
                    break;
                case EVENT_VORTEX_LAND:
                    me->RemoveAurasDueToSpell(SPELL_VORTEX_1);
                    me->GetMotionMaster()->MoveLand(POINT_LAND_AFTER_VORTEX_P_ONE, MalygosVortexLandPosition, 10.0f);
                    break;
                case EVENT_POWER_SPARKS:
                    if (_executingVortex)
                    {
                        _sparkPending = true;
                        break;
                    }

                    DoCastAOE(SPELL_SUMMON_POWER_SPARK, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellMod(SPELLVALUE_MAX_TARGETS, 1));
                    events.ScheduleEvent(EVENT_POWER_SPARKS, 30s, 0, PHASE_ONE);
                    break;
                case EVENT_ARCANE_BREATH:
                    me->CastSpell(me->GetVictim(), SPELL_ARCANE_BREATH);
                    events.ScheduleEvent(EVENT_ARCANE_BREATH, 20s, 0, PHASE_ONE);
                    break;
                case EVENT_ARCANE_STORM:
                    if (_phase == PHASE_ONE)
                    {
                        DoCastAOE(SPELL_ARCANE_STORM_P_I, true);
                        events.ScheduleEvent(EVENT_ARCANE_STORM, 10s, 0, PHASE_ONE);
                    }
                    else if (_phase == PHASE_THREE)
                    {
                        DoCastAOE(SPELL_ARCANE_STORM_P_III, true);
                        events.ScheduleEvent(EVENT_ARCANE_STORM, 6s, 12s, 0, PHASE_THREE);
                    }
                    break;
                case EVENT_FLY_OUT_OF_PLATFORM:
                    me->GetMotionMaster()->MovePoint(POINT_FLY_OUT_OF_PLATFORM_P_TWO, MalygosFlyOutPosition, false);
                    me->SummonCreatureGroup(SUMMON_GROUP_HOVER_DISKS);
                    if (Is25ManRaid())
                    {
                        me->SummonCreatureGroup(SUMMON_GROUP_HOVER_DISKS_25);
                        events.ScheduleEvent(EVENT_DELAYED_REINFORCEMENTS, 1s, 0, PHASE_TWO);
                    }
                    break;
                case EVENT_DELAYED_REINFORCEMENTS:
                    me->SummonCreatureGroup(SUMMON_GROUP_HOVER_DISKS_25_DELAYED);
                    break;
                case EVENT_PATHING_AROUND_PLATFORM:
                {
                    float const moverAngle = MalygosPlatformCenter.GetAbsoluteAngle(me);
                    size_t start = 0;
                    float nearestDistance = 2.0f * float(M_PI);
                    for (size_t i = 0; i < MalygosPhaseTwoRing.size(); ++i)
                    {
                        float const distance = Position::NormalizeOrientation(moverAngle - MalygosPlatformCenter.GetAbsoluteAngle(MalygosPhaseTwoRing[i]));
                        if (distance > float(M_PI) / 36.0f && distance < nearestDistance)
                        {
                            nearestDistance = distance;
                            start = i;
                        }
                    }

                    me->GetMotionMaster()->LaunchMoveSpline([this, start](Movement::MoveSplineInit& init)
                    {
                        Movement::PointsArray path;
                        path.push_back(PositionToVector3(me->GetPosition()));
                        for (size_t i = 0; i < MalygosPhaseTwoRing.size(); ++i)
                            path.push_back(PositionToVector3(MalygosPhaseTwoRing[(start + i) % MalygosPhaseTwoRing.size()]));
                        init.MovebyPath(path);
                        init.SetCyclic();
                        init.SetFly();
                        init.SetVelocity(20.0f);
                    });
                    break;
                }
                case EVENT_MOVE_TO_POINT_SURGE_P_TWO:
                {
                    events.CancelEvent(EVENT_SUMMON_ARCANE_BOMB);
                    events.CancelEvent(EVENT_PATHING_AROUND_PLATFORM);
                    Talk(SAY_DEEP_BREATH);
                    G3D::Vector3 const anchor = PositionToVector3(MalygosDestroyPlatformPosition);
                    G3D::Vector3 const surgePoint = anchor + (PositionToVector3(me->GetPosition()) - anchor).direction() * 10.0f;
                    me->GetMotionMaster()->MovePoint(POINT_SURGE_OF_POWER_P_TWO, { surgePoint.x, surgePoint.y, surgePoint.z }, false);
                    events.ScheduleEvent(EVENT_MOVE_TO_POINT_SURGE_P_TWO, 62s, 0, PHASE_TWO);
                    break;
                }
                case EVENT_SUMMON_ARCANE_BOMB:
                    me->StopMoving();
                    if (Creature* alexstraszaBunny = instance->GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                        me->SetFacingToObject(alexstraszaBunny);
                    DoCastSelf(SPELL_SUMMON_ARCANE_BOMB, true);
                    if (Creature* overload = ObjectAccessor::GetCreature(*me, _arcaneOverloadGUID))
                        DoCast(overload, SPELL_ARCANE_BOMB_TRIGGER, true);
                    _arcaneOverloadGUID.Clear();
                    events.ScheduleEvent(EVENT_PATHING_AROUND_PLATFORM, 1s, 0, PHASE_TWO);
                    events.ScheduleEvent(EVENT_SUMMON_ARCANE_BOMB, 15s, 17s, 0, PHASE_TWO);
                    break;
                case EVENT_ARCANE_PULSE:
                    if (SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* target)
                    {
                        return target->IsWithinDist2d(me, 30.0f) && std::abs(target->GetPositionZ() - me->GetPositionZ()) <= 30.0f;
                    }))
                        DoCastAOE(SPELL_ARCANE_PULSE, true);
                    events.ScheduleEvent(EVENT_ARCANE_PULSE, 2s, 0, PHASE_THREE);
                    break;
                case EVENT_MOVE_TO_DESTROY_POINT:
                    me->GetMotionMaster()->MovePoint(POINT_DESTROY_PLATFORM_P_TWO, MalygosDestroyPlatformPosition);
                    break;
                case EVENT_LIGHT_OBSCURE_SPACE:
                    me->GetMap()->SetZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_DEFAULT, LIGHT_OBSCURE_SPACE, 5ms);
                    events.ScheduleEvent(EVENT_DESTROY_PLATFORM_CHANNEL, 3s, 0, PHASE_TWO);
                    break;
                case EVENT_DESTROY_PLATFORM_CHANNEL:
                    DoCastSelf(SPELL_DESTROY_PLATFORM_CHANNEL);
                    events.ScheduleEvent(EVENT_DESTROY_PLATFORM_BOOM, 3s, 4s, 0, PHASE_TWO);
                    events.ScheduleEvent(EVENT_MOVE_TO_P_THREE_POINT, 11s, 0, PHASE_TWO);
                    break;
                case EVENT_DESTROY_PLATFORM_BOOM:
                    summons.DespawnEntry(NPC_ARCANE_OVERLOAD);
                    if (Creature* alexstraszaBunny = instance->GetCreature(DATA_ALEXSTRASZA_BUNNY_GUID))
                        alexstraszaBunny->CastSpell(alexstraszaBunny, SPELL_DESTROY_PLATFORM_BOOM_VISUAL);
                    break;
                case EVENT_MOVE_TO_P_THREE_POINT:
                    Talk(SAY_START_P_THREE);
                    me->GetMotionMaster()->MovePoint(POINT_IDLE_P_THREE, MalygosPhaseThreeIdlePosition);
                    break;
                case EVENT_START_P_THREE:
                    me->GetMap()->SetZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_DEFAULT, LIGHT_OBSCURE_ARCANE_RUNES, 5ms);
                    DoCast(me, SPELL_CLEAR_ALL_DEBUFFS);
                    DoCast(me, SPELL_IMMUNE_CURSES);
                    me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                    SetPhase(PHASE_THREE, true);
                    break;
                case EVENT_SURGE_OF_POWER_P_THREE:
                    if (!Is25ManRaid())
                    {
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [](Unit const* target)
                        {
                            return target->GetTypeId() == TYPEID_PLAYER || target->GetEntry() == NPC_WYRMREST_SKYTALON;
                        }))
                        {
                            Unit* warned = target->GetVehicleKit() ? target->GetVehicleKit()->GetPassenger(0) : target;
                            if (warned && warned->GetTypeId() == TYPEID_PLAYER)
                            {
                                Talk(EMOTE_SURGE_OF_POWER_WARNING_P3, warned);
                                DoCast(target, SPELL_SURGE_OF_POWER_PHASE_3_10, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
                            }
                        }
                    }
                    else
                    {
                        for (ObjectGuid& guid : _surgeTargetGUID)
                            guid.Clear();

                        DoCastAOE(SPELL_SURGE_OF_POWER_WARNING_SELECTOR_25, true);
                    }

                    events.ScheduleEvent(EVENT_SURGE_OF_POWER_P_THREE, 6s, 15s, 0, PHASE_THREE);
                    break;
                case EVENT_STATIC_FIELD:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, false, true, SPELL_RIDE_RED_DRAGON_BUDDY))
                        DoCast(target, SPELL_STATIC_FIELD_MISSLE, true);

                    events.ScheduleEvent(EVENT_STATIC_FIELD, 15s, 22s, 0, PHASE_THREE);
                    break;
                case EVENT_PREVENT_SAY_SPAM_ON_KILL:
                    _killSpamFilter = false;
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING) && _phase != PHASE_NOT_STARTED)
                return;
        }

        if (_phase != PHASE_THREE)
            DoMeleeAttackIfReady();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->instance->PermBindAllPlayers();
        Talk(SAY_DEATH);
        if (Creature* alexstraszaGiftBoxBunny = instance->GetCreature(DATA_GIFT_BOX_BUNNY_GUID))
            alexstraszaGiftBoxBunny->SummonGameObject(RAID_MODE(GO_HEART_OF_MAGIC_10, GO_HEART_OF_MAGIC_25), MalygosHeartOfMagicPosition, QuaternionData(), 0s);

        me->DespawnOrUnsummon(3s);
    }

private:
    void SetPhase(uint8 phase, bool setEvents = false)
    {
        events.Reset();
        events.SetPhase(phase);
        _phase = phase;
        _killSpamFilter = false;
        if (setEvents)
            SetPhaseEvents();
    }

    void SetPhaseEvents()
    {
        switch (_phase)
        {
            case PHASE_NOT_STARTED:
                events.ScheduleEvent(EVENT_SAY_INTRO, 64s, 118s, 1, _phase);
                events.ScheduleEvent(EVENT_START_FIRST_RANDOM_PORTAL, 11s, 1, _phase);
                break;
            case PHASE_ONE:
                events.ScheduleEvent(EVENT_ARCANE_BREATH, 8s, 10s, 0, _phase);
                events.ScheduleEvent(EVENT_ARCANE_STORM, 0s, 2s, 0, _phase);
                events.ScheduleEvent(EVENT_VORTEX, 26s, 31s, 0, _phase);
                events.ScheduleEvent(EVENT_POWER_SPARKS, 19s, 23s, 0, _phase);
                break;
            case PHASE_TWO:
                events.ScheduleEvent(EVENT_MOVE_TO_POINT_SURGE_P_TWO, 85s, 87s, 0, _phase);
                LiftUp(POINT_LIFT_P_TWO);
                break;
            case PHASE_THREE:
                events.ScheduleEvent(EVENT_ARCANE_PULSE, 3s, 0, _phase);
                events.ScheduleEvent(EVENT_ARCANE_STORM, 11s, 19s, 0, _phase);
                events.ScheduleEvent(EVENT_SURGE_OF_POWER_P_THREE, 3s, 5s, 0, _phase);
                events.ScheduleEvent(EVENT_STATIC_FIELD, 15s, 22s, 0, _phase);
                break;
        }
    }

    void LiftUp(uint32 pointId)
    {
        me->GetMotionMaster()->Clear(MOTION_PRIORITY_NORMAL);
        me->SetDisableGravity(true);
        me->SetCanFly(true);
        me->GetMotionMaster()->LaunchMoveSpline([this](Movement::MoveSplineInit& init)
        {
            init.MoveTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 20.0f, false);
            init.SetAnimation(AnimTier::Fly);
            init.SetVelocity(10.0f);
        }, pointId);
    }

    uint8 _phase;
    uint8 _summonDeaths;
    ObjectGuid _arcaneOverloadGUID;
    ObjectGuid _lastHitByArcaneBarrageGUID;
    std::array<ObjectGuid, NUM_MAX_SURGE_TARGETS> _surgeTargetGUID;

    bool _killSpamFilter;
    bool _despawned;
    bool _executingVortex;
    bool _sparksHeld;
    bool _sparkPending;
};

struct npc_power_spark : public ScriptedAI
{
    npc_power_spark(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _descended(false), _sacrificed(false)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Talk(EMOTE_POWER_SPARK_SUMMONED, summoner);
        _events.ScheduleEvent(EVENT_SPARK_DESCEND, 2s, 3s);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_sacrificed || !_descended || who->GetEntry() != NPC_MALYGOS || !who->IsInCombat() || who->GetDistance(me) > 1.5f || who->ToCreature()->AI()->GetData(DATA_SPARKS_HELD))
            return;

        if (DoCast(who, SPELL_POWER_SPARK_MALYGOS, true) != SPELL_CAST_OK)
            return;

        _sacrificed = true;
        me->GetMotionMaster()->Clear();
    }

    void AttackStart(Unit*) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_SPARK_DESCENT)
            _descended = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsAlive())
            return;

        if (_instance->GetBossState(DATA_MALYGOS_EVENT) != IN_PROGRESS)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_SPARK_DESCEND)
            me->GetMotionMaster()->MovePoint(POINT_SPARK_DESCENT, { .Destination = { me->GetPositionX(), me->GetPositionY(), 279.05557f }, .GeneratePath = false, .Velocity = 12.0f });

        if (!_descended || _sacrificed)
            return;

        Creature* malygos = _instance->GetCreature(DATA_MALYGOS);
        if (!malygos)
            return;

        if (malygos->AI()->GetData(DATA_SPARKS_HELD))
        {
            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == CHASE_MOTION_TYPE)
            {
                me->GetMotionMaster()->Clear(MOTION_PRIORITY_NORMAL);
                me->StopMoving();
            }
            return;
        }

        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != CHASE_MOTION_TYPE)
            me->GetMotionMaster()->MoveChase(malygos, 0.f, false);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_POWER_SPARK_BUFF, true);
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    bool _descended;
    bool _sacrificed;
};

struct HoverDiskAI : public VehicleAI
{
    HoverDiskAI(Creature* creature) : VehicleAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_START_PATH, 2s);
    }

    void PassengerBoarded(Unit* unit, int8 /*seat*/, bool apply) override
    {
        if (apply)
        {
            if (unit->GetTypeId() == TYPEID_UNIT)
                unit->CastSpell(unit, SPELL_TELEPORT_VISUAL_ONLY);
            else if (unit->GetTypeId() == TYPEID_PLAYER)
            {
                me->SetDisableGravity(true);
                me->SetCanFly(true);
            }
            return;
        }

        _events.CancelEvent(EVENT_START_PATH);
        me->GetMotionMaster()->Clear(MOTION_SLOT_ACTIVE);
        me->SetFaction(FACTION_FRIENDLY);
        me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        me->SetImmuneToNPC(true);
        me->SetDisableGravity(false);
        me->SetCanFly(false);
        me->GetMotionMaster()->MoveFall(0, MalygosPlatformCenter.GetPositionZ());
    }

    void GetUnitVehicleExitParameters(UnitVehicleExitParameters& parameters, Unit* passenger) override
    {
        if (!passenger->IsAlive())
            parameters.Despawn = false;
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_START_PATH)
            StartPath();
    }

private:
    virtual void StartPath() = 0;

    EventMap _events;
};

struct npc_melee_hover_disk : public HoverDiskAI
{
    npc_melee_hover_disk(Creature* creature) : HoverDiskAI(creature) { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != SPLINE_CHAIN_MOTION_TYPE || id != POINT_DISK_PATH_END)
            return;

        if (Vehicle* hoverDisk = me->GetVehicleKit())
            if (Unit* passenger = hoverDisk->GetPassenger(0))
                if (Creature* lordPassenger = passenger->ToCreature())
                    lordPassenger->AI()->DoAction(ACTION_SET_DISK_VICTIM_CHASE);
    }

private:
    void StartPath() override
    {
        uint16 nearestChain = SPLINE_CHAIN_MELEE_HOVER_DISK_1;
        float nearestDistance = std::numeric_limits<float>::max();
        for (uint16 chainId : MalygosMeleeHoverDiskChains)
        {
            std::vector<SplineChainLink> const* chain = sScriptSystemMgr->GetSplineChain(me, chainId);
            if (!chain)
                continue;

            G3D::Vector3 const& start = chain->front().Points.front();
            float const distance = me->GetExactDistSq(start.x, start.y, start.z);
            if (distance < nearestDistance)
            {
                nearestDistance = distance;
                nearestChain = chainId;
            }
        }

        me->GetMotionMaster()->MoveAlongSplineChain(POINT_DISK_PATH_END, nearestChain, false);
    }
};

struct npc_caster_hover_disk : public HoverDiskAI
{
    npc_caster_hover_disk(Creature* creature) : HoverDiskAI(creature) { }

private:
    void StartPath() override
    {
        float const moverAngle = MalygosPlatformCenter.GetAbsoluteAngle(me);
        size_t start = 0;
        float nearestDistance = 2.0f * float(M_PI);
        for (size_t i = 0; i < MalygosCasterDiskRing.size(); ++i)
        {
            float const distance = Position::NormalizeOrientation(moverAngle - MalygosPlatformCenter.GetAbsoluteAngle(MalygosCasterDiskRing[i]));
            if (distance > float(M_PI) / 36.0f && distance < nearestDistance)
            {
                nearestDistance = distance;
                start = i;
            }
        }

        me->GetMotionMaster()->LaunchMoveSpline([this, start](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray path;
            path.push_back(PositionToVector3(me->GetPosition()));
            for (size_t i = 0; i < MalygosCasterDiskRing.size(); ++i)
                path.push_back(PositionToVector3(MalygosCasterDiskRing[(start + i) % MalygosCasterDiskRing.size()]));
            init.MovebyPath(path);
            init.SetCyclic();
            init.SetFly();
            init.SetVelocity(2.5f);
        });
    }
};

struct npc_nexus_lord : public ScriptedAI
{
    npc_nexus_lord(Creature* creature) : ScriptedAI(creature)
    {
        _instance = creature->GetInstanceScript();
        creature->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        _events.Reset();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 /*action*/) override
    {
        if (Unit* disk = me->GetVehicleBase())
            disk->SetImmuneToPC(false);

        me->SetReactState(REACT_AGGRESSIVE);
        _events.ScheduleEvent(EVENT_NUKE_DUMMY, 1ms);
        _events.ScheduleEvent(EVENT_ARCANE_SHOCK, 2s);
        _events.ScheduleEvent(EVENT_HASTE_BUFF, 1s, 10s);
        DoZoneInCombat();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ARCANE_SHOCK:
                    if (Unit* victim = SelectTarget(SelectTargetMethod::Random, 0, 5.0f, true))
                        DoCast(victim, SPELL_ARCANE_SHOCK);
                    _events.ScheduleEvent(EVENT_ARCANE_SHOCK, 7s, 15s);
                    break;
                case EVENT_HASTE_BUFF:
                    DoCastSelf(SPELL_HASTE_DISK);
                    DoCastSelf(SPELL_HASTE);
                    _events.ScheduleEvent(EVENT_HASTE_BUFF, 40s);
                    break;
                case EVENT_NUKE_DUMMY:
                    if (!me->IsWithinMeleeRange(me->GetVictim()))
                        DoCastVictim(SPELL_DUMMY_NUKE);
                    DoCast(me, SPELL_ALIGN_DISK_AGGRO, true);
                    _events.ScheduleEvent(EVENT_NUKE_DUMMY, 1s);
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* malygos = _instance->GetCreature(DATA_MALYGOS))
            malygos->AI()->SetData(DATA_SUMMON_DEATHS, malygos->AI()->GetData(DATA_SUMMON_DEATHS) + 1);
    }

private:
    InstanceScript* _instance;
    EventMap _events;
};

struct npc_scion_of_eternity : public ScriptedAI
{
    npc_scion_of_eternity(Creature* creature) : ScriptedAI(creature)
    {
        _instance = creature->GetInstanceScript();
    }

    void Reset() override
    {
        _events.Reset();
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 14s, 29s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
    }

    void AttackStart(Unit* /*target*/) override
    {
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ARCANE_BARRAGE:
                    DoCast(me, SPELL_ARCANE_BARRAGE);
                    _events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 3s, 15s);
                    break;
            }
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* malygos = _instance->GetCreature(DATA_MALYGOS))
            malygos->AI()->SetData(DATA_SUMMON_DEATHS, malygos->AI()->GetData(DATA_SUMMON_DEATHS) + 1);
    }

private:
    InstanceScript* _instance;
    EventMap _events;
};

struct npc_wyrmrest_skytalon : public VehicleAI
{
    npc_wyrmrest_skytalon(Creature* creature) : VehicleAI(creature)
    {
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _summoner.Clear();
        if (Player* player = summoner->ToPlayer())
        {
            _summoner = player->GetGUID();
            _events.ScheduleEvent(EVENT_CAST_RIDE_SPELL, 1200ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        VehicleAI::UpdateAI(diff);
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CAST_RIDE_SPELL:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, _summoner))
                    {
                        _events.ScheduleEvent(EVENT_CHECK_RIDER, 1s);
                        me->CastSpell(player, SPELL_RIDE_RED_DRAGON_TRIGGERED, true);
                    }
                    else
                        me->DespawnOrUnsummon();
                    break;
                case EVENT_CHECK_RIDER:
                    me->DespawnOrUnsummon();
                    break;
            }
        }
    }

    void PassengerBoarded(Unit* /*unit*/, int8 /*seat*/, bool apply) override
    {
        if (apply)
        {
            _events.CancelEvent(EVENT_CHECK_RIDER);
            me->GetMotionMaster()->MovePoint(POINT_SKYTALON_RISE, { me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 87.51f }, false);
            return;
        }

        me->DespawnOrUnsummon(3500ms);
        me->GetMotionMaster()->MovePoint(POINT_SKYTALON_LEAVE, { .Destination = me->GetPositionWithOffset({ 21.2132f, 0.0f, 21.2132f }), .GeneratePath = false, .Velocity = 30.0f });
    }

private:
    ObjectGuid _summoner;
    EventMap _events;
};

struct npc_static_field : public ScriptedAI
{
    npc_static_field(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_STATIC_FIELD_AURA, true);
        me->DespawnOrUnsummon(34s);
    }
};

// 56046 - Portal Beam
class spell_malygos_portal_beam : public AuraScript
{
    PrepareAuraScript(spell_malygos_portal_beam);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_PORTAL_VISUAL_CLOSED });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_PORTAL_VISUAL_CLOSED);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_PORTAL_VISUAL_CLOSED, true);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_malygos_portal_beam::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_malygos_portal_beam::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 61236 - Portal Opened Visual
class EG_spell_malygos_portal_opened_visual : public AuraScript
{
    PrepareAuraScript(EG_spell_malygos_portal_opened_visual);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PORTAL_VISUAL_CLOSED });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_PORTAL_VISUAL_CLOSED);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        GetTarget()->CastSpell(GetTarget(), SPELL_PORTAL_VISUAL_CLOSED, true);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(EG_spell_malygos_portal_opened_visual::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_malygos_portal_opened_visual::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 56152 - Power Spark
class EG_spell_malygos_power_spark_sacrifice : public SpellScript
{
    PrepareSpellScript(EG_spell_malygos_power_spark_sacrifice);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    void DespawnCaster()
    {
        GetCaster()->ToCreature()->DespawnOrUnsummon(1500ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(EG_spell_malygos_power_spark_sacrifice::DespawnCaster);
    }
};

// 56047 - Random Portal
class spell_malygos_random_portal : public SpellScript
{
    PrepareSpellScript(spell_malygos_random_portal);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Creature* malygos = GetCaster()->ToCreature();
        if (Creature* target = GetHitCreature())
        {
            Position pos;
            pos.m_positionZ = target->GetPositionZ();
            target->GetNearPoint2D(nullptr, pos.m_positionX, pos.m_positionY, frand(29.1f, 30.0f), target->GetAbsoluteAngle(malygos));
            malygos->GetMotionMaster()->MovePoint(POINT_NEAR_RANDOM_PORTAL_P_NONE, pos);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_malygos_random_portal::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 57459, 61693, 61694 - Arcane Storm
class spell_malygos_arcane_storm : public SpellScript
{
    PrepareSpellScript(spell_malygos_arcane_storm);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_ARCANE_STORM_EXTRA_VISUAL });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        Trinity::Containers::RandomResize(targets, GetCaster()->GetMap()->Is25ManRaid() ? 10 : 4);
    }

    void HandleVisual(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitUnit())
            return;

        GetCaster()->CastSpell(GetHitUnit(), SPELL_ARCANE_STORM_EXTRA_VISUAL, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_malygos_arcane_storm::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectLaunchTarget += SpellEffectFn(spell_malygos_arcane_storm::HandleVisual, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 56105 - Vortex
class spell_malygos_vortex_dummy : public SpellScript
{
    PrepareSpellScript(spell_malygos_vortex_dummy);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(MalygosVortexSeatSpells) && ValidateSpellInfo(MalygosVortexSeatSpells25);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        uint32 vehicle = _seatIndex++ / 5;
        if (vehicle >= MalygosVortexSeatSpells.size())
            return;

        player->CastSpell(nullptr, (player->GetMap()->Is25ManRaid() ? MalygosVortexSeatSpells25 : MalygosVortexSeatSpells)[vehicle], true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_malygos_vortex_dummy::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
    }

    uint32 _seatIndex = 0;
};

// 55853, 56263, 56264, 56265, 56266, 61071, 61072, 61073, 61074, 61075 - Vortex
class EG_spell_malygos_vortex_seat : public AuraScript
{
    PrepareAuraScript(EG_spell_malygos_vortex_seat);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_VORTEX_6 });
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* passenger = GetCaster())
            GetTarget()->CastSpell(passenger, SPELL_VORTEX_6, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_malygos_vortex_seat::AfterRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
    }
};

class EyeOfEternityMalygosExactDistanceCheck
{
    public:
        EyeOfEternityMalygosExactDistanceCheck(Unit* source, float dist) : _source(source), _dist(dist) { }

        bool operator()(WorldObject* unit)
        {
            return _source->GetExactDist2d(unit) > _dist;
        }

    private:
        Unit* _source;
        float _dist;
};

// 56438 - Arcane Overload
class spell_arcane_overload : public SpellScript
{
    PrepareSpellScript(spell_arcane_overload);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    void ResizeEffectRadiusTargetChecker(std::list<WorldObject*>& targets)
    {
        Creature* arcaneOverload = GetCaster()->ToCreature();
        targets.remove_if(EyeOfEternityMalygosExactDistanceCheck(arcaneOverload,
            GetEffectInfo(EFFECT_0).CalcRadius(arcaneOverload) * arcaneOverload->GetObjectScale()));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_arcane_overload::ResizeEffectRadiusTargetChecker, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 56430 - Arcane Bomb
class EG_spell_malygos_arcane_bomb : public SpellScript
{
    PrepareSpellScript(EG_spell_malygos_arcane_bomb);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ARCANE_BOMB_KNOCKBACK_DAMAGE, SPELL_ARCANE_OVERLOAD_1 });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Creature* overload = GetHitCreature();
        if (!overload)
            return;

        overload->CastSpell(nullptr, SPELL_ARCANE_BOMB_KNOCKBACK_DAMAGE, true);
        overload->CastSpell(overload, SPELL_ARCANE_OVERLOAD_1, true);
        overload->DespawnOrUnsummon(60s);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_malygos_arcane_bomb::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 61210 - Align Disk Aggro
class spell_nexus_lord_align_disk_aggro : public SpellScript
{
    PrepareSpellScript(spell_nexus_lord_align_disk_aggro);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        if (caster && caster->GetReactState() == REACT_AGGRESSIVE)
            if (Vehicle* disk = caster->GetVehicle())
            {
                if (Unit* victim = caster->GetVictim())
                {
                    if (MovementGenerator const* base = disk->GetBase()->GetMotionMaster()->GetMovementGenerator([](MovementGenerator const* movegen) -> bool
                    {
                        return movegen->GetMovementGeneratorType() == CHASE_MOTION_TYPE;
                    }))
                    {
                        ChaseMovementGenerator const* chase = static_cast<ChaseMovementGenerator const*>(base);
                        if (chase->GetTarget() != victim)
                            disk->GetBase()->GetMotionMaster()->MoveChase(victim, 0.f, 0.f, false);
                    }
                    else
                        disk->GetBase()->GetMotionMaster()->MoveChase(victim, 0.f, 0.f, false);
                }
                else
                    disk->GetBase()->GetMotionMaster()->Clear(MOTION_PRIORITY_NORMAL);
            }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_nexus_lord_align_disk_aggro::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

class IsPlayerOnHoverDisk
{
    public:
        IsPlayerOnHoverDisk(bool isOnHoverDisk) : _isOnHoverDisk(isOnHoverDisk) { }

        bool operator()(WorldObject* obj)
        {
            if (Unit* passenger = obj->ToUnit())
                if (Unit* disk = passenger->GetVehicleBase())
                    if (disk->GetEntry() == NPC_HOVER_DISK_MELEE || disk->GetEntry() == NPC_HOVER_DISK_CASTER)
                        return _isOnHoverDisk;

            return !_isOnHoverDisk;
        }

    private:
        bool _isOnHoverDisk;
};

// 56397 - Arcane Barrage
class spell_scion_of_eternity_arcane_barrage : public SpellScript
{
    PrepareSpellScript(spell_scion_of_eternity_arcane_barrage);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT && GetCaster()->GetInstanceScript() != nullptr;
    }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ARCANE_BARRAGE_DAMAGE });
    }

    void FilterMeleeHoverDiskPassangers(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        std::list<WorldObject*> playersWithoutDisk;
        IsPlayerOnHoverDisk check(false);
        for (std::list<WorldObject*>::iterator itr = targets.begin(); itr != targets.end(); ++itr)
            if (check(*itr))
                playersWithoutDisk.push_back(*itr);

        if (!playersWithoutDisk.empty())
            targets = playersWithoutDisk;

        Creature* caster = GetCaster()->ToCreature();
        InstanceScript* instance = caster->GetInstanceScript();
        Creature* malygos = instance->GetCreature(DATA_MALYGOS);

        if (targets.size() > 1)
            if (malygos && !malygos->AI()->GetGUID(DATA_LAST_TARGET_BARRAGE_GUID).IsEmpty())
                targets.remove_if(Trinity::ObjectGUIDCheck(malygos->AI()->GetGUID(DATA_LAST_TARGET_BARRAGE_GUID)));

        if (!targets.empty())
            targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_ARCANE_BARRAGE_DAMAGE));

        if (!targets.empty())
        {
            if (targets.size() > 1)
                Trinity::Containers::RandomResize(targets, 1);

            if (WorldObject* filteredTarget = targets.front())
                if (malygos)
                    malygos->AI()->SetGUID(filteredTarget->GetGUID(), DATA_LAST_TARGET_BARRAGE_GUID);
        }
    }

    void TriggerDamageSpellFromPlayer()
    {
        if (Player* hitTarget = GetHitPlayer())
            hitTarget->CastSpell(hitTarget, SPELL_ARCANE_BARRAGE_DAMAGE, GetCaster()->GetGUID());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_scion_of_eternity_arcane_barrage::FilterMeleeHoverDiskPassangers, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_scion_of_eternity_arcane_barrage::TriggerDamageSpellFromPlayer);
    }
};

// 56505 - Surge of Power
class EG_spell_malygos_surge_of_power_p_two : public AuraScript
{
    PrepareAuraScript(EG_spell_malygos_surge_of_power_p_two);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SURGE_OF_POWER_P_II_DAMAGE });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), SPELL_SURGE_OF_POWER_P_II_DAMAGE, aurEff);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(EG_spell_malygos_surge_of_power_p_two::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 56548 - Surge of Power
class EG_spell_malygos_surge_of_power_p_two_damage : public SpellScript
{
    PrepareSpellScript(EG_spell_malygos_surge_of_power_p_two_damage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if(IsPlayerOnHoverDisk(true));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_malygos_surge_of_power_p_two_damage::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 59084 - Destroy Platform Boom Visual
class spell_alexstrasza_bunny_destroy_platform_boom_visual : public SpellScript
{
    PrepareSpellScript(spell_alexstrasza_bunny_destroy_platform_boom_visual);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_DESTROY_PLATFORM_EVENT });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Creature* target = GetHitCreature())
            target->CastSpell(target, SPELL_DESTROY_PLATFORM_EVENT);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alexstrasza_bunny_destroy_platform_boom_visual::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 59099 - Destroy Platform Event
class spell_alexstrasza_bunny_destroy_platform_event : public SpellScript
{
    PrepareSpellScript(spell_alexstrasza_bunny_destroy_platform_event);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_RED_DRAGON_BUDDY });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_MALYGOS_EVENT) != IN_PROGRESS)
            return;

        GetHitUnit()->CastSpell(GetHitUnit(), SPELL_SUMMON_RED_DRAGON_BUDDY, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alexstrasza_bunny_destroy_platform_event::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 56070 - Summon Red Dragon Buddy
class spell_wyrmrest_skytalon_summon_red_dragon_buddy : public SpellScript
{
    PrepareSpellScript(spell_wyrmrest_skytalon_summon_red_dragon_buddy);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_PLAYER;
    }

    void SetDest(SpellDestination& dest)
    {
        dest.Relocate(*GetCaster());
        dest.RelocateOffset({ 0.0f, 0.0f, -80.0f, 0.0f });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_wyrmrest_skytalon_summon_red_dragon_buddy::SetDest, EFFECT_0, TARGET_DEST_CASTER_RADIUS);
    }
};

// 56072 - Ride Red Dragon Buddy
class spell_wyrmrest_skytalon_ride_red_dragon_buddy_trigger : public SpellScript
{
    PrepareSpellScript(spell_wyrmrest_skytalon_ride_red_dragon_buddy_trigger);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_RIDE_RED_DRAGON_BUDDY });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->CastSpell(GetCaster(), GetEffectValue(), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_wyrmrest_skytalon_ride_red_dragon_buddy_trigger::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 64183 - Despawn Drakes
class EG_spell_malygos_despawn_drakes : public SpellScript
{
    PrepareSpellScript(EG_spell_malygos_despawn_drakes);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Creature* drake = GetHitCreature())
            drake->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_malygos_despawn_drakes::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 60939 - Surge of Power
class spell_malygos_surge_of_power_warning_selector_25 : public SpellScript
{
    PrepareSpellScript(spell_malygos_surge_of_power_warning_selector_25);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_SURGE_OF_POWER_PHASE_3_25 });
    }

    void SendThreeTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        targets.remove_if([](WorldObject const* target)
        {
            return target->GetTypeId() != TYPEID_PLAYER && target->GetEntry() != NPC_WYRMREST_SKYTALON;
        });
        if (targets.empty())
            return;

        std::list<WorldObject*> selectedTargets = targets;

        uint8 guidDataSlot = DATA_FIRST_SURGE_TARGET_GUID;
        Trinity::Containers::RandomResize(selectedTargets, 3);
        for (std::list<WorldObject*>::const_iterator itr = selectedTargets.begin(); itr != selectedTargets.end(); ++itr)
        {
            Unit* target = (*itr)->ToUnit();
            caster->AI()->SetGUID(target->GetGUID(), guidDataSlot++);

            Unit* warned = target->GetVehicleKit() ? target->GetVehicleKit()->GetPassenger(0) : target;
            if (warned && warned->GetTypeId() == TYPEID_PLAYER)
                caster->AI()->Talk(EMOTE_SURGE_OF_POWER_WARNING_P3, warned);
        }
    }

    void ExecuteMainSpell()
    {
        GetCaster()->ToCreature()->CastSpell(nullptr, SPELL_SURGE_OF_POWER_PHASE_3_25);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_malygos_surge_of_power_warning_selector_25::SendThreeTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        AfterCast += SpellCastFn(spell_malygos_surge_of_power_warning_selector_25::ExecuteMainSpell);
    }
};

// 60936 - Surge of Power
class spell_malygos_surge_of_power_25 : public SpellScript
{
    PrepareSpellScript(spell_malygos_surge_of_power_25);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();

        for (std::list<WorldObject*>::iterator itr = targets.begin(); itr != targets.end();)
        {
            bool found = false;
            WorldObject* target = *itr;

            for (uint32 guidSlot = DATA_FIRST_SURGE_TARGET_GUID; guidSlot < DATA_FIRST_SURGE_TARGET_GUID + NUM_MAX_SURGE_TARGETS; ++guidSlot)
            {
                if (target->GetGUID() == caster->AI()->GetGUID(guidSlot))
                {
                    found = true;
                    break;
                }
            }

            if (!found)
                targets.erase(itr++);
            else
                ++itr;
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_malygos_surge_of_power_25::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 61028 - Alexstrasza's Gift Beam
class spell_alexstrasza_gift_beam : public AuraScript
{
    PrepareAuraScript(spell_alexstrasza_gift_beam);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_ALEXSTRASZAS_GIFT_BEAM_VISUAL });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* target = GetTarget()->ToCreature())
            target->CastSpell(target, SPELL_ALEXSTRASZAS_GIFT_BEAM_VISUAL);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* target = GetTarget()->ToCreature())
            target->RemoveAura(SPELL_ALEXSTRASZAS_GIFT_BEAM_VISUAL);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_alexstrasza_gift_beam::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_alexstrasza_gift_beam::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 61023 - Alexstrasza's Gift Visual
class spell_alexstrasza_gift_beam_visual : public AuraScript
{
    PrepareAuraScript(spell_alexstrasza_gift_beam_visual);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (GameObject* gift = target->SummonGameObject(target->GetMap()->Is25ManRaid() ? GO_ALEXSTRASZA_S_GIFT_25 : GO_ALEXSTRASZA_S_GIFT_10, MalygosAlexstraszasGiftPosition, QuaternionData::fromEulerAnglesZYX(MalygosAlexstraszasGiftPosition.GetOrientation(), 0.0f, 0.0f), 0s))
            _alexstraszaGiftGUID = gift->GetGUID();

        target->SummonGameObject(GO_EXIT_PORTAL, MalygosExitPortalPostKillPosition, QuaternionData::fromEulerAnglesZYX(MalygosExitPortalPostKillPosition.GetOrientation(), 0.0f, 0.0f), 0s, GO_SUMMON_TIMED_DESPAWN);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GameObject* gift = GetTarget()->GetMap()->GetGameObject(_alexstraszaGiftGUID))
            gift->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_alexstrasza_gift_beam_visual::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_alexstrasza_gift_beam_visual::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    ObjectGuid _alexstraszaGiftGUID;
};

class achievement_denyin_the_scion : public AchievementCriteriaScript
{
    public:
        achievement_denyin_the_scion() : AchievementCriteriaScript("achievement_denyin_the_scion") { }

        bool OnCheck(Player* source, Unit* /*target*/) override
        {
            return IsPlayerOnHoverDisk(true)(source);
        }
};

void AddSC_boss_malygos()
{
    RegisterEyeOfEternityCreatureAI(boss_malygos);
    RegisterEyeOfEternityCreatureAI(npc_power_spark);
    RegisterEyeOfEternityCreatureAI(npc_melee_hover_disk);
    RegisterEyeOfEternityCreatureAI(npc_caster_hover_disk);
    RegisterEyeOfEternityCreatureAI(npc_nexus_lord);
    RegisterEyeOfEternityCreatureAI(npc_scion_of_eternity);
    RegisterEyeOfEternityCreatureAI(npc_wyrmrest_skytalon);
    RegisterEyeOfEternityCreatureAI(npc_static_field);

    RegisterSpellScript(spell_malygos_portal_beam);
    RegisterSpellScript(EG_spell_malygos_portal_opened_visual);
    RegisterSpellScript(EG_spell_malygos_power_spark_sacrifice);
    RegisterSpellScript(spell_malygos_random_portal);
    RegisterSpellScript(spell_malygos_arcane_storm);
    RegisterSpellScript(spell_malygos_vortex_dummy);
    RegisterSpellScript(EG_spell_malygos_vortex_seat);
    RegisterSpellScript(spell_arcane_overload);
    RegisterSpellScript(EG_spell_malygos_arcane_bomb);
    RegisterSpellScript(spell_nexus_lord_align_disk_aggro);
    RegisterSpellScript(spell_scion_of_eternity_arcane_barrage);
    RegisterSpellScript(EG_spell_malygos_surge_of_power_p_two);
    RegisterSpellScript(EG_spell_malygos_surge_of_power_p_two_damage);
    RegisterSpellScript(spell_alexstrasza_bunny_destroy_platform_boom_visual);
    RegisterSpellScript(spell_alexstrasza_bunny_destroy_platform_event);
    RegisterSpellScript(spell_wyrmrest_skytalon_summon_red_dragon_buddy);
    RegisterSpellScript(spell_wyrmrest_skytalon_ride_red_dragon_buddy_trigger);
    RegisterSpellScript(EG_spell_malygos_despawn_drakes);
    RegisterSpellScript(spell_malygos_surge_of_power_warning_selector_25);
    RegisterSpellScript(spell_malygos_surge_of_power_25);
    RegisterSpellScript(spell_alexstrasza_gift_beam);
    RegisterSpellScript(spell_alexstrasza_gift_beam_visual);

    new achievement_denyin_the_scion();
}
