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

#include "obsidian_sanctum.h"
#include "EnumFlag.h"
#include "G3DPosition.hpp"
#include "GameObject.h"
#include "GameObjectData.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include <array>

enum ObsidianSanctumCreaturesMisc
{
    SPELL_TWILIGHT_RESIDUE = 61885,
    SPELL_SHADOW_BREATH = 57570,
    SPELL_SHADOW_FISSURE = 57579,
    SPELL_POWER_OF_VESPERON = 61251,
    SPELL_POWER_OF_SHADRON = 58105,
    SPELL_POWER_OF_TENEBRON = 61248,
    SPELL_FULL_HEAL = 43978,
    SPELL_TWILIGHT_TORMENT_VESPERON = 57948,
    SPELL_TWILIGHT_TORMENT_SARTHARION = 58853,
    SPELL_TWILIGHT_TORMENT_DAMAGE = 57988,
    SPELL_GIFT_OF_TWILIGHT_SHADRON = 57835,
    SPELL_GIFT_OF_TWILIGHT_SARTHARION = 58766,
    SPELL_VOID_BLAST = 57581,
    SPELL_VOID_ZONE_PRE_VISUAL = 46265,
    SPELL_VOID_ZONE_VISUAL = 69422,
    SPELL_TWILIGHT_REVENGE = 60639,
    SPELL_HATCH_EGGS = 58542,
    SPELL_HATCH_EGGS_EFFECT = 58685,
    SPELL_HATCH_EGGS_SARTHARION = 58793,
    SPELL_SUMMON_TWILIGHT_WHELP = 58035,
    SPELL_SUMMON_SARTHARION_TWILIGHT_WHELP = 58826,
    SPELL_TWILIGHT_SHIFT_ENTER = 57620,
    SPELL_TWILIGHT_SHIFT = 57874,
    SPELL_FADE_ARMOR = 60708,
    SPELL_FLAME_TSUNAMI_DAMAGE_AURA = 57492,
    SPELL_SUPER_SHRINK = 37963,

    NPC_TWILIGHT_EGG = 30882,

    SUMMON_GROUP_REALM_CONTROLLER = 0,
    SUMMON_GROUP_ENCOUNTER_REALM_CONTROLLER = 1,
    SUMMON_GROUP_EGGS = 0,
    SUMMON_GROUP_DISCIPLE_OF_SHADRON = 1,
    SUMMON_GROUP_DISCIPLE_OF_VESPERON = 2,
    SUMMON_GROUP_ACOLYTE_OF_SHADRON = 3,
    SUMMON_GROUP_ACOLYTE_OF_VESPERON = 4,

    PHASEMASK_TWILIGHT_REALM = 16,

    SAY_AGGRO = 0,
    SAY_SLAY,
    SAY_DEATH,
    SAY_BREATH,
    SAY_RESPOND,
    SAY_SPECIAL,
    EMOTE_OPEN_PORTAL,
    EMOTE_REALM_ADDS,
    SAY_SPECIAL_SOLO,

    GROUP_ENCOUNTER_CHECK = 1,

    POINT_TAKEOFF = 1,
    POINT_CIRCUIT,
    POINT_LAND_APPROACH,
    POINT_LAND
};

enum ObsidianSanctumDrakeFlags : uint8
{
    DRAKE_FLAG_NONE = 0x00,
    DRAKE_FLAG_ENCOUNTER_ROLE = 0x01,
    DRAKE_FLAG_CALLED = 0x02,
    DRAKE_FLAG_REALM_OPENING_SCHEDULED = 0x04,
    DRAKE_FLAG_REALM_OVERDUE = 0x08
};

DEFINE_ENUM_FLAG(ObsidianSanctumDrakeFlags);

static Position const TenebronPortalPosition(3240.1614f, 684.15216f, 90.1206f, 0.76794386f);
static QuaternionData const TenebronPortalRotation(0.0f, 0.0f, 0.37460613f, 0.92718405f);
static Position const ShadronPortalPosition(3355.9114f, 515.2172f, 99.09382f, -0.76794386f);
static QuaternionData const ShadronPortalRotation(0.0f, 0.0f, -0.37460613f, 0.92718405f);
static Position const VesperonPortalPosition(3134.188f, 506.13245f, 88.48307f, 2.0769393f);
static QuaternionData const VesperonPortalRotation(0.0f, 0.0f, 0.86162853f, 0.5075394f);
static Position const SartharionPortalPosition(3240.123f, 520.5353f, 58.89487f, -1.2566359f);
static QuaternionData const SartharionPortalRotation(0.0f, 0.0f, -0.58778477f, 0.80901736f);

