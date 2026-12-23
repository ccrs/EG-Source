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

#include "obsidian_sanctum.h"
#include "Containers.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <map>

static ObjectData const ObsidianSanctumCreatures[] =
{
    { NPC_SARTHARION, DATA_SARTHARION },
    { NPC_TENEBRON, DATA_TENEBRON },
    { NPC_SHADRON, DATA_SHADRON },
    { NPC_VESPERON, DATA_VESPERON },
    { NPC_TENEBRON_EGG_CONTROLLER, DATA_EGG_CONTROLLER },
    { 0, 0 }
};

static ObjectData const ObsidianSanctumGameObjects[] =
{
    { GO_TWILIGHT_PORTAL, DATA_TWILIGHT_PORTAL },
    { 0, 0 }
};

class instance_obsidian_sanctum : public InstanceMapScript
{
public:
    instance_obsidian_sanctum() : InstanceMapScript(OSScriptName, 615) { }

    struct instance_obsidian_sanctum_InstanceMapScript : public InstanceScript
    {
        instance_obsidian_sanctum_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(ObsidianSanctumCreatures, ObsidianSanctumGameObjects);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_VESPERON_CONTROLLER:
                    if (creature->GetSpawnId())
                    {
                        _platformControllerGUID = creature->GetGUID();
                        break;
                    }

                    if (TempSummon const* summon = creature->ToTempSummon())
                    {
                        for (auto& [owner, realm] : _realms)
                            if (summon->GetSummonerGUID() == GetGuidData(owner))
                                realm.first = creature->GetGUID();
                    }
                    break;
                case NPC_TWILIGHT_WHELP:
                    _drakeWhelpGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_LAVA_BLAZE:
                case NPC_SARTHARION_TWILIGHT_WHELP:
                    _encounterAddGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_ONYX_SANCTUM_GUARDIAN:
                case NPC_ONYX_BROOD_GENERAL:
                case NPC_ONYX_BLAZE_MISTRESS:
                case NPC_ONYX_FLIGHT_CAPTAIN:
                    _trashGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_FIRE_CYCLONE:
                    _fireCycloneGUIDs.insert(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);

