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
        instance_obsidian_sanctum_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _realmOwner(0)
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
                        _platformControllerGUID = creature->GetGUID();
                    else
                        _realmActorGUID = creature->GetGUID();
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
                    if (creature->GetGUID() == _platformControllerGUID)
                        _platformControllerGUID.Clear();
                    if (creature->GetGUID() == _realmActorGUID)
                        ClearRealm();
                    break;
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
                    _realmOwner = data;
                    if (data != DATA_TENEBRON)
                        break;
                    _realmActorGUID = GetGuidData(DATA_EGG_CONTROLLER);
                    if (Creature* actor = GetCreature(DATA_EGG_CONTROLLER))
                        actor->AI()->DoAction(ACTION_OPEN_REALM);
                    break;
                case DATA_REALM_OPEN_ENCOUNTER:
                    _realmOwner = data;
                    _realmActorGUID = _platformControllerGUID;
                    if (Creature* actor = instance->GetCreature(_platformControllerGUID))
                        actor->AI()->DoAction(ACTION_OPEN_REALM);
                    break;
                case DATA_REALM_CLOSE_REQUEST:
                    if (!_realmOwner || data != _realmOwner)
                        break;
                    if (Creature* actor = instance->GetCreature(_realmActorGUID))
                        actor->AI()->DoAction(ACTION_CLOSE_REALM);
                    else
                        ClearRealm();
                    break;
                case DATA_REALM_CLOSED:
                    if (data == _realmOwner)
                        ClearRealm();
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
            if (type == DATA_REALM_OWNER)
                return _realmOwner;
            return 0;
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
        void ClearRealm()
        {
            if (GameObject* portal = GetGameObject(DATA_TWILIGHT_PORTAL))
                portal->DespawnOrUnsummon();
            _realmOwner = 0;
            _realmActorGUID.Clear();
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
        ObjectGuid _platformControllerGUID;
        ObjectGuid _realmActorGUID;
        uint32 _realmOwner;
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
