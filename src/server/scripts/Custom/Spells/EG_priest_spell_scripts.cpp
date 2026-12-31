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
#include "Random.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"

enum MindBlastMisc
{
    SPELL_PRIEST_MIND_TRAUMA = 48301
};

// -8092 - Mind Blast
class EG_spell_pri_mind_blast : public SpellScript
{
    PrepareSpellScript(EG_spell_pri_mind_blast);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PRIEST_MIND_TRAUMA });
    }

    void HandleLaunchTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (target == caster || caster->GetShapeshiftForm() != FORM_SHADOW)
            return;

        AuraEffect const* improvedMindBlast = caster->GetAuraEffect(SPELL_AURA_ADD_FLAT_MODIFIER, SPELLFAMILY_PRIEST, 95, EFFECT_0);
        if (!improvedMindBlast || !roll_chance_i(improvedMindBlast->GetSpellInfo()->GetEffect(EFFECT_1).CalcValue(caster)))
            return;

        caster->CastSpell(target, SPELL_PRIEST_MIND_TRAUMA, true);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_pri_mind_blast::HandleLaunchTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_EG_priest_spell_scripts()
{
    RegisterSpellScript(EG_spell_pri_mind_blast);
}
