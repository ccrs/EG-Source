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
#include "CombatAI.h"
#include "ScriptedCreature.h"

enum ArmyOfTheDeadMisc
{
    SPELL_DK_ARMY_PERIODIC_TAUNT = 43264,
    SPELL_DK_ARMY_CLAW = 47468,
    SPELL_DK_ARMY_LEAP = 47482,
};

struct EG_npc_pet_dk_army_of_the_dead : public AggressorAI
{
    EG_npc_pet_dk_army_of_the_dead(Creature* creature) : AggressorAI(creature) { }

    void JustAppeared() override
    {
        AggressorAI::JustAppeared();

        me->SetPowerType(POWER_ENERGY);
        me->SetFullPower(POWER_ENERGY);

        _scheduler.Schedule(4s, 6s, [this](TaskContext /*taunt*/)
        {
            DoCastSelf(SPELL_DK_ARMY_PERIODIC_TAUNT, true);
        })
        .Schedule(1s, [this](TaskContext leap)
        {
            if (DoCastVictim(SPELL_DK_ARMY_LEAP) == SPELL_CAST_OK)
                leap.Repeat(20s);
            else
                leap.Repeat(1s);
        })
        .Schedule(1s, [this](TaskContext claw)
        {
            DoCastVictim(SPELL_DK_ARMY_CLAW);
            claw.Repeat(1s);
        });
    }

    bool CanAIAttack(Unit const* target) const override
    {
        Unit* owner = me->GetOwner();
        if (owner && !target->IsInCombatWith(owner) && !target->IsInCombatWith(me))
            return false;

        return AggressorAI::CanAIAttack(target);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        AggressorAI::UpdateAI(diff);
    }

private:
    TaskScheduler _scheduler;
};

void AddSC_EG_pet_scripts()
{
    RegisterCreatureAI(EG_npc_pet_dk_army_of_the_dead);
}
