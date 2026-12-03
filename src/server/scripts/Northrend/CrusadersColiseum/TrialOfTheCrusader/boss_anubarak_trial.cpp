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
#include "Creature.h"
#include "GridNotifiers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include <algorithm>

enum AnubarakMisc
{
    SAY_INTRO = 0,
    SAY_AGGRO,
    SAY_SUBMERGE,
    EMOTE_BURROW,
    EMOTE_EMERGE,
    SAY_LEECHING_SWARM,
    EMOTE_LEECHING_SWARM,
    SAY_KILL_PLAYER,
    SAY_DEATH,

    EMOTE_SPIKE = 0,

    SPELL_SUBMERGE = 65981,
    SPELL_EMERGE = 65982,
    SPELL_CLEAR_ALL_DEBUFFS = 34098,
    SPELL_FREEZING_SLASH = 66012,
    SPELL_PENETRATING_COLD = 66013,
    SPELL_SUMMON_BURROWER = 66332,
    SPELL_SUMMON_SCARAB = 66339,
    SPELL_SHADOW_STRIKE_TRIGGER = 66379,
    SPELL_PURSUING_SPIKES = 66169,
    SPELL_PURSUING_SPIKES_TELEPORT = 66170,
    SPELL_LEECHING_SWARM = 66118,
    SPELL_LEECHING_SWARM_HEAL = 66125,
    SPELL_LEECHING_SWARM_DAMAGE = 66240,
    SPELL_RESET_CLEANUP = 66508,
    SPELL_BERSERK = 26662,

    SPELL_NERUBIAN_BURROW = 66324,

    SPELL_FROST_SPHERE = 67539,
    SPELL_PERMAFROST_PERIODIC = 65882,
    SPELL_PERMAFROST = 66193,
    SPELL_PERMAFROST_MODEL = 66185,

    SPELL_SPIKE_TRAIL = 65921,
    SPELL_SPIKE_SPEED_1 = 65920,
    SPELL_SPIKE_SPEED_2 = 65922,
    SPELL_SPIKE_SPEED_3 = 65923,
    SPELL_SPIKE_FAIL = 66181,
    SPELL_SPIKE_TARGETING = 67470,
    SPELL_PURSUED_BY_ANUBARAK = 67574,

    SPELL_SPIDER_FRENZY = 66128,
    SPELL_RECENTLY_AWAKENED = 66311,
    SPELL_EXPOSE_WEAKNESS = 67720,
    SPELL_BURROWER_SUBMERGE = 67322,
    SPELL_SUBMERGE_BURROWER = 68394,
    SPELL_PERSISTENT_DIRT = 68048,
    SPELL_FULL_HEAL = 43978,

    SPELL_SWARM_SCARAB = 65774,
    SPELL_RANDOM_AGGRO = 68678,
    SPELL_DETERMINATION = 66092,

    SPELL_SKITTERING_SCARAB_SUBMERGE = 66845,

    NPC_FROST_SPHERE = 34606,
    NPC_PURSUING_SPIKE = 34660,
    NPC_NERUBIAN_BURROW = 34862,
    NPC_SKITTERING_SCARAB = 35763,

    MODEL_FROST_SPHERE = 25144,
    MODEL_PURSUING_SPIKE = 17612,

    SUMMON_GROUP_BURROWS = 1,
    SUMMON_GROUP_FROST_SPHERES = 2,
    SUMMON_GROUP_SKITTERING_SCARABS = 3,

    ACTION_SPIKE_FAILED = 100,
    ACTION_SPIKE_STOP,

    DATA_SPIKE_TARGET = 1,

    GROUP_GROUND = 1,
    GROUP_BURROWERS,
    GROUP_SUBMERGE
};

struct boss_anubarak_trial : public BossAI
{
    boss_anubarak_trial(Creature* creature) : BossAI(creature, DATA_ANUBARAK) { }

    void Reset() override { }

    void JustAppeared() override
    {
        if (instance->GetBossState(DATA_ANUBARAK) == FAIL || instance->GetData(DATA_ANUBARAK_INTRO))
        {
            me->SetReactState(REACT_AGGRESSIVE);
            return;
        }

        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        DoCastSelf(SPELL_SUBMERGE, true);
        me->SummonCreatureGroup(SUMMON_GROUP_SKITTERING_SCARABS);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_ANUBARAK_INTRO)
            return;

