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

enum BreathingTubeMisc
{
    SPELL_BREATHING_TUBE_CHANNEL = 44270
};

// 50002 - Breathing Tube
class EG_spell_item_breathing_tube : public AuraScript
{
    PrepareAuraScript(EG_spell_item_breathing_tube);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BREATHING_TUBE_CHANNEL });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (target->IsNonMeleeSpellCast(false) && !target->FindCurrentSpellBySpellId(SPELL_BREATHING_TUBE_CHANNEL))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(EG_spell_item_breathing_tube::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 33953 - Essence of Life
class EG_spell_item_essence_of_life : public AuraScript
{
    PrepareAuraScript(EG_spell_item_essence_of_life);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        if (!spellInfo || spellInfo->Mechanic == MECHANIC_BANDAGE)
            return false;

        return spellInfo->HasEffect(SPELL_EFFECT_HEAL) || spellInfo->HasEffect(SPELL_EFFECT_HEAL_PCT) || spellInfo->HasEffect(SPELL_EFFECT_HEAL_MAX_HEALTH) || spellInfo->HasEffect(SPELL_EFFECT_HEAL_MECHANICAL) || spellInfo->HasAura(SPELL_AURA_PERIODIC_HEAL);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(EG_spell_item_essence_of_life::CheckProc);
    }
};

void AddSC_EG_item_spell_scripts()
{
    RegisterSpellScript(EG_spell_item_breathing_tube);
    RegisterSpellScript(EG_spell_item_essence_of_life);
}
