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

#ifndef HALLS_OF_STONE_H_
#define HALLS_OF_STONE_H_

#include "CreatureAIImpl.h"

#define HoSScriptName "instance_halls_of_stone"
#define DataHeader    "HOS"

uint32 const EncounterCount = 4;

enum HOSDataTypes
{
    // Bosses
    DATA_KRYSTALLUS             = 0,
    DATA_MAIDEN_OF_GRIEF        = 1,
    DATA_TRIBUNAL_OF_AGES       = 2,
    DATA_SJONNIR_THE_IRONSHAPER = 3,

    // Additional data
    /*Tribunal of Ages*/
    DATA_KADDRAK,
    DATA_MARNAK,
    DATA_ABEDNEUM,
    DATA_GO_TRIBUNAL_CONSOLE,
    DATA_GO_KADDRAK,
    DATA_GO_MARNAK,
    DATA_GO_ABEDNEUM,
    DATA_GO_SKY_FLOOR,
    DATA_GO_TRIBUNAL_CHEST,
    DATA_TRIBUNAL_OF_THE_AGES,
    DATA_DARK_MATTER,
    DATA_KADDRAK_EYE,
    DATA_KADDRAK_TRIBUNAL_EYE,
    DATA_MARNAK_EYE,
    DATA_MARNAK_TRIGGER_EYE,
    DATA_ABEDNEUM_EYE,
    DATA_ABEDNEUM_TRIGGER_EYE,
    DATA_PROTECTOR_STALKER,
    DATA_STORMCALLER_STALKER,
    DATA_CUSTODIAN_STALKER,
    DATA_BRANN_TRIBUNAL,
    DATA_BRANN_SJONNIR,
    DATA_GO_SJONNIR_DOOR,
    DATA_GO_SJONNIR_CONSOLE,
    DATA_BRANN_SPANKIN_NEW,
    DATA_LIGHTNING_CONSTRUCT_1,
    DATA_LIGHTNING_CONSTRUCT_2,
    DATA_LIGHTNING_CONSTRUCT_3
};

enum HOSCreatureIds
{
    NPC_MAIDEN_OF_GRIEF         = 27975,
    NPC_KRYSTALLUS              = 27977,
    NPC_SJONNIR_THE_IRONSHAPER  = 27978,
    NPC_MARNAK                  = 30897,
    NPC_KADDRAK                 = 30898,
    NPC_ABEDNEUM                = 30899,
    NPC_BRANN                   = 28070,
    NPC_TRIBUNAL_OF_THE_AGES    = 28234,
    NPC_DARK_MATTER             = 28235
};

enum HOSGameObjectIds
{
    GO_ABEDNEUM                 = 191669,
    GO_MARNAK                   = 191670,
    GO_KADDRAK                  = 191671,
    GO_MAIDEN_DOOR              = 191292,
    GO_BRANN_DOOR               = 191295,
    GO_SJONNIR_DOOR             = 191296,
    GO_TRIBUNAL_CONSOLE         = 193907,
    GO_TRIBUNAL_CHEST           = 190586,
    GO_TRIBUNAL_CHEST_HERO      = 193996,
    GO_TRIBUNAL_SKY_FLOOR       = 191527,
    GO_SJONNIR_CONSOLE          = 193906
};

enum HOSActions
{
    ACTION_SJONNIR_ENGAGED = 1,
    ACTION_SJONNIR_IRON_TROGGS,
    ACTION_SJONNIR_MALFORMED_OOZES,
    ACTION_SJONNIR_EARTHEN_DWARVES,
    ACTION_SJONNIR_DEFEATED,
    ACTION_TRIBUNAL_RESET
};

template <class AI, class T>
inline AI* GetHallsOfStoneAI(T* obj)
{
    return GetInstanceAI<AI>(obj, HoSScriptName);
}

#define RegisterHallsOfStoneCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetHallsOfStoneAI)

#endif // HALLS_OF_STONE_H_