            switch (creature->GetEntry())
            {
                case NPC_TENEBRON:
                    DespawnDrakeWhelps();
                    break;
                case NPC_TWILIGHT_WHELP:
                    _drakeWhelpGUIDs.erase(creature->GetGUID());
                    break;
                case NPC_LAVA_BLAZE:
                case NPC_SARTHARION_TWILIGHT_WHELP:
                    _encounterAddGUIDs.erase(creature->GetGUID());
                    break;
                case NPC_ONYX_SANCTUM_GUARDIAN:
                case NPC_ONYX_BROOD_GENERAL:
                case NPC_ONYX_BLAZE_MISTRESS:
                case NPC_ONYX_FLIGHT_CAPTAIN:
                    _trashGUIDs.erase(creature->GetGUID());
                    break;
                case NPC_FIRE_CYCLONE:
                    _fireCycloneGUIDs.erase(creature->GetGUID());
                    break;
                case NPC_VESPERON_CONTROLLER:
                case NPC_TENEBRON_EGG_CONTROLLER:
                {
                    if (creature->GetGUID() == _platformControllerGUID)
                        _platformControllerGUID.Clear();

                    auto itr = std::find_if(_realms.begin(), _realms.end(), [creature](std::pair<uint32 const, std::pair<ObjectGuid, bool>> const& realm)
                    {
                        return realm.second.first == creature->GetGUID();
                    });
                    if (itr != _realms.end())
                        ClearRealm(itr->first);
                    break;
                }
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_SARTHARION:
                    if (state == IN_PROGRESS)
                        _playerGUIDs.clear();
                    break;
                case DATA_TENEBRON:
                    if (state == DONE)
                        DespawnDrakeWhelps();
                    break;
                default:
                    break;
            }
            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_REALM_OPEN_SOLO:
                case DATA_REALM_OPEN_ENCOUNTER:
                {
                    std::pair<ObjectGuid, bool>& realm = _realms[data];
                    realm.second = type == DATA_REALM_OPEN_ENCOUNTER;
                    if (data != DATA_TENEBRON)
                        break;

                    realm.first = realm.second ? _platformControllerGUID : GetGuidData(DATA_EGG_CONTROLLER);
                    if (Creature* actor = instance->GetCreature(realm.first))
                        actor->AI()->SetData(type, data);
                    break;
                }
                case DATA_REALM_CLOSE_REQUEST:
                {
                    auto itr = _realms.find(data);
                    if (itr == _realms.end())
                        break;

                    if (Creature* actor = instance->GetCreature(itr->second.first))
                        actor->AI()->DoAction(ACTION_CLOSE_REALM);
                    else
                        ClearRealm(data);
                    break;
                }
                case DATA_REALM_CLOSED:
                    ClearRealm(data);
                    break;
                case DATA_ENGAGE_TRASH:
                    for (ObjectGuid const& guid : _trashGUIDs)
                    {
                        Creature* trash = instance->GetCreature(guid);
                        if (trash && trash->IsAlive() && !trash->IsEngaged())
                            trash->AI()->DoZoneInCombat();
                    }
                    break;
                case DATA_LAVA_STRIKE:
                {
                    uint32 const spellId = instance->Is25ManRaid() ? SPELL_CYCLONE_AURA_25 : SPELL_CYCLONE_AURA_10;
                    if (data == LAVA_STRIKE_ALL)
                    {
                        for (ObjectGuid const& guid : _fireCycloneGUIDs)
                            if (Creature* cyclone = instance->GetCreature(guid))
                                cyclone->CastSpell(cyclone, spellId, true);
                        break;
                    }

                    if (_fireCycloneGUIDs.empty())
                        break;

                    if (Creature* cyclone = instance->GetCreature(Trinity::Containers::SelectRandomContainerElement(_fireCycloneGUIDs)))
                        cyclone->CastSpell(cyclone, spellId, true);
                    break;
                }
                case DATA_DESPAWN_ENCOUNTER_ADDS:
                {
                    GuidUnorderedSet const adds = _encounterAddGUIDs;
                    for (ObjectGuid const& guid : adds)
                        if (Creature* add = instance->GetCreature(guid))
                            add->DespawnOrUnsummon();
                    break;
                }
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type != DATA_OPEN_REALMS && type != DATA_OPEN_SOLO_REALMS)
                return 0;

            uint32 realms = 0;
            for (auto const& [owner, realm] : _realms)
                if (type == DATA_OPEN_REALMS || !realm.second)
                    realms |= 1 << owner;
            return realms;
        }

        void SetGuidData(uint32 type, ObjectGuid guid) override
        {
            if (type == DATA_GONNA_GO_WHEN_THE_VOLCANO_BLOWS)
                _playerGUIDs.insert(guid);
        }

        bool CheckAchievementCriteriaMeet(uint32 criteriaId, Player const* player, Unit const* /* = nullptr */, uint32 /* = 0 */) override
        {
            switch (criteriaId)
            {
                case CRITERIA_VOLCANO_BLOWS_10:
                case CRITERIA_VOLCANO_BLOWS_25:
                    return _playerGUIDs.find(player->GetGUID()) == _playerGUIDs.end();
            }

            return false;
        }

    private:
        void ClearRealm(uint32 owner)
        {
            _realms.erase(owner);
            if (!_realms.empty())
                return;

            if (GameObject* portal = GetGameObject(DATA_TWILIGHT_PORTAL))
                portal->DespawnOrUnsummon();
        }

        void DespawnDrakeWhelps()
        {
            for (ObjectGuid const& guid : _drakeWhelpGUIDs)
                if (Creature* whelp = instance->GetCreature(guid))
                    whelp->DespawnOrUnsummon(1s);
        }

        GuidUnorderedSet _playerGUIDs;
        GuidUnorderedSet _drakeWhelpGUIDs;
        GuidUnorderedSet _encounterAddGUIDs;
        GuidUnorderedSet _trashGUIDs;
        GuidUnorderedSet _fireCycloneGUIDs;
        std::map<uint32 /*owner*/, std::pair<ObjectGuid /*actor*/, bool /*encounter*/>> _realms;
        ObjectGuid _platformControllerGUID;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_obsidian_sanctum_InstanceMapScript(map);
    }
};

void AddSC_instance_obsidian_sanctum()
{
    new instance_obsidian_sanctum();
}