        me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
        me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        DoCastSelf(SPELL_EMERGE, true);
        Talk(SAY_INTRO, ObjectAccessor::GetPlayer(*me, guid));
        DoAddEvent(6500ms, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            return true;
        }));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_NERUBIAN_BURROW)
            summon->CastSpell(summon, SPELL_NERUBIAN_BURROW, true);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_FROST_SPHERE || IsHeroic() || !me->IsAlive())
            return;

        if (_freeSpherePosition)
            me->SummonCreature(NPC_FROST_SPHERE, *_freeSpherePosition);
        _freeSpherePosition = summon->GetHomePosition();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        DoCastSelf(SPELL_DAZE_IMMUNITY, true);
        _freeSpherePosition.reset();
        me->SummonCreatureGroup(SUMMON_GROUP_BURROWS);
        me->SummonCreatureGroup(SUMMON_GROUP_FROST_SPHERES);
    }

    void ScheduleTasks() override
    {
        ScheduleGroundPhase(25s, 29s, 20s, 30s, 10s, 80s);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            summons.DespawnEntry(NPC_SKITTERING_SCARAB);
        })
        .Schedule(10min, [this](TaskContext /*context*/)
        {
            scheduler.CancelGroup(GROUP_SUBMERGE);
            DoCastSelf(SPELL_BERSERK, true);
        });
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_SUBMERGE || !IsEngaged())
            return;

        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        scheduler.Schedule(400ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_CLEAR_ALL_DEBUFFS, true);
            DoCastSelf(SPELL_PURSUING_SPIKES, true);
            DoCastSelf(SPELL_SUMMON_SCARAB, true);
        })
        .Schedule(60600ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_PURSUING_SPIKES_TELEPORT, true);
            summons.DoAction(ACTION_SPIKE_STOP, EntryCheckPredicate(NPC_PURSUING_SPIKE));
            context.Schedule(1200ms, [this](TaskContext /*context*/)
            {
                me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
                DoCastSelf(SPELL_EMERGE, true);
                Talk(EMOTE_EMERGE);
                ScheduleGroundPhase(5s, 18s, 6s, 13s, 5s, 76s);
            })
            .Schedule(2400ms, [this](TaskContext /*context*/)
            {
                me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
            })
            .Schedule(4800ms, [this](TaskContext /*context*/)
            {
                me->SetReactState(REACT_AGGRESSIVE);
            });
        });
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_SUBMERGE && IsEngaged())
            ScheduleSubmerge(1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        DoCastSelf(SPELL_DAZE_IMMUNITY_CANCEL, true);
        DoCastSelf(SPELL_RESET_CLEANUP, true);
        summons.DespawnAll();
        _DespawnAtEvade();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ANUBARAK_DESPAWN)
            return;

        summons.DespawnAll();
        me->DespawnOrUnsummon();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL_PLAYER);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        DoCastSelf(SPELL_DAZE_IMMUNITY_CANCEL, true);
        DoCastSelf(SPELL_RESET_CLEANUP, true);
        _JustDied();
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

