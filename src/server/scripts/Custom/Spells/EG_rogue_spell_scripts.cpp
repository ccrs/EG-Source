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
#include "Player.h"
#include "Random.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include <cmath>

// -14143 - Remorseless
class EG_spell_rog_remorseless : public AuraScript
{
    PrepareAuraScript(EG_spell_rog_remorseless);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Unit* target = eventInfo.GetActionTarget();
        if (target->IsAlive())
            return true;

        Player* player = GetTarget()->ToPlayer();
        return !player || !player->isHonorOrXPTarget(target);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(EG_spell_rog_remorseless::CheckProc);
    }
};

enum SavageCombatMisc
{
    SPELL_ROGUE_SAVAGE_COMBAT_R1 = 58684,
    SPELL_ROGUE_SAVAGE_COMBAT_R2 = 58683
};

// -2818 - Deadly Poison
// 3409 - Crippling Poison
// 5760 - Mind-numbing Poison
// -13218 - Wound Poison
class EG_spell_rog_savage_combat : public AuraScript
{
    PrepareAuraScript(EG_spell_rog_savage_combat);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_SAVAGE_COMBAT_R1, SPELL_ROGUE_SAVAGE_COMBAT_R2 });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (target->GetAuraEffect(SPELL_AURA_MOD_ATTACKER_SPELL_AND_WEAPON_CRIT_CHANCE, SPELLFAMILY_ROGUE, 0, 0x80000, 0))
            return;

        target->RemoveAurasDueToSpell(SPELL_ROGUE_SAVAGE_COMBAT_R1);
        target->RemoveAurasDueToSpell(SPELL_ROGUE_SAVAGE_COMBAT_R2);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(EG_spell_rog_savage_combat::HandleRemove, EFFECT_2, SPELL_AURA_MOD_ATTACKER_SPELL_AND_WEAPON_CRIT_CHANCE, AURA_EFFECT_HANDLE_REAL);
    }
};

enum FinisherMisc
{
    SPELL_ROGUE_EVISCERATE_AND_ENVENOM_BONUS_DAMAGE = 37169,

    ICON_ROGUE_MASTER_POISONER = 1960
};

// -32645 - Envenom
class EG_spell_rog_envenom : public SpellScript
{
    PrepareSpellScript(EG_spell_rog_envenom);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_EVISCERATE_AND_ENVENOM_BONUS_DAMAGE });
    }

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        int32 comboPoints = caster->GetComboPoints();
        if (!comboPoints)
            return;

        int32 damage = GetEffectValue();
        if (AuraEffect const* deadlyPoison = GetHitUnit()->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_ROGUE, 0x10000, 0, 0, caster->GetGUID()))
        {
            int32 doses = std::min<int32>(deadlyPoison->GetBase()->GetStackAmount(), comboPoints);
            damage = GetEffectInfo().BasePoints * doses + int32(caster->GetTotalAttackPowerValue(BASE_ATTACK) * 0.09f * comboPoints);

            AuraEffect const* masterPoisoner = caster->GetAuraEffect(SPELL_AURA_MOD_AURA_DURATION_BY_DISPEL_NOT_STACK, SPELLFAMILY_ROGUE, ICON_ROGUE_MASTER_POISONER, EFFECT_1);
            if (!masterPoisoner || !roll_chance_i(masterPoisoner->GetSpellInfo()->GetEffect(EFFECT_2).CalcValue(caster)))
                deadlyPoison->GetBase()->ModStackAmount(-doses);
        }

        if (AuraEffect const* setBonus = caster->GetAuraEffect(SPELL_ROGUE_EVISCERATE_AND_ENVENOM_BONUS_DAMAGE, EFFECT_0))
            damage += setBonus->GetAmount() * comboPoints;

        SetEffectValue(damage);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_rog_envenom::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// -2098 - Eviscerate
class EG_spell_rog_eviscerate : public SpellScript
{
    PrepareSpellScript(EG_spell_rog_eviscerate);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_EVISCERATE_AND_ENVENOM_BONUS_DAMAGE });
    }

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        int32 comboPoints = caster->GetComboPoints();
        if (!comboPoints)
            return;

        int32 damage = GetEffectValue() + std::lroundf(caster->GetTotalAttackPowerValue(BASE_ATTACK) * comboPoints * 0.07f);
        if (AuraEffect const* setBonus = caster->GetAuraEffect(SPELL_ROGUE_EVISCERATE_AND_ENVENOM_BONUS_DAMAGE, EFFECT_0))
            damage += setBonus->GetAmount() * comboPoints;

        SetEffectValue(damage);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_rog_eviscerate::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_EG_rogue_spell_scripts()
{
    RegisterSpellScript(EG_spell_rog_envenom);
    RegisterSpellScript(EG_spell_rog_eviscerate);
    RegisterSpellScript(EG_spell_rog_remorseless);
    RegisterSpellScript(EG_spell_rog_savage_combat);
}