static Position const TenebronLandingPosition(3249.57f, 567.826f, 58.289764f);
static Position const ShadronLandingPosition(3229.69f, 533.195f, 58.595776f);
static Position const VesperonLandingPosition(3269.7075f, 532.8013f, 58.56343f);

static std::array<Position, 8> const TenebronCircuit =
{
    {
        { 3232.0261f, 569.16376f, 97.53158f },
        { 3203.6875f, 548.84595f, 98.50729f },
        { 3206.0713f, 513.54425f, 99.3684f },
        { 3234.5671f, 489.96832f, 99.47933f },
        { 3265.446f, 490.026f, 98.423836f },
        { 3287.5674f, 503.39835f, 97.645226f },
        { 3288.8157f, 549.16187f, 96.70078f },
        { 3264.5164f, 568.97516f, 95.97868f }
    }
};

static std::array<Position, 8> const ShadronCircuit =
{
    {
        { 3196.095f, 548.7049f, 115.83286f },
        { 3224.809f, 573.8922f, 116.08303f },
        { 3270.8267f, 572.1468f, 112.77744f },
        { 3295.5364f, 547.12506f, 109.66705f },
        { 3296.5833f, 503.22397f, 106.95133f },
        { 3254.0688f, 489.25906f, 108.92368f },
        { 3223.111f, 488.90338f, 110.53484f },
        { 3197.9263f, 511.4375f, 113.22937f }
    }
};

static std::array<Position, 8> const VesperonCircuit =
{
    {
        { 3296.785f, 555.0555f, 87.29027f },
        { 3266.8242f, 575.95245f, 89.76242f },
        { 3227.2224f, 577.1228f, 89.87349f },
        { 3197.2644f, 553.5248f, 88.651405f },
        { 3195.9875f, 507.7954f, 87.45695f },
        { 3224.5435f, 481.11807f, 84.70684f },
        { 3265.2356f, 481.7216f, 83.595764f },
        { 3299.8765f, 506.4301f, 83.87355f }
    }
};

struct ObsidianSanctumDrakeData
{
    uint32 DataId;
    uint32 PowerSpellId;
    Position const& PortalPosition;
    QuaternionData const& PortalRotation;
    std::array<Position, 8> const& Circuit;
    Position const& LandingPosition;
    Seconds FirstRealmOpening;
    Seconds RealmRepeatMin;
    Seconds RealmRepeatMax;
};

static ObsidianSanctumDrakeData const TenebronData = { DATA_TENEBRON, SPELL_POWER_OF_TENEBRON, TenebronPortalPosition, TenebronPortalRotation, TenebronCircuit, TenebronLandingPosition, 17s, 60s, 60s };
static ObsidianSanctumDrakeData const ShadronData = { DATA_SHADRON, SPELL_POWER_OF_SHADRON, ShadronPortalPosition, ShadronPortalRotation, ShadronCircuit, ShadronLandingPosition, 17s, 60s, 65s };
static ObsidianSanctumDrakeData const VesperonData = { DATA_VESPERON, SPELL_POWER_OF_VESPERON, VesperonPortalPosition, VesperonPortalRotation, VesperonCircuit, VesperonLandingPosition, 20s, 60s, 70s };