private:
    void ScheduleGroundPhase(Seconds slashMin, Seconds slashMax, Seconds coldMin, Seconds coldMax, Seconds burrowers, Seconds submerge)
    {
        scheduler.Schedule(slashMin, slashMax, GROUP_GROUND, [this](TaskContext context)
        {
            if (DoCastVictim(SPELL_FREEZING_SLASH) == SPELL_CAST_OK)
                context.Repeat(20s, 27s);
            else
                context.Repeat(1s);
        })
        .Schedule(coldMin, coldMax, GROUP_GROUND, [this](TaskContext context)
        {
            CastSpellExtraArgs args;
            args.AddSpellMod(SPELLVALUE_MAX_TARGETS, Is25ManRaid() ? 5 : 2);
            if (DoCastSelf(SPELL_PENETRATING_COLD, args) == SPELL_CAST_OK)
                context.Repeat(18s, 27s);
            else
                context.Repeat(1s);
        })
        .Schedule(burrowers, GROUP_BURROWERS, [this](TaskContext context)
        {
            CastSpellExtraArgs args;
            args.AddSpellMod(SPELLVALUE_MAX_TARGETS, RAID_MODE(1, 2, 2, 4));
            DoCastSelf(SPELL_SUMMON_BURROWER, args);
            context.Repeat(45s);
        })
        .Schedule(1s, GROUP_GROUND, [this](TaskContext context)
        {
            if (!HealthBelowPct(30))
            {
                context.Repeat(1s);
                return;
            }

            scheduler.CancelGroup(GROUP_SUBMERGE);
            if (!IsHeroic())
                scheduler.CancelGroup(GROUP_BURROWERS);
            Talk(SAY_LEECHING_SWARM);
            context.Schedule(1200ms, [this](TaskContext leechingContext)
            {
                if (DoCastSelf(SPELL_LEECHING_SWARM) == SPELL_CAST_OK)
                    Talk(EMOTE_LEECHING_SWARM);
                else
                    leechingContext.Repeat(500ms);
            });
        });
        ScheduleSubmerge(submerge);

        if (IsHeroic())
        {
            scheduler.Schedule(30s, GROUP_GROUND, [this](TaskContext context)
            {
                DoCastSelf(SPELL_SHADOW_STRIKE_TRIGGER);
                context.Repeat(30s);
            });
        }
    }

    void ScheduleSubmerge(Seconds delay)
    {
        scheduler.Schedule(delay, GROUP_SUBMERGE, [this](TaskContext context)
        {
            if (DoCastSelf(SPELL_SUBMERGE) != SPELL_CAST_OK)
            {
                context.Repeat(1s);
                return;
            }

            scheduler.CancelGroup(GROUP_GROUND);
            scheduler.CancelGroup(GROUP_BURROWERS);
            me->SetReactState(REACT_PASSIVE);
            Talk(SAY_SUBMERGE);
            Talk(EMOTE_BURROW);
            scheduler.Schedule(4s, [this](TaskContext /*context*/)
            {
                if (me->HasAura(SPELL_SUBMERGE))
                    return;

                scheduler.CancelGroup(GROUP_SUBMERGE);
                ScheduleSubmerge(1s);
            });
        });
    }

    Optional<Position> _freeSpherePosition;
};

struct npc_swarm_scarab : public ScriptedAI
{
    npc_swarm_scarab(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void JustAppeared() override
    {
        Creature* anubarak = _instance->GetCreature(DATA_ANUBARAK);
        if (!anubarak || _instance->GetBossState(DATA_ANUBARAK) != IN_PROGRESS)
        {
            me->DespawnOrUnsummon();
            return;
        }

        anubarak->AI()->JustSummoned(me);
        me->SetCorpseDelay(3, true);
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_SWARM_SCARAB, true);
        SetAggressiveStateAfter(2s, me, true, anubarak);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoZoneInCombat();
        DoCastSelf(SPELL_RANDOM_AGGRO, true);
        if (roll_chance_i(25))
        {
            _scheduler.Schedule(3s, 42s, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_DETERMINATION);
            });
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_TRAITOR_KING, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    TaskScheduler _scheduler;
};

struct npc_nerubian_burrower : public ScriptedAI
{
    npc_nerubian_burrower(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    void JustAppeared() override
    {
        Creature* anubarak = _instance->GetCreature(DATA_ANUBARAK);
        if (!anubarak || _instance->GetBossState(DATA_ANUBARAK) != IN_PROGRESS)
        {
            me->DespawnOrUnsummon();
            return;
        }

        anubarak->AI()->JustSummoned(me);
        me->SetCorpseDelay(5, true);
        DoCastSelf(SPELL_SPIDER_FRENZY, true);
        DoCastSelf(SPELL_RECENTLY_AWAKENED, true);
        DoCastSelf(SPELL_EMERGE, true);
        DoCastSelf(SPELL_EXPOSE_WEAKNESS, true);
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        ScheduleSubmerge();
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_SUBMERGE_BURROWER)
            return;

        _scheduler.CancelAll();
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        _scheduler.Schedule(31s, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_SUBMERGE_BURROWER);
            me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
            DoCastSelf(SPELL_EMERGE, true);
            DoCastSelf(SPELL_SPIDER_FRENZY, true);
            ScheduleSubmerge();
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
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
    void ScheduleSubmerge()
    {
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (HealthBelowPct(75) && DoCastSelf(SPELL_BURROWER_SUBMERGE) == SPELL_CAST_OK)
                context.Repeat(15s);
            else
                context.Repeat(1s);
        });
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
};

