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
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"

enum JaraxxusMisc
{
    SAY_INTRO = 0,
    SAY_AGGRO,
    EMOTE_LEGION_FLAME,
    EMOTE_NETHER_PORTAL,
    SAY_MISTRESS_OF_PAIN,
    EMOTE_INCINERATE,
    SAY_INCINERATE,
    EMOTE_INFERNAL_ERUPTION,
    SAY_INFERNAL_ERUPTION,
    SAY_KILL_PLAYER,
    SAY_DEATH,
    SAY_BERSERK,

    SPELL_LEGION_FLAME = 66197,
    SPELL_LEGION_FLAME_EFFECT = 66201,
    SPELL_NETHER_POWER = 67009,
    SPELL_FEL_LIGHTNING = 66528,
    SPELL_FEL_FIREBALL = 66532,
    SPELL_INCINERATE_FLESH = 66237,
    SPELL_INFERNAL_ERUPTION = 66258,
    SPELL_INFERNAL_ERUPTION_EFFECT = 66252,
    SPELL_NETHER_PORTAL = 66269,
    SPELL_NETHER_PORTAL_EFFECT = 66263,
    SPELL_HITTIN_YA = 66327,
    SPELL_HITTIN_YA_EFFECT = 66326,
    SPELL_FEL_LIGHTNING_INTRO = 67888,
    SPELL_JARAXXUS_CHAINS = 67924,
    SPELL_BERSERK = 64238,
    SPELL_SHIVAN_SLASH = 66378,
    SPELL_SPINNING_SPIKE = 66283,
    SPELL_SPINNING_SPIKE_EJECT = 68727,
    SPELL_MISTRESS_KISS = 66336,
    SPELL_MISTRESS_KISS_DAMAGE_SILENCE = 66359,
    SPELL_FEL_STREAK = 66493,

    SPLINE_CHAIN_INITIAL_MOVEMENT = 1,

    POINT_SUMMONED = 1
};

struct boss_jaraxxus : public BossAI
{
    boss_jaraxxus(Creature* creature) : BossAI(creature, DATA_JARAXXUS) { }

    void Reset() override { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_HITTIN_YA, true);
        if (instance->GetBossState(DATA_JARAXXUS) == FAIL)
        {
            DoCastSelf(SPELL_JARAXXUS_CHAINS);
            return;
        }

        DoAddEvent(1s, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->GetMotionMaster()->MoveAlongSplineChain(POINT_SUMMONED, SPLINE_CHAIN_INITIAL_MOVEMENT, true);
            return true;
        }));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        scheduler.Schedule(6s, 7s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_FEL_FIREBALL);
            context.Repeat(11s, 13s);
        })
        .Schedule(6s, 17s, [this](TaskContext context)
        {
            if (CastOnUnmarkedPlayer(SPELL_FEL_LIGHTNING))
                context.Repeat(11s, 18s);
            else
                context.Repeat(500ms);
        })
        .Schedule(5s, 10s, [this](TaskContext context)
        {
            if (Unit* target = CastOnUnmarkedPlayer(SPELL_LEGION_FLAME))
            {
                Talk(EMOTE_LEGION_FLAME, target);
                context.Repeat(30s, 31s);
            }
            else
                context.Repeat(500ms);
        })
        .Schedule(14s, 15s, [this](TaskContext context)
        {
            if (Unit* target = CastOnUnmarkedPlayer(SPELL_INCINERATE_FLESH))
            {
                Talk(EMOTE_INCINERATE, target);
                Talk(SAY_INCINERATE);
                context.Repeat(21s, 24s);
            }
            else
                context.Repeat(500ms);
        })
        .Schedule(20s, 22s, [this](TaskContext context)
        {
            if (DoCastSelf(SPELL_NETHER_POWER) == SPELL_CAST_OK)
                context.Repeat(42s, 46s);
            else
                context.Repeat(500ms);
        })
        .Schedule(20s, [this](TaskContext context)
        {
            if (DoCastSelf(SPELL_NETHER_PORTAL) == SPELL_CAST_OK)
            {
                Talk(EMOTE_NETHER_PORTAL);
                Talk(SAY_MISTRESS_OF_PAIN);
                context.Repeat(2min);
            }
            else
                context.Repeat(500ms);
        })
        .Schedule(80s, [this](TaskContext context)
        {
            if (DoCastSelf(SPELL_INFERNAL_ERUPTION) == SPELL_CAST_OK)
            {
                Talk(EMOTE_INFERNAL_ERUPTION);
                Talk(SAY_INFERNAL_ERUPTION);
                context.Repeat(2min);
            }
            else
                context.Repeat(500ms);
        })
        .Schedule(10min, [this](TaskContext /*context*/)
        {
            Talk(SAY_BERSERK);
            DoCastSelf(SPELL_BERSERK, true);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        instance->SetBossState(DATA_JARAXXUS, FAIL);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_JARAXXUS_ENGAGE)
        {
            me->RemoveAurasDueToSpell(SPELL_JARAXXUS_CHAINS);
            StartCombat();
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != SPLINE_CHAIN_MOTION_TYPE || pointId != POINT_SUMMONED)
            return;

        if (Creature* wilfred = instance->GetCreature(DATA_FIZZLEBANG))
            me->SetFacingToObject(wilfred);

        DoAddEvent(10500ms, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            Talk(SAY_INTRO);
            return true;
        }));
        DoAddEvent(17500ms, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            DoCastSelf(SPELL_FEL_LIGHTNING_INTRO);
            return true;
        }));
        DoAddEvent(20500ms, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            me->SetFacingTo(4.729842f);
            return true;
        }));
        DoAddEvent(27500ms, new Trinity::Helpers::Events::GenericEvent(me, [this](WorldObject* /*owner*/)
        {
            StartCombat();
            return true;
        }));
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL_PLAYER);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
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
    void StartCombat()
    {
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    Unit* CastOnUnmarkedPlayer(uint32 spellId)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true, true, -SPELL_HITTIN_YA_EFFECT);
        if (target && DoCast(target, spellId) == SPELL_CAST_OK)
            return target;

        return nullptr;
    }
};

