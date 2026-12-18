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

#ifndef DEF_EYE_OF_ETERNITY_H
#define DEF_EYE_OF_ETERNITY_H

#include "CreatureAIImpl.h"
#include "Position.h"

inline constexpr char const* EoEScriptName = "instance_eye_of_eternity";
constexpr char const* DataHeader = "EOE";
constexpr uint32 EncounterCount = 1;

enum EyeOfEternityMisc
{
    DATA_MALYGOS_EVENT = 0,
    DATA_RESPAWN_IRIS,
    DATA_MALYGOS,
    DATA_ALEXSTRASZA_BUNNY_GUID,
    DATA_GIFT_BOX_BUNNY_GUID,
    DATA_WORLD_TRIGGER,
    DATA_ALEXSTRASZA,
    DATA_PLATFORM,
    DATA_FOCUSING_IRIS,
    DATA_HEART_OF_MAGIC,

    ACTION_LAND_ENCOUNTER_START = 0,

    DATA_START_ALEXSTRASZA_OUTRO = 1,

    SPELL_IRIS_OPENED = 61012,
    SPELL_SUMMON_RED_DRAGON_BUDDY = 56070,
    SPELL_DESPAWN_DRAKES = 64183,

    NPC_MALYGOS = 28859,
    NPC_PORTAL_TRIGGER = 30118,
    NPC_HOVER_DISK_MELEE = 30234,
    NPC_HOVER_DISK_CASTER = 30248,
    NPC_ARCANE_OVERLOAD = 30282,
    NPC_WYRMREST_SKYTALON = 30161,
    NPC_ALEXSTRASZA = 32295,
    NPC_ALEXSTRASZA_BUNNY = 31253,
    NPC_ALEXSTRASZAS_GIFT = 32448,
    NPC_WORLD_TRIGGER_LARGE_AOI = 22517,

    GO_NEXUS_RAID_PLATFORM = 193070,
    GO_EXIT_PORTAL = 193908,
    GO_FOCUSING_IRIS_10 = 193958,
    GO_FOCUSING_IRIS_25 = 193960,
    GO_ALEXSTRASZA_S_GIFT_10 = 193905,
    GO_ALEXSTRASZA_S_GIFT_25 = 193967,
    GO_HEART_OF_MAGIC_10 = 194158,
    GO_HEART_OF_MAGIC_25 = 194159,

    EVENT_FOCUSING_IRIS = 20711,
    EVENT_DESTROY_PLATFORM = 20158,

    CRITERIA_A_POKE_IN_THE_EYE_10 = 7174,
    CRITERIA_A_POKE_IN_THE_EYE_25 = 7175,

    AREA_EYE_OF_ETERNITY = 4500,

    LIGHT_DEFAULT = 1773,
    LIGHT_OBSCURE_SPACE = 1822,
    LIGHT_CHANGE_DIMENSIONS = 1823,
    LIGHT_ARCANE_RUNES = 1824,
    LIGHT_OBSCURE_ARCANE_RUNES = 1825
};

inline Position const MalygosHeartOfMagicPosition = { 755.351f, 1298.31f, 223.909f };
inline Position const MalygosExitPortalPostKillPosition = { 724.665f, 1332.97f, 220.0f, -1.151916f };

template <class AI, class T>
inline AI* GetEyeOfEternityAI(T* obj)
{
    return GetInstanceAI<AI>(obj, EoEScriptName);
}

#define RegisterEyeOfEternityCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetEyeOfEternityAI)

#endif