struct npc_frost_sphere : public ScriptedAI
{
    npc_frost_sphere(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->SetCorpseDelay(900, true);
        me->SetDisplayId(MODEL_FROST_SPHERE);
        DoCastSelf(SPELL_FROST_SPHERE, true);
        me->GetMotionMaster()->MoveRandom(30.0f);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        DoAddEvent(Milliseconds(me->movespline->Finalized() ? 100 : me->movespline->Duration() + 100), new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            DoCastSelf(SPELL_PERMAFROST_PERIODIC, true);
            DoCastSelf(SPELL_PERMAFROST, true);
            DoCastSelf(SPELL_PERMAFROST_MODEL, true);
            return true;
        }));
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

static bool CanBePursued(Unit const* target)
{
    return target->IsAlive() && !target->IsImmunedToDamage(SPELL_SCHOOL_MASK_ALL) && !target->HasAuraType(SPELL_AURA_FEIGN_DEATH) && !target->HasStealthAura() && !target->HasInvisibilityAura();
}

struct npc_anubarak_spike : public ScriptedAI
{
    npc_anubarak_spike(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisplayId(MODEL_PURSUING_SPIKE);
        _scheduler.Schedule(1200ms, 1600ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_SPIKE_TRAIL, true);
            StartPursuit();
        });
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_SPIKE_TARGET)
            return;

        _targetGUID = guid;
        if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
            me->GetMotionMaster()->MoveChase(target, 0.0f, false);

        _scheduler.Schedule(1200ms, [this, guid](TaskContext /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || guid != _targetGUID)
                return;

            DoCast(target, SPELL_PURSUED_BY_ANUBARAK, true);
            Talk(EMOTE_SPIKE, target);
        });
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SPIKE_FAILED:
                StopPursuit();
                _scheduler.Schedule(3700ms, 4400ms, [this](TaskContext /*context*/)
                {
                    StartPursuit();
                });
                break;
            case ACTION_SPIKE_STOP:
                StopPursuit();
                me->RemoveAurasDueToSpell(SPELL_SPIKE_TRAIL);
                me->DespawnOrUnsummon(4s);
                break;
            default:
                break;
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void StartPursuit()
    {
        DoCastSelf(SPELL_SPIKE_SPEED_1, true);
        DoCastSelf(SPELL_SPIKE_TARGETING, true);
        _scheduler.Schedule(500ms, [this](TaskContext context)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, _targetGUID);
            if (!target || !CanBePursued(target))
            {
                if (target)
                    target->RemoveAurasDueToSpell(SPELL_PURSUED_BY_ANUBARAK, me->GetGUID());
                _targetGUID.Clear();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                DoCastSelf(SPELL_SPIKE_TARGETING, true);
            }
            context.Repeat();
        });
    }

    void StopPursuit()
    {
        _scheduler.CancelAll();
        _targetGUID.Clear();
        me->RemoveAurasDueToSpell(SPELL_SPIKE_SPEED_1);
        me->RemoveAurasDueToSpell(SPELL_SPIKE_SPEED_2);
        me->RemoveAurasDueToSpell(SPELL_SPIKE_SPEED_3);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
    }

    TaskScheduler _scheduler;
    ObjectGuid _targetGUID;
};

