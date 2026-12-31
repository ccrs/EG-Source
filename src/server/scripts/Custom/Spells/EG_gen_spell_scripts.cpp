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
#include "SpellScript.h"

// 24340, 26558, 28884, 36837, 38903, 41276, 57467 - Meteor
// 26789 - Shard of the Fallen Star
// 31436 - Malevolent Cleave
// 35181 - Dive Bomb
// 40810, 43267, 43268 - Saber Lash
// 42384, 55319, 55324, 56586 - Brutal Swipe
// 45150 - Meteor Slash
// 64422, 64688 - Sonic Screech
// 70492, 72505, 72624, 72625 - Ooze Eruption
// 71904 - Chaos Bane
// 72373 - Shared Suffering
class EG_spell_gen_split_damage : public SpellScript
{
    PrepareSpellScript(EG_spell_gen_split_damage);

    void HandleLaunchTarget(SpellEffIndex effIndex)
    {
        SetEffectValue(int32(GetEffectValue() / GetSpell()->GetUnitTargetCountForEffect(effIndex)));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(EG_spell_gen_split_damage::HandleLaunchTarget, EFFECT_ALL, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 71021 - Saber Lash
class EG_spell_gen_saber_lash : public SpellScript
{
    PrepareSpellScript(EG_spell_gen_saber_lash);

    void HandleHit()
    {
        SetHitDamage(int32(GetHitDamage() / GetUnitTargetCountForEffect(EFFECT_0)));
    }

    void Register() override
    {
        OnHit += SpellHitFn(EG_spell_gen_saber_lash::HandleHit);
    }
};

void AddSC_EG_gen_spell_scripts()
{
    RegisterSpellScript(EG_spell_gen_saber_lash);
    RegisterSpellScript(EG_spell_gen_split_damage);
}
