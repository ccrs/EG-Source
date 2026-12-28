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
#include "CellImpl.h"
#include "GridNotifiersImpl.h"
#include "Spell.h"
#include "SpellScript.h"
#include "Unit.h"

enum GlyphOfSunderArmorMisc
{
    SPELL_WARRIOR_GLYPH_OF_SUNDER_ARMOR = 58387,
    SPELL_WARRIOR_SUNDER_ARMOR_ABILITY = 7386,
    SPELL_WARRIOR_SUNDER_ARMOR_FREE_CAST = 48893
};

// 7386, -20243 - Glyph of Sunder Armor
class EG_spell_warr_glyph_of_sunder_armor : public SpellScript
{
    PrepareSpellScript(EG_spell_warr_glyph_of_sunder_armor);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_GLYPH_OF_SUNDER_ARMOR, SPELL_WARRIOR_SUNDER_ARMOR_ABILITY, SPELL_WARRIOR_SUNDER_ARMOR_FREE_CAST });
    }

    bool Load() override
    {
        return !GetSpell()->IsTriggered() && GetCaster()->HasAura(SPELL_WARRIOR_GLYPH_OF_SUNDER_ARMOR);
    }

    void HandleCast()
    {
        Unit* caster = GetCaster();
        std::list<Unit*> targets;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(caster, caster, NOMINAL_MELEE_RANGE);
        Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(caster, targets, check);
        Cell::VisitAllObjects(caster, searcher, NOMINAL_MELEE_RANGE + EXTRA_CELL_SEARCH_RADIUS);

        targets.remove_if([this, caster](Unit* target)
        {
            if (target == GetExplTargetUnit())
                return true;

            if (target->IsTotem())
                return true;

            if (target->IsCritter())
                return true;

            if (!caster->IsWithinMeleeRange(target))
                return true;

            if (!caster->HasInArc(static_cast<float>(M_PI), target))
                return true;

            if (!caster->IsValidAttackTarget(target, GetSpellInfo()))
                return true;

            return !caster->IsWithinLOSInMap(target);
        });

        if (targets.empty())
            return;

        targets.sort(Trinity::ObjectDistanceOrderPred(caster));

        caster->CastSpell(caster, SPELL_WARRIOR_SUNDER_ARMOR_FREE_CAST, true);
        caster->CastSpell(targets.front(), SPELL_WARRIOR_SUNDER_ARMOR_ABILITY, TRIGGERED_FULL_MASK & ~TRIGGERED_IGNORE_POWER_AND_REAGENT_COST);
        caster->RemoveAurasDueToSpell(SPELL_WARRIOR_SUNDER_ARMOR_FREE_CAST);
    }

    void Register() override
    {
        OnCast += SpellCastFn(EG_spell_warr_glyph_of_sunder_armor::HandleCast);
    }
};

enum VictoryRushMisc
{
    SPELL_WARRIOR_VICTORIOUS = 32216
};

// 34428 - Victory Rush
class EG_spell_warr_victory_rush : public SpellScript
{
    PrepareSpellScript(EG_spell_warr_victory_rush);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_VICTORIOUS });
    }

    void HandleCast()
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_WARRIOR_VICTORIOUS);
    }

    void Register() override
    {
        OnCast += SpellCastFn(EG_spell_warr_victory_rush::HandleCast);
    }
};

void AddSC_EG_warrior_spell_scripts()
{
    RegisterSpellScript(EG_spell_warr_glyph_of_sunder_armor);
    RegisterSpellScript(EG_spell_warr_victory_rush);
}