struct EG_npc_skittering_scarab : public ScriptedAI
{
    EG_npc_skittering_scarab(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_SWARM_SCARAB, true);
        me->GetMotionMaster()->MoveRandom(20.0f);
        _scheduler.Schedule(2s, 31s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_SKITTERING_SCARAB_SUBMERGE);
            context.Schedule(6s, 20s, [this](TaskContext /*context*/)
            {
                me->RemoveAurasDueToSpell(SPELL_SKITTERING_SCARAB_SUBMERGE);
                DoCastSelf(SPELL_EMERGE, true);
            })
            .Repeat(22s, 51s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsAlive())
            _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 65872 - Permafrost
class EG_spell_anubarak_permafrost_periodic : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_permafrost_periodic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SPIKE_SPEED_1, SPELL_SPIKE_SPEED_2, SPELL_SPIKE_SPEED_3, SPELL_SPIKE_FAIL });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* spike = GetHitUnit();
        if (spike->HasAura(SPELL_SPIKE_SPEED_1) || spike->HasAura(SPELL_SPIKE_SPEED_2) || spike->HasAura(SPELL_SPIKE_SPEED_3))
            spike->CastSpell(spike, SPELL_SPIKE_FAIL, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_anubarak_permafrost_periodic::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 66181 - Pursuing Spikes
class EG_spell_anubarak_pursuing_spikes_fail : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_pursuing_spikes_fail);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if(Trinity::UnitAuraCheck(false, SPELL_PERMAFROST_PERIODIC));
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Creature* sphere = GetHitCreature())
            sphere->DespawnOrUnsummon(1500ms);
    }

    void HandleAfterCast()
    {
        GetCaster()->GetAI()->DoAction(ACTION_SPIKE_FAILED);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_anubarak_pursuing_spikes_fail::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_anubarak_pursuing_spikes_fail::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        AfterCast += SpellCastFn(EG_spell_anubarak_pursuing_spikes_fail::HandleAfterCast);
    }
};

// 67470 - Pursuing Spikes
class EG_spell_anubarak_pursuing_spikes_targeting : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_pursuing_spikes_targeting);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || !CanBePursued(unit);
        });
        Trinity::Containers::RandomResize(targets, 1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->GetAI()->SetGUID(GetHitUnit()->GetGUID(), DATA_SPIKE_TARGET);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_anubarak_pursuing_spikes_targeting::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_anubarak_pursuing_spikes_targeting::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 65920 - Pursuing Spikes
// 65922 - Pursuing Spikes
class EG_spell_anubarak_pursuing_spikes_speed : public AuraScript
{
    PrepareAuraScript(EG_spell_anubarak_pursuing_spikes_speed);

public:
    EG_spell_anubarak_pursuing_spikes_speed(uint32 nextSpell) : AuraScript(), _nextSpell(nextSpell) { }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ _nextSpell });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), _nextSpell, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_anubarak_pursuing_spikes_speed::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }

    uint32 _nextSpell;
};

// 66339 - Summon Scarab
class EG_spell_anubarak_summon_scarab : public AuraScript
{
    PrepareAuraScript(EG_spell_anubarak_summon_scarab);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (!roll_chance_i(25))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(EG_spell_anubarak_summon_scarab::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 68678 - Random Aggro
class EG_spell_anubarak_random_aggro : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_random_aggro);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Trinity::Containers::RandomResize(targets, 1);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->GetThreatManager().AddThreat(GetHitUnit(), 1000000.0f, nullptr, true, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_anubarak_random_aggro::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_anubarak_random_aggro::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 67322 - Submerge
class EG_spell_anubarak_burrower_submerge : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_burrower_submerge);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PERMAFROST, SPELL_SUBMERGE_BURROWER, SPELL_PERSISTENT_DIRT, SPELL_FULL_HEAL, SPELL_SPIDER_FRENZY });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (caster->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PERMAFROST, caster)))
            return;

        caster->CastSpell(caster, SPELL_SUBMERGE_BURROWER, true);
        caster->CastSpell(caster, SPELL_PERSISTENT_DIRT, true);
        caster->CastSpell(caster, SPELL_FULL_HEAL, true);
        caster->RemoveAurasDueToSpell(SPELL_SPIDER_FRENZY);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_anubarak_burrower_submerge::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 66135 - Shadow Strike
class EG_spell_anubarak_shadow_strike : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_shadow_strike);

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
        GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_anubarak_shadow_strike::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(EG_spell_anubarak_shadow_strike::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 66508 - Reset Cleanup
class EG_spell_anubarak_reset_cleanup : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_reset_cleanup);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(uint32(GetEffectValue()), GetHitUnit()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_anubarak_reset_cleanup::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 65919, 67858, 67859, 67860 - Impale
class spell_impale : public SpellScript
{
    PrepareSpellScript(spell_impale);

    void HandleDamageCalc(SpellEffIndex /*effIndex*/)
    {
        if (GetHitUnit()->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PERMAFROST, GetHitUnit())))
            PreventHitDamage();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_impale::HandleDamageCalc, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 66118, 67630, 68646, 68647 - Leeching Swarm
class spell_anubarak_leeching_swarm : public AuraScript
{
    PrepareAuraScript(spell_anubarak_leeching_swarm);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_LEECHING_SWARM_DAMAGE });
    }

    void HandleEffectPeriodic(AuraEffect const* aurEff)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellMod(SPELLVALUE_BASE_POINT0, std::max<int32>(GetTarget()->CountPctFromCurHealth(aurEff->GetAmount()), 250));
        caster->CastSpell(GetTarget(), SPELL_LEECHING_SWARM_DAMAGE, args);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_anubarak_leeching_swarm::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 66240 - Leeching Swarm