struct dummy_dragonAI : public ScriptedAI
{
    dummy_dragonAI(Creature* creature, ObsidianSanctumDrakeData const& data) : ScriptedAI(creature), Instance(creature->GetInstanceScript()), _drakeData(data), _flags(DRAKE_FLAG_NONE)
    {
        Scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE))
            Talk(SAY_AGGRO);
        DoZoneInCombat();

        Scheduler.Schedule(7s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                DoCast(target, SPELL_SHADOW_FISSURE);
            context.Repeat(5s, 9s);
        })
        .Schedule(12s, 14s, [this](TaskContext context)
        {
            if (DoCastVictim(SPELL_SHADOW_BREATH) == SPELL_CAST_OK)
                if (roll_chance_i(14))
                    Talk(SAY_BREATH);
            context.Repeat(11s, 21s);
        });

        if (_flags.HasFlag(DRAKE_FLAG_REALM_OPENING_SCHEDULED))
            return;

        _flags |= DRAKE_FLAG_REALM_OPENING_SCHEDULED;
        Scheduler.Schedule(_drakeData.FirstRealmOpening, [this](TaskContext context)
        {
            uint32 const openRealms = Instance->GetData(DATA_OPEN_REALMS);
            if (openRealms & (1 << _drakeData.DataId))
            {
                _flags |= DRAKE_FLAG_REALM_OVERDUE;
                context.Repeat(1s);
                return;
            }

            if (_flags.HasFlag(DRAKE_FLAG_REALM_OVERDUE))
            {
                _flags.RemoveFlag(DRAKE_FLAG_REALM_OVERDUE);
                context.Repeat(_drakeData.RealmRepeatMin, _drakeData.RealmRepeatMax);
                return;
            }

            if (_flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE) ? Instance->GetData(DATA_OPEN_SOLO_REALMS) : openRealms)
            {
                context.Repeat(10s);
                return;
            }

            Instance->SetData(_flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE) ? DATA_REALM_OPEN_ENCOUNTER : DATA_REALM_OPEN_SOLO, _drakeData.DataId);
            GameObject* portal = Instance->GetGameObject(DATA_TWILIGHT_PORTAL);
            if (!portal || !portal->isSpawned())
            {
                if (portal)
                    portal->DespawnOrUnsummon();
                me->SummonGameObject(GO_TWILIGHT_PORTAL, _flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE) ? SartharionPortalPosition : _drakeData.PortalPosition, _flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE) ? SartharionPortalRotation : _drakeData.PortalRotation, 1h, GO_SUMMON_TIMED_DESPAWN);
                Talk(EMOTE_OPEN_PORTAL);
            }
            OnTwilightRealm();
            context.Repeat(_drakeData.RealmRepeatMin, _drakeData.RealmRepeatMax);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE) && Instance->GetCreature(DATA_SARTHARION) && Instance->GetBossState(DATA_SARTHARION) == IN_PROGRESS)
        {
            if (!me->IsEngaged())
                return;

            me->AttackStop();
            DoZoneInCombat();
            return;
        }

        if (me->IsEngaged() && !(Instance->GetData(DATA_OPEN_REALMS) & ~(1 << _drakeData.DataId)))
            DoCastAOE(SPELL_TWILIGHT_SHIFT_REMOVAL_ALL, true);

        DespawnForRespawn();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_JOIN_ENCOUNTER:
                _flags |= DRAKE_FLAG_ENCOUNTER_ROLE;
                me->SetLootMode(0);
                me->SetReactState(REACT_PASSIVE);
                me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
                DoCastSelf(SPELL_FULL_HEAL, true);
                DoCastSelf(_drakeData.PowerSpellId, true);
                me->GetMotionMaster()->LaunchMoveSpline([this](Movement::MoveSplineInit& init)
                {
                    init.MoveTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 2.0f, false);
                    init.SetAnimation(AnimTier::Fly);
                    init.SetFly();
                }, POINT_TAKEOFF);
                Scheduler.Schedule(1s, GROUP_ENCOUNTER_CHECK, [this](TaskContext context)
                {
                    if (!Instance->GetCreature(DATA_SARTHARION) || Instance->GetBossState(DATA_SARTHARION) != IN_PROGRESS)
                    {
                        DespawnForRespawn();
                        return;
                    }

                    context.Repeat();
                });
                break;
            case ACTION_ENCOUNTER_RESET:
                DespawnForRespawn();
                break;
            case ACTION_CALL_DRAKE:
                if (_flags.HasFlag(DRAKE_FLAG_CALLED))
                    break;

                _flags |= DRAKE_FLAG_CALLED;
                me->StopMoving();
                Scheduler.Schedule(4s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_RESPOND);
                    me->GetMotionMaster()->MovePoint(POINT_LAND_APPROACH, { .Destination = { _drakeData.LandingPosition.GetPositionX(), _drakeData.LandingPosition.GetPositionY(), _drakeData.LandingPosition.GetPositionZ() + 1.0f }, .GeneratePath = false, .Velocity = 15.0f });
                });
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_ENCOUNTER_ROLE)
            return _flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE);
        return 0;
    }

    void DespawnForRespawn()
    {
        Scheduler.CancelAll();
        Instance->SetData(DATA_REALM_CLOSE_REQUEST, _drakeData.DataId);
        me->DespawnOrUnsummon(0s, 30s);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        switch (pointId)
        {
            case POINT_TAKEOFF:
                if (type != EFFECT_MOTION_TYPE)
                    break;

                me->SetDisableGravity(true);
                if (_flags.HasFlag(DRAKE_FLAG_CALLED))
                    break;

                me->GetMotionMaster()->LaunchMoveSpline([this](Movement::MoveSplineInit& init)
                {
                    Movement::PointsArray path;
                    path.push_back(PositionToVector3(me->GetPosition()));
                    for (Position const& point : _drakeData.Circuit)
                        path.push_back(PositionToVector3(point));
                    init.MovebyPath(path);
                    init.SetCyclic();
                    init.SetFly();
                    init.SetVelocity(11.0f);
                }, POINT_CIRCUIT, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
                break;
            case POINT_LAND_APPROACH:
                if (type == POINT_MOTION_TYPE)
                    me->GetMotionMaster()->MoveLand(POINT_LAND, _drakeData.LandingPosition);
                break;
            case POINT_LAND:
                if (type != EFFECT_MOTION_TYPE)
                    break;

                me->SetDisableGravity(false);
                me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
                Scheduler.CancelGroup(GROUP_ENCOUNTER_CHECK);
                Scheduler.Schedule(5s, 7s, [this](TaskContext /*context*/)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                });
                break;
            default:
                break;
        }
    }

    virtual void OnTwilightRealm() = 0;

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Scheduler.CancelAll();

        if (_flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE))
        {
            me->SetLootRecipient(nullptr);
            me->RemoveDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
        }
        else
            Instance->SetBossState(_drakeData.DataId, DONE);

        if (!(Instance->GetData(DATA_OPEN_REALMS) & ~(1 << _drakeData.DataId)))
            DoCastAOE(SPELL_TWILIGHT_SHIFT_REMOVAL_ALL, true);
        Instance->SetData(DATA_REALM_CLOSE_REQUEST, _drakeData.DataId);

        Talk(SAY_DEATH);

        if (!_flags.HasFlag(DRAKE_FLAG_ENCOUNTER_ROLE))
            return;

        Creature* sartharion = Instance->GetCreature(DATA_SARTHARION);
        if (!sartharion || !sartharion->IsAlive())
            return;

        DoCast(sartharion, SPELL_TWILIGHT_REVENGE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            Scheduler.Update(diff);
            return;
        }

        Scheduler.Update(diff, [this]
        {
            DoMeleeAttackIfReady();
        });
    }

