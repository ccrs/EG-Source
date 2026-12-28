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
#include "SpellScript.h"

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

void AddSC_EG_rogue_spell_scripts()
{
    RegisterSpellScript(EG_spell_rog_remorseless);
}
