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

#include "ScriptMgr.h"
#include "Creature.h"
#include "Pet.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Unit.h"

// 43263 - Ghoul Taunt
class EG_spell_dk_ghoul_taunt : public SpellScript
{
    PrepareSpellScript(EG_spell_dk_ghoul_taunt);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* owner = GetCaster()->GetOwner();
        targets.remove_if([owner](WorldObject* target)
        {
            Creature* creature = target->ToCreature();
            return !creature || creature->isWorldBoss() || !creature->IsInCombatWith(owner);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(EG_spell_dk_ghoul_taunt::FilterTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 58686 - Glyph of the Ghoul
class EG_spell_dk_glyph_of_the_ghoul : public AuraScript
{
    PrepareAuraScript(EG_spell_dk_glyph_of_the_ghoul);

    void HandleChange(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Guardian* pet = GetTarget()->GetGuardianPet())
            if (pet->IsPetGhoul())
                pet->UpdateAllStats();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(EG_spell_dk_glyph_of_the_ghoul::HandleChange, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_dk_glyph_of_the_ghoul::HandleChange, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

enum DeathKnightRuneDamageMisc
{
    SPELL_LICHFLAME = 56903
};

// 50401 - Razor Frost
// 56903 - Lichflame
class EG_spell_dk_rune_damage : public SpellScript
{
    PrepareSpellScript(EG_spell_dk_rune_damage);

    void HandleHit()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        int32 damagePct = GetEffectInfo(EFFECT_0).CalcValue(caster);
        if (GetSpellInfo()->Id == SPELL_LICHFLAME && target->GetCreatureType() == CREATURE_TYPE_UNDEAD)
            damagePct *= 2;

        uint32 damage = urand(uint32(caster->GetWeaponDamageRange(BASE_ATTACK, MINDAMAGE)), uint32(caster->GetWeaponDamageRange(BASE_ATTACK, MAXDAMAGE)));
        damage = caster->MeleeDamageBonusDone(target, damage, BASE_ATTACK, GetSpellInfo());
        damage = target->MeleeDamageBonusTaken(caster, damage, BASE_ATTACK, GetSpellInfo(), GetSpellInfo()->GetSchoolMask());
        SetHitDamage(CalculatePct(int32(damage), damagePct));
    }

    void Register() override
    {
        OnHit += SpellHitFn(EG_spell_dk_rune_damage::HandleHit);
    }
};

// -49020 - Obliterate
class EG_spell_dk_obliterate : public SpellScript
{
    PrepareSpellScript(EG_spell_dk_obliterate);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        _targetHit = true;
    }

    void HandleAfterHit()
    {
        if (!_targetHit)
            return;

        Unit* caster = GetCaster();
        AuraEffect const* annihilation = caster->GetDummyAuraEffect(SPELLFAMILY_DEATHKNIGHT, 2710, EFFECT_0);
        if (annihilation && roll_chance_i(annihilation->GetAmount()))
            return;

        GetHitUnit()->GetDiseasesByCaster(caster->GetGUID(), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_dk_obliterate::HandleDummy, EFFECT_2, SPELL_EFFECT_DUMMY);
        AfterHit += SpellHitFn(EG_spell_dk_obliterate::HandleAfterHit);
    }

private:
    bool _targetHit = false;
};

// -48721 - Blood Boil
class EG_spell_dk_blood_boil : public SpellScript
{
    PrepareSpellScript(EG_spell_dk_blood_boil);

    void HandleHit()
    {
        for (Unit::AuraApplicationMap::value_type const& itr : GetHitUnit()->GetAppliedAuras())
        {
            Aura const* aura = itr.second->GetBase();
            if (itr.second->IsPositive() || aura->IsPassive() || aura->GetSpellInfo()->Dispel != DISPEL_DISEASE)
                continue;

            SetHitDamage(GetHitDamage() + CalculatePct(GetHitDamage(), 50));
            break;
        }
    }

    void Register() override
    {
        OnHit += SpellHitFn(EG_spell_dk_blood_boil::HandleHit);
    }
};

// 53386 - Cinderglacier
class EG_spell_dk_cinderglacier : public AuraScript
{
    PrepareAuraScript(EG_spell_dk_cinderglacier);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        return spellInfo && !spellInfo->HasAttribute(SPELL_ATTR3_REQ_OFFHAND);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(EG_spell_dk_cinderglacier::CheckProc);
    }
};

enum DeathKnightDeathchillMisc
{
    SPELL_KILLING_MACHINE = 51124
};

// 49796 - Deathchill
class EG_spell_dk_deathchill : public AuraScript
{
    PrepareAuraScript(EG_spell_dk_deathchill);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_KILLING_MACHINE });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        AuraEffect const* killingMachine = GetTarget()->GetAuraEffect(SPELL_KILLING_MACHINE, EFFECT_0);
        return !killingMachine || !killingMachine->IsAffectingSpell(eventInfo.GetSpellInfo());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(EG_spell_dk_deathchill::CheckProc);
    }
};

// 51905 - Death Knight Rune Weapon Scaling 01
class EG_spell_dk_rune_weapon_scaling_01 : public AuraScript
{
    PrepareAuraScript(EG_spell_dk_rune_weapon_scaling_01);

    bool Load() override
    {
        return GetCaster() && GetCaster()->IsMinion() && GetCaster()->ToMinion()->IsRuneWeapon() && GetCaster()->ToMinion()->GetOwner()->GetTypeId() == TYPEID_PLAYER;
    }

    void CalculateAmountCrit(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
    {
        canBeRecalculated = false;
        amount = int32(std::lround(GetCaster()->ToMinion()->GetOwner()->GetUnitCriticalChanceDone(BASE_ATTACK) - GetCaster()->GetUnitCriticalChanceDone(BASE_ATTACK)));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(EG_spell_dk_rune_weapon_scaling_01::CalculateAmountCrit, EFFECT_0, SPELL_AURA_MOD_CRIT_PCT);
    }
};

void AddSC_EG_dk_spell_scripts()
{
    RegisterSpellScript(EG_spell_dk_blood_boil);
    RegisterSpellScript(EG_spell_dk_cinderglacier);
    RegisterSpellScript(EG_spell_dk_deathchill);
    RegisterSpellScript(EG_spell_dk_ghoul_taunt);
    RegisterSpellScript(EG_spell_dk_glyph_of_the_ghoul);
    RegisterSpellScript(EG_spell_dk_rune_damage);
    RegisterSpellScript(EG_spell_dk_rune_weapon_scaling_01);
    RegisterSpellScript(EG_spell_dk_obliterate);
}