protected:
    InstanceScript* Instance;
    TaskScheduler Scheduler;

private:
    ObsidianSanctumDrakeData const& _drakeData;
    EnumFlag<ObsidianSanctumDrakeFlags> _flags;
};

struct npc_tenebron : public dummy_dragonAI
{
    npc_tenebron(Creature* creature) : dummy_dragonAI(creature, TenebronData) { }

    void JustEngagedWith(Unit* who) override
    {
        dummy_dragonAI::JustEngagedWith(who);

        if (!GetData(DATA_ENCOUNTER_ROLE))
            return;

        Scheduler.Schedule(9s, 15s, [this](TaskContext /*context*/)
        {
            Talk(SAY_SPECIAL);
        });
    }

    void OnTwilightRealm() override
    {
        Talk(EMOTE_REALM_ADDS);

        if (GetData(DATA_ENCOUNTER_ROLE))
        {
            DoCastAOE(SPELL_HATCH_EGGS_SARTHARION);
            return;
        }

        Talk(SAY_SPECIAL_SOLO);
        DoCastAOE(SPELL_HATCH_EGGS);
    }
};

struct npc_shadron : public dummy_dragonAI
{
    npc_shadron(Creature* creature) : dummy_dragonAI(creature, ShadronData) { }

    void OnTwilightRealm() override
    {
        std::list<TempSummon*> controllers;
        me->SummonCreatureGroup(GetData(DATA_ENCOUNTER_ROLE) ? SUMMON_GROUP_ENCOUNTER_REALM_CONTROLLER : SUMMON_GROUP_REALM_CONTROLLER, &controllers);
        for (TempSummon* controller : controllers)
            controller->AI()->SetData(GetData(DATA_ENCOUNTER_ROLE) ? DATA_REALM_OPEN_ENCOUNTER : DATA_REALM_OPEN_SOLO, DATA_SHADRON);

        Scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            Talk(EMOTE_REALM_ADDS);
        });
    }
};

