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

#ifndef OBSIDIAN_SANCTUM_H_
#define OBSIDIAN_SANCTUM_H_

#include "CreatureAIImpl.h"

inline constexpr char const* OSScriptName = "instance_obsidian_sanctum";
constexpr char const* DataHeader = "OS";
constexpr uint32 EncounterCount = 4;

enum ObsidianSanctumMisc
{
    DATA_SARTHARION = 0,
    DATA_TENEBRON,
    DATA_SHADRON,
    DATA_VESPERON,
    DATA_TWILIGHT_PORTAL,
    DATA_TWILIGHT_ACHIEVEMENTS,
    DATA_GONNA_GO_WHEN_THE_VOLCANO_BLOWS,
    DATA_EGG_CONTROLLER,
    DATA_REALM_OWNER,
    DATA_OPEN_REALMS,
    DATA_OPEN_SOLO_REALMS,
    DATA_REALM_OPEN_SOLO,
    DATA_REALM_OPEN_ENCOUNTER,
    DATA_REALM_CLOSE_REQUEST,
    DATA_REALM_CLOSED,
    DATA_ENCOUNTER_ROLE,
    DATA_ENGAGE_TRASH,
    DATA_DESPAWN_ENCOUNTER_ADDS,
    DATA_LAVA_STRIKE,

    LAVA_STRIKE_SINGLE = 0,
    LAVA_STRIKE_ALL,

    ACTION_CLOSE_REALM = 1,
    ACTION_HATCH_EGG,
    ACTION_JOIN_ENCOUNTER,
    ACTION_ENCOUNTER_RESET,
    ACTION_CALL_DRAKE,

    SPELL_TWILIGHT_SHIFT_REMOVAL_ALL = 61190,
    SPELL_CYCLONE_AURA_10 = 57598,
    SPELL_CYCLONE_AURA_25 = 58964,

    NPC_SARTHARION = 28860,
    NPC_TENEBRON = 30452,
    NPC_SHADRON = 30451,
    NPC_VESPERON = 30449,
    NPC_LAVA_BLAZE = 30643,
    NPC_FIRE_CYCLONE = 30648,
    NPC_TWILIGHT_WHELP = 30890,
    NPC_SARTHARION_TWILIGHT_WHELP = 31214,
    NPC_TENEBRON_EGG_CONTROLLER = 31138,
    NPC_VESPERON_CONTROLLER = 30878,
    NPC_ONYX_SANCTUM_GUARDIAN = 30453,
    NPC_ONYX_BROOD_GENERAL = 30680,
    NPC_ONYX_BLAZE_MISTRESS = 30681,
    NPC_ONYX_FLIGHT_CAPTAIN = 30682,

    GO_TWILIGHT_PORTAL = 193988,

    CRITERIA_VOLCANO_BLOWS_10 = 7326,
    CRITERIA_VOLCANO_BLOWS_25 = 7327
};

template <class AI, class T>
inline AI* GetObsidianSanctumAI(T* obj)
{
    return GetInstanceAI<AI>(obj, OSScriptName);
}

#define RegisterObsidianSanctumCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetObsidianSanctumAI)

#endif // OBSIDIAN_SANCTUM_H_
