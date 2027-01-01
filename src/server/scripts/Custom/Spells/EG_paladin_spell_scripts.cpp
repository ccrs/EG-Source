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
#include "ItemTemplate.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"
#include <cmath>

// 53595 - Hammer of the Righteous
class EG_spell_pal_hammer_of_the_righteous : public SpellScript
{
    PrepareSpellScript(EG_spell_pal_hammer_of_the_righteous);

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        float weaponDamage = caster->GetTotalAttackPowerValue(BASE_ATTACK) / 14.0f * caster->GetAPMultiplier(BASE_ATTACK, false);
        for (uint8 i = 0; i < MAX_ITEM_PROTO_DAMAGES; ++i)
            weaponDamage += (caster->GetWeaponDamageRange(BASE_ATTACK, MINDAMAGE, i) + caster->GetWeaponDamageRange(BASE_ATTACK, MAXDAMAGE, i)) / 2.0f;

        SetEffectValue(GetEffectValue() + GetEffectInfo(EFFECT_2).CalcValue(caster) * int32(weaponDamage * float(IN_MILLISECONDS)) / caster->GetAttackTime(BASE_ATTACK));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_pal_hammer_of_the_righteous::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

enum ShieldOfRighteousnessMisc
{
    SPELL_PALADIN_T8_PROTECTION_4P_BONUS = 64882,
    SPELL_PALADIN_AEGIS = 64883
};

// -53600 - Shield of Righteousness
class EG_spell_pal_shield_of_righteousness : public SpellScript
{
    PrepareSpellScript(EG_spell_pal_shield_of_righteousness);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PALADIN_T8_PROTECTION_4P_BONUS, SPELL_PALADIN_AEGIS });
    }

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (caster->HasAura(SPELL_PALADIN_T8_PROTECTION_4P_BONUS))
            caster->CastSpell(caster, SPELL_PALADIN_AEGIS, true);

        float level = caster->GetLevel();
        float blockValue = caster->GetShieldBlockValue();
        if (blockValue > level * 30.0f)
            blockValue = level * 34.5f - level * 4.5f * std::pow(std::max(level * 39.5f - blockValue, 0.0f) / (level * 9.5f), 2.0f);

        SetEffectValue(GetEffectValue() + CalculatePct(int32(blockValue), GetEffectInfo(EFFECT_1).CalcValue(caster)));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_pal_shield_of_righteousness::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_EG_paladin_spell_scripts()
{
    RegisterSpellScript(EG_spell_pal_hammer_of_the_righteous);
    RegisterSpellScript(EG_spell_pal_shield_of_righteousness);
}