struct npc_vesperon : public dummy_dragonAI
{
    npc_vesperon(Creature* creature) : dummy_dragonAI(creature, VesperonData) { }

    void OnTwilightRealm() override
    {
        std::list<TempSummon*> controllers;
        me->SummonCreatureGroup(GetData(DATA_ENCOUNTER_ROLE) ? SUMMON_GROUP_ENCOUNTER_REALM_CONTROLLER : SUMMON_GROUP_REALM_CONTROLLER, &controllers);
        for (TempSummon* controller : controllers)
            controller->AI()->SetData(GetData(DATA_ENCOUNTER_ROLE) ? DATA_REALM_OPEN_ENCOUNTER : DATA_REALM_OPEN_SOLO, DATA_VESPERON);

        Scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            Talk(EMOTE_REALM_ADDS);
        });
    }
};

struct EG_npc_twilight_realm_controller : public ScriptedAI
{
    EG_npc_twilight_realm_controller(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _summons(creature), _realm(0), _encounter(false)
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _summonerGUID = summoner->GetGUID();
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            Creature* drake = ObjectAccessor::GetCreature(*me, _summonerGUID);
            if (!drake || !drake->IsAlive() || !(_instance->GetData(DATA_OPEN_REALMS) & (1 << _realm)))
            {
                CloseRealm();
                return;
            }

            context.Repeat();
        });
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type != DATA_REALM_OPEN_SOLO && type != DATA_REALM_OPEN_ENCOUNTER)
            return;

        _realm = data;
        _encounter = type == DATA_REALM_OPEN_ENCOUNTER;
        switch (_realm)
        {
            case DATA_TENEBRON:
                me->SummonCreatureGroup(SUMMON_GROUP_EGGS);
                _scheduler.Schedule(_encounter ? 18500ms : 24500ms, [this](TaskContext /*context*/)
                {
                    for (ObjectGuid const& guid : _liveEggGUIDs)
                        if (Creature* egg = ObjectAccessor::GetCreature(*me, guid))
                            egg->AI()->DoAction(ACTION_HATCH_EGG);
                })
                .Schedule(_encounter ? 19800ms : 24600ms, [this](TaskContext /*context*/)
                {
                    CloseRealm();
                });
                break;
            case DATA_SHADRON:
                me->SummonCreatureGroup(_encounter ? SUMMON_GROUP_ACOLYTE_OF_SHADRON : SUMMON_GROUP_DISCIPLE_OF_SHADRON);
                _scheduler.Schedule(1s, [this](TaskContext /*context*/)
                {
                    DoCastAOE(_encounter ? SPELL_GIFT_OF_TWILIGHT_SARTHARION : SPELL_GIFT_OF_TWILIGHT_SHADRON);
                });
                break;
            case DATA_VESPERON:
                me->SummonCreatureGroup(_encounter ? SUMMON_GROUP_ACOLYTE_OF_VESPERON : SUMMON_GROUP_DISCIPLE_OF_VESPERON);
                _scheduler.Schedule(2s, [this](TaskContext context)
                {
                    me->InterruptNonMeleeSpells(false);
                    DoCastAOE(_encounter ? SPELL_TWILIGHT_TORMENT_SARTHARION : SPELL_TWILIGHT_TORMENT_VESPERON);
                    context.Repeat(3500ms, 4s);
                });
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CLOSE_REALM)
            CloseRealm();
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        if (_realm == DATA_TENEBRON)
            _liveEggGUIDs.insert(summon->GetGUID());
        else
            summon->AI()->SetData(DATA_REALM_OWNER, _realm);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (_realm != DATA_TENEBRON)
        {
            _scheduler.Schedule(2s, [this](TaskContext /*context*/)
            {
                CloseRealm();
            });
            return;
        }

        _liveEggGUIDs.erase(summon->GetGUID());
        if (_liveEggGUIDs.empty())
            CloseRealm();
    }

    void CloseRealm()
    {
        _scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        _instance->SetData(DATA_REALM_CLOSED, _realm);
        if (!_instance->GetData(DATA_OPEN_REALMS))
            DoCastAOE(SPELL_TWILIGHT_SHIFT_REMOVAL_ALL, true);
        _summons.DespawnAll();
        _liveEggGUIDs.clear();
        _realm = 0;

        if (!me->GetSpawnId())
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    InstanceScript* _instance;
    TaskScheduler _scheduler;
    SummonList _summons;
    GuidUnorderedSet _liveEggGUIDs;
    ObjectGuid _summonerGUID;
    uint32 _realm;
    bool _encounter;
};

