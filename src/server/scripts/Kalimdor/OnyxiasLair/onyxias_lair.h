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

#ifndef DEF_ONYXIAS_LAIR_H
#define DEF_ONYXIAS_LAIR_H

#include "CreatureAIImpl.h"

inline constexpr char const* OnyxiasLairScriptName = "instance_onyxias_lair";
inline constexpr char const* DataHeader = "OL";
inline constexpr uint32 EncounterCount = 1;

enum OnyxiasLairMisc
{
    DATA_ONYXIA = 0,

    DATA_ONYXIA_LIFTOFF,
    DATA_SHE_DEEP_BREATH_MORE,
    DATA_LAVA_FISSURE_ROAR,
    DATA_LAVA_FISSURE_ERUPTION,

    NPC_ONYXIA = 10184,
    NPC_WHELP = 11262,

    SPELL_SUMMON_ONYXIA_WHELP = 17646
};

template <class AI, class T>
inline AI* GetOnyxiasLairAI(T* obj)
{
    return GetInstanceAI<AI>(obj, OnyxiasLairScriptName);
}

#define RegisterOnyxiasLairCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetOnyxiasLairAI)

#endif
