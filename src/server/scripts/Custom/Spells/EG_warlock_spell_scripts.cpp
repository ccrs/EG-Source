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
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "Unit.h"

enum ConflagrateMisc
{
    SPELL_WARLOCK_GLYPH_OF_CONFLAGRATE = 56235
};

// -348 - Immolate
// 47960, 61291 - Shadowflame
class EG_spell_warl_conflagrate_source : public AuraScript
{
    PrepareAuraScript(EG_spell_warl_conflagrate_source);

public:
    int32 GetTickDamage() const { return _tickDamage; }

    void RecordTickDamage(AuraEffect const* aurEff, Unit* caster)
    {
        int32 baseAmount = aurEff->GetBaseAmount();
        _tickDamage = caster->SpellDamageBonusDone(GetUnitOwner(), GetSpellInfo(), aurEff->GetSpellEffectInfo().CalcValue(caster, &baseAmount), DOT, aurEff->GetSpellEffectInfo(), 1.0f);
    }

private:
    void CalculateAmount(AuraEffect const* aurEff, int32& /*amount*/, bool& /*canBeRecalculated*/)
    {
        if (Unit* caster = GetCaster())
            RecordTickDamage(aurEff, caster);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(EG_spell_warl_conflagrate_source::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }

    int32 _tickDamage = 0;
};

// 17962 - Conflagrate
class EG_spell_warl_conflagrate : public SpellScript
{
    PrepareSpellScript(EG_spell_warl_conflagrate);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARLOCK_GLYPH_OF_CONFLAGRATE });
    }

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        AuraEffect const* source = target->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_WARLOCK, 0x4, 0, 0, caster->GetGUID());
        if (!source)
            source = target->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_WARLOCK, 0, 0, 0x2, caster->GetGUID());
        if (!source)
            return;

        EG_spell_warl_conflagrate_source* script = source->GetBase()->GetScript<EG_spell_warl_conflagrate_source>("EG_spell_warl_conflagrate_source");
        if (!script)
            return;

        if (!script->GetTickDamage())
            script->RecordTickDamage(source, caster);

        int32 damage = script->GetTickDamage() * int32(source->GetSpellInfo()->GetMaxTicks());
        SetEffectValue(CalculatePct(damage, GetEffectInfo(EFFECT_1).CalcValue(caster)));
        GetSpell()->SetSpellValue(SPELLVALUE_BASE_POINT1, CalculatePct(damage, GetEffectInfo(EFFECT_2).CalcValue(caster)) / int32(GetSpellInfo()->GetMaxTicks()));

        if (target == GetHitUnit() && !caster->HasAura(SPELL_WARLOCK_GLYPH_OF_CONFLAGRATE))
            target->RemoveAurasDueToSpell(source->GetId(), caster->GetGUID());
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_warl_conflagrate::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// -29722 - Incinerate
class EG_spell_warl_incinerate : public SpellScript
{
    PrepareSpellScript(EG_spell_warl_incinerate);

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitUnit()->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_WARLOCK, 0x4, 0, 0))
            return;

        SetEffectValue(GetEffectValue() + GetEffectValue() / 4);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_warl_incinerate::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

enum ShadowBiteMisc
{
    SPELL_WARLOCK_IMPROVED_FELHUNTER_R1 = 54037,
    SPELL_WARLOCK_IMPROVED_FELHUNTER_MANA = 54425
};

// -54049 - Shadow Bite
class EG_spell_warl_shadow_bite : public SpellScript
{
    PrepareSpellScript(EG_spell_warl_shadow_bite);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARLOCK_IMPROVED_FELHUNTER_R1, SPELL_WARLOCK_IMPROVED_FELHUNTER_MANA });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* owner = caster->GetOwner();
        if (!owner)
            return;

        if (AuraEffect const* improvedFelhunter = owner->GetAuraEffectOfRankedSpell(SPELL_WARLOCK_IMPROVED_FELHUNTER_R1, EFFECT_0))
            caster->CastSpell(caster, SPELL_WARLOCK_IMPROVED_FELHUNTER_MANA, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellBP0(sSpellMgr->AssertSpellInfo(SPELL_WARLOCK_IMPROVED_FELHUNTER_MANA)->GetEffect(EFFECT_0).CalcValue() * improvedFelhunter->GetSpellInfo()->GetRank()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(EG_spell_warl_shadow_bite::HandleHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_EG_warlock_spell_scripts()
{
    RegisterSpellScript(EG_spell_warl_conflagrate_source);
    RegisterSpellScript(EG_spell_warl_conflagrate);
    RegisterSpellScript(EG_spell_warl_incinerate);
    RegisterSpellScript(EG_spell_warl_shadow_bite);
}