struct EG_npc_twilight_disciple : public ScriptedAI
{
    EG_npc_twilight_disciple(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _realm(0)
    {
        me->SetPhaseMask(PHASEMASK_TWILIGHT_REALM, false);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_REALM_OWNER)
            _realm = data;
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (!(_instance->GetData(DATA_OPEN_REALMS) & ~(1 << _realm)))
            DoCastAOE(SPELL_TWILIGHT_SHIFT_REMOVAL_ALL, true);
    }

private:
    InstanceScript* _instance;
    uint32 _realm;
};

struct npc_twilight_eggs : public ScriptedAI
{
    npc_twilight_eggs(Creature* creature) : ScriptedAI(creature), _armed(false)
    {
        me->SetPhaseMask(PHASEMASK_TWILIGHT_REALM, false);
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_HATCH_EGGS_EFFECT || spellInfo->Id == SPELL_HATCH_EGGS_SARTHARION)
            _armed = true;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_HATCH_EGG || !_armed)
            return;

        DoCastSelf(me->GetEntry() == NPC_TWILIGHT_EGG ? SPELL_SUMMON_TWILIGHT_WHELP : SPELL_SUMMON_SARTHARION_TWILIGHT_WHELP, true);
        me->DespawnOrUnsummon();
    }

    void JustSummoned(Creature* summon) override
    {
        summon->SetPhaseMask(PHASEMASK_NORMAL, true);
        DoZoneInCombat(summon);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _armed;
};

struct npc_flame_tsunami : public ScriptedAI
{
    npc_flame_tsunami(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);

        _scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_FLAME_TSUNAMI_DAMAGE_AURA, true);
            me->GetMotionMaster()->MovePoint(0, 6497.0f - me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), false);
        })
        .Schedule(11s, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_FLAME_TSUNAMI_DAMAGE_AURA);
            DoCastSelf(SPELL_SUPER_SHRINK, true);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

struct npc_twilight_fissure : public ScriptedAI
{
    npc_twilight_fissure(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_VOID_ZONE_PRE_VISUAL, true);
        DoCastSelf(SPELL_VOID_ZONE_VISUAL, true);
        _scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            DoCastAOE(SPELL_VOID_BLAST);
            me->RemoveAllAuras();
            me->KillSelf();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

struct npc_twilight_whelp : public ScriptedAI
{
    npc_twilight_whelp(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        ScriptedAI::JustAppeared();
        me->SetDisableGravity(true, false);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
        me->RemoveAllAuras();
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(6s, 10s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_FADE_ARMOR);
            context.Repeat(5s, 10s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff, [this]
        {
            DoMeleeAttackIfReady();
        });
    }

private:
    TaskScheduler _scheduler;
};

// 61190 - Twilight Shift
class EG_spell_obsidian_sanctum_twilight_shift_removal : public AuraScript
{
    PrepareAuraScript(EG_spell_obsidian_sanctum_twilight_shift_removal);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TWILIGHT_SHIFT_ENTER, SPELL_TWILIGHT_SHIFT, SPELL_TWILIGHT_RESIDUE });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (!target->HasAura(SPELL_TWILIGHT_SHIFT_ENTER))
            return;

        target->RemoveAurasDueToSpell(SPELL_TWILIGHT_SHIFT_ENTER);
        target->CastSpell(target, SPELL_TWILIGHT_RESIDUE, true);
        target->RemoveAurasDueToSpell(SPELL_TWILIGHT_SHIFT);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(EG_spell_obsidian_sanctum_twilight_shift_removal::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 58542 - Hatch Eggs
class EG_spell_obsidian_sanctum_hatch_eggs : public SpellScript
{
    PrepareSpellScript(EG_spell_obsidian_sanctum_hatch_eggs);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HATCH_EGGS_EFFECT });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->CastSpell(nullptr, SPELL_HATCH_EGGS_EFFECT, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_obsidian_sanctum_hatch_eggs::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 57948 - Twilight Torment
// 58853 - Twilight Torment
class EG_spell_obsidian_sanctum_twilight_torment : public AuraScript
{
    PrepareAuraScript(EG_spell_obsidian_sanctum_twilight_torment);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ spellInfo->GetEffect(EFFECT_1).TriggerSpell });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(GetSpellInfo()->GetEffect(EFFECT_1).TriggerSpell, GetCasterGUID());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_obsidian_sanctum_twilight_torment::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 57935 - Twilight Torment