class EG_spell_anubarak_leeching_swarm_damage : public SpellScript
{
    PrepareSpellScript(EG_spell_anubarak_leeching_swarm_damage);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_LEECHING_SWARM_HEAL });
    }

    void HandleResistAbsorb(DamageInfo const& damageInfo, uint32& resistAmount, int32& /*absorbAmount*/)
    {
        _leechedHealth = damageInfo.GetDamage() - resistAmount;
    }

    void HandleAfterHit()
    {
        if (!_leechedHealth)
            return;

        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellMod(SPELLVALUE_BASE_POINT0, CalculatePct(_leechedHealth, GetCaster()->GetMap()->Is25ManRaid() ? 155 : 68));
        GetHitUnit()->CastSpell(GetCaster(), SPELL_LEECHING_SWARM_HEAL, args);
    }

    void Register() override
    {
        OnCalculateResistAbsorb += SpellOnResistAbsorbCalculateFn(EG_spell_anubarak_leeching_swarm_damage::HandleResistAbsorb);
        AfterHit += SpellHitFn(EG_spell_anubarak_leeching_swarm_damage::HandleAfterHit);
    }

    int32 _leechedHealth = 0;
};

class at_trial_of_the_crusader_anubarak : public AreaTriggerScript
{
    public:
        at_trial_of_the_crusader_anubarak() : AreaTriggerScript("at_trial_of_the_crusader_anubarak") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            InstanceScript* instance = player->GetInstanceScript();
            if (instance && !player->IsGameMaster() && player->IsAlive())
                instance->SetGuidData(DATA_ANUBARAK_INTRO, player->GetGUID());
            return true;
        }
};

void AddSC_boss_anubarak_trial()
{
    RegisterTrialOfTheCrusaderCreatureAI(boss_anubarak_trial);
    RegisterTrialOfTheCrusaderCreatureAI(npc_swarm_scarab);
    RegisterTrialOfTheCrusaderCreatureAI(npc_nerubian_burrower);
    RegisterTrialOfTheCrusaderCreatureAI(npc_frost_sphere);
    RegisterTrialOfTheCrusaderCreatureAI(npc_anubarak_spike);
    RegisterTrialOfTheCrusaderCreatureAI(EG_npc_skittering_scarab);
    RegisterSpellScript(EG_spell_anubarak_permafrost_periodic);
    RegisterSpellScript(EG_spell_anubarak_pursuing_spikes_fail);
    RegisterSpellScript(EG_spell_anubarak_pursuing_spikes_targeting);
    RegisterSpellScriptWithArgs(EG_spell_anubarak_pursuing_spikes_speed, "EG_spell_anubarak_pursuing_spikes_speed_1", SPELL_SPIKE_SPEED_2);
    RegisterSpellScriptWithArgs(EG_spell_anubarak_pursuing_spikes_speed, "EG_spell_anubarak_pursuing_spikes_speed_2", SPELL_SPIKE_SPEED_3);
    RegisterSpellScript(EG_spell_anubarak_summon_scarab);
    RegisterSpellScript(EG_spell_anubarak_random_aggro);
    RegisterSpellScript(EG_spell_anubarak_burrower_submerge);
    RegisterSpellScript(EG_spell_anubarak_shadow_strike);
    RegisterSpellScript(EG_spell_anubarak_reset_cleanup);
    RegisterSpellScript(spell_impale);
    RegisterSpellScript(spell_anubarak_leeching_swarm);
    RegisterSpellScript(EG_spell_anubarak_leeching_swarm_damage);
    new at_trial_of_the_crusader_anubarak();
}