struct npc_legion_flame : public ScriptedAI
{
    npc_legion_flame(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        SetCombatMovement(false);
    }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        EncounterState const state = _instance->GetBossState(DATA_JARAXXUS);
        if (state != IN_PROGRESS && state != DONE)
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (Creature* jaraxxus = _instance->GetCreature(DATA_JARAXXUS))
            if (jaraxxus->IsAlive())
                jaraxxus->AI()->JustSummoned(me);

        DoCastSelf(SPELL_LEGION_FLAME_EFFECT, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

private:
    InstanceScript* _instance;
};

struct npc_infernal_volcano : public ScriptedAI
{
    npc_infernal_volcano(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_INFERNAL_ERUPTION_EFFECT, true);
        if (IsHeroic())
            me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};

struct npc_nether_portal : public ScriptedAI
{
    npc_nether_portal(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_NETHER_PORTAL_EFFECT, true);
        if (IsHeroic())
            me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};

struct npc_jaraxxus_addAI : public ScriptedAI
{
    npc_jaraxxus_addAI(Creature* creature, uint32 corpseDelay) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _corpseDelay(corpseDelay) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        Creature* jaraxxus = _instance->GetCreature(DATA_JARAXXUS);
        if (!jaraxxus || _instance->GetBossState(DATA_JARAXXUS) != IN_PROGRESS)
        {
            me->DespawnOrUnsummon();
            return;
        }

        jaraxxus->AI()->JustSummoned(me);
        me->SetCorpseDelay(_corpseDelay, true);
        SetAggressiveStateAfter(randtime(2000ms, 2500ms), me, true, jaraxxus);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_HITTIN_YA, true);
        DoZoneInCombat();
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

protected:
    InstanceScript* _instance;
    TaskScheduler _scheduler;

private:
    uint32 const _corpseDelay;
};

struct npc_fel_infernal : public npc_jaraxxus_addAI
{
    npc_fel_infernal(Creature* creature) : npc_jaraxxus_addAI(creature, 3)
    {
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_jaraxxus_addAI::JustEngagedWith(who);
        _scheduler.Schedule(10s, 11s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true))
                DoCast(target, SPELL_FEL_STREAK);
            context.Repeat(20500ms);
        });
    }
};