// 58835 - Twilight Torment
class EG_spell_obsidian_sanctum_twilight_torment_proc : public AuraScript
{
    PrepareAuraScript(EG_spell_obsidian_sanctum_twilight_torment_proc);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TWILIGHT_TORMENT_DAMAGE });
    }

    bool CheckProc(ProcEventInfo& /*eventInfo*/)
    {
        return !GetTarget()->GetSpellHistory()->HasCooldown(SPELL_TWILIGHT_TORMENT_DAMAGE);
    }

    void HandleAfterProc(ProcEventInfo& /*eventInfo*/)
    {
        GetTarget()->GetSpellHistory()->AddCooldown(SPELL_TWILIGHT_TORMENT_DAMAGE, 0, sSpellMgr->GetSpellProcEntry(GetId())->Cooldown);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(EG_spell_obsidian_sanctum_twilight_torment_proc::CheckProc);
        AfterProc += AuraProcFn(EG_spell_obsidian_sanctum_twilight_torment_proc::HandleAfterProc);
    }
};

class achievement_twilight_assist : public AchievementCriteriaScript
{
    public:
        achievement_twilight_assist() : AchievementCriteriaScript("achievement_twilight_assist") { }

        bool OnCheck(Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_TWILIGHT_ACHIEVEMENTS) >= 1;
        }
};

class achievement_twilight_duo : public AchievementCriteriaScript
{
    public:
        achievement_twilight_duo() : AchievementCriteriaScript("achievement_twilight_duo") { }

        bool OnCheck(Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_TWILIGHT_ACHIEVEMENTS) >= 2;
        }
};

class achievement_twilight_zone : public AchievementCriteriaScript
{
    public:
        achievement_twilight_zone() : AchievementCriteriaScript("achievement_twilight_zone") { }

        bool OnCheck(Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_TWILIGHT_ACHIEVEMENTS) == 3;
        }
};

void AddSC_obsidian_sanctum()
{
    RegisterObsidianSanctumCreatureAI(npc_vesperon);
    RegisterObsidianSanctumCreatureAI(npc_shadron);
    RegisterObsidianSanctumCreatureAI(npc_tenebron);
    RegisterObsidianSanctumCreatureAI(EG_npc_twilight_realm_controller);
    RegisterObsidianSanctumCreatureAI(EG_npc_twilight_disciple);
    RegisterObsidianSanctumCreatureAI(npc_twilight_eggs);
    RegisterObsidianSanctumCreatureAI(npc_flame_tsunami);
    RegisterObsidianSanctumCreatureAI(npc_twilight_fissure);
    RegisterObsidianSanctumCreatureAI(npc_twilight_whelp);
    RegisterSpellScript(EG_spell_obsidian_sanctum_twilight_shift_removal);
    RegisterSpellScript(EG_spell_obsidian_sanctum_hatch_eggs);
    RegisterSpellScript(EG_spell_obsidian_sanctum_twilight_torment);
    RegisterSpellScript(EG_spell_obsidian_sanctum_twilight_torment_proc);
    new achievement_twilight_assist();
    new achievement_twilight_duo();
    new achievement_twilight_zone();
}
