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
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"

// -22568 - Ferocious Bite
class EG_spell_dru_ferocious_bite : public SpellScript
{
    PrepareSpellScript(EG_spell_dru_ferocious_bite);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_PLAYER;
    }

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        float attackPower = caster->GetTotalAttackPowerValue(BASE_ATTACK);
        int32 energy = -caster->ModifyPower(POWER_ENERGY, -GetEffectInfo(EFFECT_1).CalcValue());
        int32 damage = GetEffectValue();
        damage += int32(energy * (attackPower / 410 + GetEffectInfo().ChainAmplitude));
        damage += int32(CalculatePct(caster->GetComboPoints() * attackPower, 7));
        SetEffectValue(damage);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_dru_ferocious_bite::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

enum WrathMisc
{
    SPELL_DRUID_IMPROVED_INSECT_SWARM_R1 = 57849
};

// -5176 - Wrath
class EG_spell_dru_wrath : public SpellScript
{
    PrepareSpellScript(EG_spell_dru_wrath);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DRUID_IMPROVED_INSECT_SWARM_R1 });
    }

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitUnit()->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_DRUID, 0x00200000, 0, 0))
            return;

        if (AuraEffect const* aurEff = GetCaster()->GetAuraEffectOfRankedSpell(SPELL_DRUID_IMPROVED_INSECT_SWARM_R1, EFFECT_0))
            _damagePct = aurEff->GetAmount();
    }

    void HandleHit()
    {
        int32 damage = GetHitDamage();
        SetHitDamage(AddPct(damage, _damagePct));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_dru_wrath::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        OnHit += SpellHitFn(EG_spell_dru_wrath::HandleHit);
    }

    int32 _damagePct = 0;
};

void AddSC_EG_druid_spell_scripts()
{
    RegisterSpellScript(EG_spell_dru_ferocious_bite);
    RegisterSpellScript(EG_spell_dru_wrath);
}