struct npc_mistress_of_pain : public npc_jaraxxus_addAI
{
    npc_mistress_of_pain(Creature* creature) : npc_jaraxxus_addAI(creature, 2)
    {
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_JUMPING);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_jaraxxus_addAI::JustEngagedWith(who);
        _scheduler.Schedule(4s, 8s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHIVAN_SLASH);
            context.Repeat(11s, 18s);
        })
        .Schedule(8s, 10s, [this](TaskContext context)
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true, true, -SPELL_HITTIN_YA_EFFECT);
            if (target && DoCast(target, SPELL_SPINNING_SPIKE) == SPELL_CAST_OK)
                context.Repeat(20s, 21s);
            else
                context.Repeat(500ms);
        });

        if (IsHeroic())
        {
            _scheduler.Schedule(15s, [this](TaskContext context)
            {
                DoCastSelf(SPELL_MISTRESS_KISS);
                context.Repeat(30s);
            });
        }
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply)
            return;

        DoAddEvent(1s, new Trinity::Helpers::Events::GenericEvent(me, [this, guid = passenger->GetGUID()](WorldObject* /*owner*/)
        {
            Unit* target = ObjectAccessor::GetUnit(*me, guid);
            if (target && target->GetVehicleBase() == me)
                DoCast(target, SPELL_SPINNING_SPIKE_EJECT, true);
            return true;
        }));
    }
};

// 67009 - Nether Power
class EG_spell_jaraxxus_nether_power : public SpellScript
{
    PrepareSpellScript(EG_spell_jaraxxus_nether_power);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ static_cast<uint32>(spellInfo->GetEffect(EFFECT_0).CalcValue()) });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        for (uint8 i = 0; i < 11; ++i)
            GetCaster()->CastSpell(GetCaster(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_jaraxxus_nether_power::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 68727 - Spinning Pain Spike
class EG_spell_mistress_spinning_pain_spike_eject : public AuraScript
{
    PrepareAuraScript(EG_spell_mistress_spinning_pain_spike_eject);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ spellInfo->GetEffect(EFFECT_0).TriggerSpell });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, aurEff->GetSpellEffectInfo().TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(EG_spell_mistress_spinning_pain_spike_eject::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 66334, 67905, 67906, 67907 - Mistress' Kiss
class spell_mistress_kiss : public AuraScript
{
    PrepareAuraScript(spell_mistress_kiss);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ spellInfo->GetEffect(EFFECT_0).TriggerSpell });
    }

    void HandleDummyTick(AuraEffect const* aurEff)
    {
        Unit* caster = GetCaster();
        if (!caster || !GetTarget()->HasUnitState(UNIT_STATE_CASTING))
            return;

        caster->CastSpell(GetTarget(), aurEff->GetSpellEffectInfo().TriggerSpell, true);
        Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mistress_kiss::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 70110 - Mistress Kiss Script Effect
class EG_spell_mistress_kiss_script_effect : public SpellScript
{
    PrepareSpellScript(EG_spell_mistress_kiss_script_effect);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MISTRESS_KISS_DAMAGE_SILENCE });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_MISTRESS_KISS_DAMAGE_SILENCE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_mistress_kiss_script_effect::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66336, 67076, 67077, 67078 - Mistress' Kiss
class spell_mistress_kiss_area : public SpellScript
{
    PrepareSpellScript(spell_mistress_kiss_area);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ static_cast<uint32>(spellInfo->GetEffect(EFFECT_0).CalcValue()) });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || player->GetPowerType() != POWER_MANA;
        });
        Trinity::Containers::RandomResize(targets, 1);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mistress_kiss_area::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_mistress_kiss_area::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66493 - Fel Streak
class spell_fel_streak_visual : public SpellScript
{
    PrepareSpellScript(spell_fel_streak_visual);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ static_cast<uint32>(spellInfo->GetEffect(EFFECT_0).CalcValue()) });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_fel_streak_visual::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

void AddSC_boss_jaraxxus()
{
    RegisterTrialOfTheCrusaderCreatureAI(boss_jaraxxus);
    RegisterTrialOfTheCrusaderCreatureAI(npc_legion_flame);
    RegisterTrialOfTheCrusaderCreatureAI(npc_infernal_volcano);
    RegisterTrialOfTheCrusaderCreatureAI(npc_nether_portal);
    RegisterTrialOfTheCrusaderCreatureAI(npc_fel_infernal);
    RegisterTrialOfTheCrusaderCreatureAI(npc_mistress_of_pain);

    RegisterSpellScript(EG_spell_jaraxxus_nether_power);
    RegisterSpellScript(EG_spell_mistress_spinning_pain_spike_eject);
    RegisterSpellScript(spell_mistress_kiss);
    RegisterSpellScript(EG_spell_mistress_kiss_script_effect);
    RegisterSpellScript(spell_mistress_kiss_area);
    RegisterSpellScript(spell_fel_streak_visual);
}
