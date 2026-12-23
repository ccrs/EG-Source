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

#include "trial_of_the_crusader.h"
#include "AreaBoundary.h"
#include "Containers.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Weather.h"
#include <algorithm>
#include <array>
#include <numeric>

enum TrialOfTheCrusaderInstanceMisc
{
    WORLD_STATE_ATTEMPTS_COUNT = 4389,
    WORLD_STATE_ATTEMPTS_SHOW = 4390,

    CRITERIA_UPPER_BACK_PAIN_10 = 11779,
    CRITERIA_UPPER_BACK_PAIN_10_HEROIC = 11802,
    CRITERIA_UPPER_BACK_PAIN_25 = 11780,
    CRITERIA_UPPER_BACK_PAIN_25_HEROIC = 11801,
    CRITERIA_THREE_SIXTY_PAIN_SPIKE_10 = 11838,
    CRITERIA_THREE_SIXTY_PAIN_SPIKE_10_HEROIC = 11861,
    CRITERIA_THREE_SIXTY_PAIN_SPIKE_25 = 11839,
    CRITERIA_THREE_SIXTY_PAIN_SPIKE_25_HEROIC = 11862,
    CRITERIA_TRIBUTE_TO_SKILL_10 = 12344,
    CRITERIA_TRIBUTE_TO_SKILL_25 = 12338,
    CRITERIA_TRIBUTE_TO_MAD_SKILL_10 = 12347,
    CRITERIA_TRIBUTE_TO_MAD_SKILL_25 = 12341,
    CRITERIA_TRIBUTE_TO_INSANITY_10 = 12349,
    CRITERIA_TRIBUTE_TO_INSANITY_25 = 12343,
    CRITERIA_TRIBUTE_TO_IMMORTALITY_HORDE = 12358,
    CRITERIA_TRIBUTE_TO_IMMORTALITY_ALLIANCE = 12359,
    CRITERIA_REALM_FIRST_GRAND_CRUSADER = 12350,
    CRITERIA_TRIBUTE_TO_DEDICATED_INSANITY = 12360,
    CRITERIA_STATISTICS_FIRST = 12228,
    CRITERIA_STATISTICS_LAST = 12247,

    SAY_TIRION_WELCOME = 0,
    SAY_TIRION_GORMOK,
    SAY_TIRION_JORMUNGARS,
    SAY_TIRION_ICEHOWL,
    SAY_TIRION_BEASTS_DONE,
    SAY_TIRION_BEASTS_WIPE,
    SAY_TIRION_WILFRED,
    SAY_TIRION_KILL_JARAXXUS,
    SAY_TIRION_LAMENT,
    SAY_TIRION_CALM_DOWN,
    SAY_TIRION_CHAMPIONS,
    SAY_TIRION_ALLOW_COMBAT,
    SAY_TIRION_TRAGIC_VICTORY,
    SAY_TIRION_WORK_TOGETHER,
    SAY_TIRION_GAME_BEGIN,
    SAY_TIRION_UNITED,
    SAY_TIRION_ARTHAS,

    SAY_TIRION_OUTRO = 0,

    SAY_LEADER_BEASTS = 0,
    SAY_LEADER_JARAXXUS_DEFEATED,
    SAY_LEADER_DEMAND_JUSTICE,
    SAY_LEADER_CHAMPIONS_FIGHT,
    SAY_LEADER_CHAMPIONS_DEFEATED,
    SAY_LEADER_VALKYR_DEFEATED,
    SAY_LEADER_PLAYER_KILLED,

    SAY_WILFRED_INTRO = 0,
    SAY_WILFRED_OBLIVION,
    SAY_WILFRED_MASTER,
    SAY_WILFRED_DEAD,

    SAY_LICH_KING_VOICE_CHALLENGE = 4,
    SAY_LICH_KING_VOICE_SOULS,

    SAY_LICH_KING_EMPIRE = 0,

    SPELL_DEFEAT_FACTION_CHAMPIONS = 68184,
    SPELL_CHAMPIONS_KILLED_IN_MINUTE = 68620,
    SPELL_ARTHAS_PORTAL = 51807,
    SPELL_LK_FROST_NOVA = 68198,
    SPELL_CORPSE_TELEPORT = 69016,
    SPELL_DESTROY_FLOOR_KNOCKUP = 68193,

    SUMMON_GROUP_GORMOK = 1,
    SUMMON_GROUP_DREADSCALE = 2,
    SUMMON_GROUP_ACIDMAW = 3,
    SUMMON_GROUP_ICEHOWL = 4,
    SUMMON_GROUP_WILFRED = 5,
    SUMMON_GROUP_WILFRED_PORTAL = 6,
    SUMMON_GROUP_JARAXXUS = 7,
    SUMMON_GROUP_ALLIANCE_JUMP_TARGETS = 8,
    SUMMON_GROUP_HORDE_JUMP_TARGETS = 9,
    SUMMON_GROUP_VALKYR = 10,
    SUMMON_GROUP_ARTHAS_PORTAL = 11,
    SUMMON_GROUP_LICH_KING = 12,
    SUMMON_GROUP_BARRETT_BEASTS = 13,
    SUMMON_GROUP_BARRETT_BEASTS_HEROIC = 14,
    SUMMON_GROUP_BARRETT_JARAXXUS = 15,
    SUMMON_GROUP_BARRETT_CHAMPIONS = 16,
    SUMMON_GROUP_BARRETT_VALKYR = 17,
    SUMMON_GROUP_BARRETT_LICH_KING = 18,

    AREA_TRIAL_OF_THE_CRUSADER = 4722,

    NPC_JUMP_TARGET = 35376,
    NPC_HAROLD_WINSTON = 32172,
    NPC_ARCANIST_MILURIA = 35494,
    NPC_MAGISTRIX_VESARA = 35495,
    NPC_ARCANIST_ASARINA = 35573,
    NPC_MAGISTRIX_IRUVIA = 35574,
    NPC_VALIANT_LARADIA = 35577,
    NPC_VALIANT_BRESSIA = 35578,

    ITEM_DRAPE_OF_THE_SUNREAVERS = 48666,
    ITEM_SHAWL_OF_THE_DEVOUT_CRUSADER = 48667,
    ITEM_CLOAK_OF_SERRATED_BLADES = 48668,
    ITEM_CLOAK_OF_THE_TRIUMPHANT_COMBATANT = 48669,
    ITEM_CLOAK_OF_THE_UNFLINCHING_GUARDIAN = 48670,
    ITEM_DRAPE_OF_BITTER_INCANTATION = 48671,
    ITEM_SHAWL_OF_FERVENT_CRUSADER = 48672,
    ITEM_CLOAK_OF_THE_SILVER_COVENANT = 48673,
    ITEM_CLOAK_OF_THE_VICTORIOUS_COMBATANT = 48674,
    ITEM_CLOAK_OF_THE_UNMOVING_GUARDIAN = 48675,

    MAX_ATTEMPTS = 50,
    CHAMPIONS_POOL_SIZE = 14,
    CHAMPIONS_POOL_HEALERS = 4,
    CHAMPIONS_POOL_RANGED = 9,

    GROUP_WEB_DOOR = 1,
    GROUP_STAGE
};

static constexpr std::array<Difficulty, 4> StatisticsDifficulties =
{
    RAID_DIFFICULTY_10MAN_NORMAL,
    RAID_DIFFICULTY_10MAN_HEROIC,
    RAID_DIFFICULTY_25MAN_NORMAL,
    RAID_DIFFICULTY_25MAN_HEROIC
};

static constexpr std::array<uint32, 7> DedicatedInsanityVendors =
{
    NPC_HAROLD_WINSTON,
    NPC_ARCANIST_MILURIA,
    NPC_MAGISTRIX_VESARA,
    NPC_ARCANIST_ASARINA,
    NPC_MAGISTRIX_IRUVIA,
    NPC_VALIANT_LARADIA,
    NPC_VALIANT_BRESSIA
};

static constexpr std::array<uint32, 10> DedicatedInsanityCloaks =
{
    ITEM_DRAPE_OF_THE_SUNREAVERS,
    ITEM_SHAWL_OF_THE_DEVOUT_CRUSADER,
    ITEM_CLOAK_OF_SERRATED_BLADES,
    ITEM_CLOAK_OF_THE_TRIUMPHANT_COMBATANT,
    ITEM_CLOAK_OF_THE_UNFLINCHING_GUARDIAN,
    ITEM_DRAPE_OF_BITTER_INCANTATION,
    ITEM_SHAWL_OF_FERVENT_CRUSADER,
    ITEM_CLOAK_OF_THE_SILVER_COVENANT,
    ITEM_CLOAK_OF_THE_VICTORIOUS_COMBATANT,
    ITEM_CLOAK_OF_THE_UNMOVING_GUARDIAN
};

static constexpr std::array<uint32, CHAMPIONS_POOL_SIZE> AllianceChampions =
{
    NPC_ALLIANCE_SHAMAN_RESTORATION,
    NPC_ALLIANCE_PALADIN_HOLY,
    NPC_ALLIANCE_DRUID_RESTORATION,
    NPC_ALLIANCE_PRIEST_DISCIPLINE,
    NPC_ALLIANCE_ROGUE,
    NPC_ALLIANCE_DEATH_KNIGHT,
    NPC_ALLIANCE_WARRIOR,
    NPC_ALLIANCE_PALADIN_RETRIBUTION,
    NPC_ALLIANCE_SHAMAN_ENHANCEMENT,
    NPC_ALLIANCE_WARLOCK,
    NPC_ALLIANCE_DRUID_BALANCE,
    NPC_ALLIANCE_HUNTER,
    NPC_ALLIANCE_PRIEST_SHADOW,
    NPC_ALLIANCE_MAGE
};

static constexpr std::array<uint32, CHAMPIONS_POOL_SIZE> HordeChampions =
{
    NPC_HORDE_SHAMAN_RESTORATION,
    NPC_HORDE_PALADIN_HOLY,
    NPC_HORDE_DRUID_RESTORATION,
    NPC_HORDE_PRIEST_DISCIPLINE,
    NPC_HORDE_ROGUE,
    NPC_HORDE_DEATH_KNIGHT,
    NPC_HORDE_WARRIOR,
    NPC_HORDE_PALADIN_RETRIBUTION,
    NPC_HORDE_SHAMAN_ENHANCEMENT,
    NPC_HORDE_WARLOCK,
    NPC_HORDE_DRUID_BALANCE,
    NPC_HORDE_HUNTER,
    NPC_HORDE_PRIEST_SHADOW,
    NPC_HORDE_MAGE
};

static std::array<Position, 10> const AllianceStandPositions =
{
    {
        { 615.65f, 108.37f, 418.32f, 2.618f },
        { 622.36f, 111.69f, 419.79f, 2.705f },
        { 619.10f, 101.33f, 421.62f, 2.548f },
        { 618.14f, 105.38f, 419.79f, 2.601f },
        { 622.96f, 107.00f, 421.62f, 2.653f },
        { 621.26f, 117.73f, 418.32f, 2.793f },
        { 628.16f, 117.37f, 421.61f, 2.810f },
        { 629.01f, 124.17f, 421.63f, 2.915f },
        { 622.18f, 123.81f, 418.32f, 2.880f },
        { 615.32f, 95.75f, 421.62f, 2.461f }
    }
};

static std::array<Position, 10> const HordeStandPositions =
{
    {
        { 501.77f, 121.96f, 419.78f, 0.297f },
        { 508.24f, 98.04f, 421.55f, 0.646f },
        { 497.34f, 124.77f, 421.60f, 0.244f },
        { 510.07f, 111.78f, 418.32f, 0.489f },
        { 510.21f, 103.79f, 419.79f, 0.593f },
        { 505.69f, 124.59f, 418.32f, 0.279f },
        { 500.81f, 108.56f, 421.53f, 0.471f },
        { 500.81f, 108.56f, 421.53f, 0.471f },
        { 511.05f, 94.81f, 421.57f, 0.716f },
        { 504.71f, 112.71f, 419.80f, 0.436f }
    }
};

static Position const ColiseumBoundaryCenterPosition(563.26f, 139.6f);
static Position const AnubarakCavernCenterPosition(746.0f, 135.0f);

static BossBoundaryData const TrialOfTheCrusaderBoundaries =
{
    { DATA_NORTHREND_BEASTS, new CircleBoundary(ColiseumBoundaryCenterPosition, 75.0) },
    { DATA_JARAXXUS, new CircleBoundary(ColiseumBoundaryCenterPosition, 75.0) },
    { DATA_FACTION_CRUSADERS, new CircleBoundary(ColiseumBoundaryCenterPosition, 75.0) },
    { DATA_TWIN_VALKIRIES, new CircleBoundary(ColiseumBoundaryCenterPosition, 75.0) },
    { DATA_ANUBARAK, new EllipseBoundary(AnubarakCavernCenterPosition, 100.0, 75.0) }
};

static ObjectData const TrialOfTheCrusaderCreatures[] =
{
    { NPC_GORMOK, DATA_GORMOK_THE_IMPALER },
    { NPC_ACIDMAW, DATA_ACIDMAW },
    { NPC_DREADSCALE, DATA_DREADSCALE },
    { NPC_ICEHOWL, DATA_ICEHOWL },
    { NPC_BEASTS_COMBAT_STALKER, DATA_BEASTS_COMBAT_STALKER },
    { NPC_FURIOUS_CHARGE_STALKER, DATA_FURIOUS_CHARGE },
    { NPC_BEASTS_CONTROLLER, DATA_BEASTS_CONTROLLER },
    { NPC_MOBILE_BURROW_TARGET, DATA_MOBILE_BURROW_TARGET },
    { NPC_SESSILE_BURROW_TARGET, DATA_SESSILE_BURROW_TARGET },
    { NPC_JARAXXUS, DATA_JARAXXUS },
    { NPC_CHAMPIONS_CONTROLLER, DATA_FACTION_CRUSADERS },
    { NPC_FJOLA_LIGHTBANE, DATA_FJOLA_LIGHTBANE },
    { NPC_EYDIS_DARKBANE, DATA_EYDIS_DARKBANE },
    { NPC_ANUBARAK, DATA_ANUBARAK },
    { NPC_TIRION_FORDRING, DATA_FORDRING },
    { NPC_TIRION_FORDRING_ANUBARAK, DATA_FORDRING_ANUBARAK },
    { NPC_VARIAN, DATA_VARIAN },
    { NPC_GARROSH, DATA_GARROSH },
    { NPC_FIZZLEBANG, DATA_FIZZLEBANG },
    { NPC_LICH_KING_VOICE, DATA_LICH_KING_VOICE },
    { NPC_LICH_KING, DATA_LICH_KING },
    { NPC_ARTHAS_PORTAL, DATA_ARTHAS_PORTAL },
    { 0, 0 }
};

static ObjectData const TrialOfTheCrusaderGameObjects[] =
{
    { GO_CRUSADERS_CACHE_10, DATA_CRUSADERS_CHEST },
    { GO_CRUSADERS_CACHE_25, DATA_CRUSADERS_CHEST },
    { GO_CRUSADERS_CACHE_10_H, DATA_CRUSADERS_CHEST },
    { GO_CRUSADERS_CACHE_25_H, DATA_CRUSADERS_CHEST },
    { GO_ARGENT_COLISEUM_FLOOR, DATA_COLISEUM_FLOOR },
    { GO_MAIN_GATE_DOOR, DATA_MAIN_GATE },
    { GO_EAST_PORTCULLIS, DATA_EAST_PORTCULLIS },
    { GO_WEB_DOOR, DATA_WEB_DOOR },
    { GO_TRIBUTE_CHEST_10H_25, DATA_TRIBUTE_CHEST_1 },
    { GO_TRIBUTE_CHEST_10H_45, DATA_TRIBUTE_CHEST_2 },
    { GO_TRIBUTE_CHEST_10H_50, DATA_TRIBUTE_CHEST_3 },
    { GO_TRIBUTE_CHEST_10H_99, DATA_TRIBUTE_CHEST_4 },
    { GO_TRIBUTE_CHEST_25H_25, DATA_TRIBUTE_CHEST_1 },
    { GO_TRIBUTE_CHEST_25H_45, DATA_TRIBUTE_CHEST_2 },
    { GO_TRIBUTE_CHEST_25H_50, DATA_TRIBUTE_CHEST_3 },
    { GO_TRIBUTE_CHEST_25H_99, DATA_TRIBUTE_CHEST_4 },
    { 0, 0 }
};

static DoorData const TrialOfTheCrusaderDoors[] =
{
    { GO_EAST_PORTCULLIS, DATA_NORTHREND_BEASTS, DOOR_TYPE_ROOM },
    { GO_EAST_PORTCULLIS, DATA_JARAXXUS, DOOR_TYPE_ROOM },
    { GO_EAST_PORTCULLIS, DATA_FACTION_CRUSADERS, DOOR_TYPE_ROOM },
    { GO_EAST_PORTCULLIS, DATA_TWIN_VALKIRIES, DOOR_TYPE_ROOM },
    { 0, 0, DOOR_TYPE_ROOM }
};

class instance_trial_of_the_crusader : public InstanceMapScript
{
    public:
        instance_trial_of_the_crusader() : InstanceMapScript(ToCrScriptName, 649) { }

        struct instance_trial_of_the_crusader_InstanceMapScript : public InstanceScript
        {
            instance_trial_of_the_crusader_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _team(map->GetTeamInInstance()), _attemptsLeft(MAX_ATTEMPTS), _championMask(0), _beastsStage(BEASTS_STAGE_GORMOK), _tributeToImmortality(true), _tributeToDedicatedInsanity(true), _anubarakIntro(false), _portcullisHeld(false)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadBossBoundaries(TrialOfTheCrusaderBoundaries);
                LoadObjectData(TrialOfTheCrusaderCreatures, TrialOfTheCrusaderGameObjects);
                LoadDoorData(TrialOfTheCrusaderDoors);
                RollChampions(0, CHAMPIONS_POOL_HEALERS, map->Is25ManRaid() ? 3 : 2);
                RollChampions(CHAMPIONS_POOL_HEALERS, CHAMPIONS_POOL_RANGED, map->Is25ManRaid() ? 4 : 2);
                RollChampions(CHAMPIONS_POOL_RANGED, CHAMPIONS_POOL_SIZE, map->Is25ManRaid() ? 3 : 2);

                _scheduler.Schedule(5s, [this](TaskContext context)
                {
                    context.Repeat();
                    for (MapReference const& ref : instance->GetPlayers())
                    {
                        Player const* player = ref.GetSource();
                        if (player && player->IsAlive() && !player->IsGameMaster())
                            return;
                    }

                    for (uint32 const type : { DATA_NORTHREND_BEASTS, DATA_FACTION_CRUSADERS, DATA_TWIN_VALKIRIES })
                        if (GetBossState(type) == IN_PROGRESS)
                            SetBossState(type, FAIL);
                });

                if (map->GetSpawnMode() == RAID_DIFFICULTY_10MAN_HEROIC)
                {
                    _scheduler.Schedule(10s, [this](TaskContext context)
                    {
                        context.Repeat();
                        if (!_tributeToDedicatedInsanity || !IsEncounterInProgress())
                            return;

                        for (MapReference const& ref : instance->GetPlayers())
                        {
                            Player const* player = ref.GetSource();
                            if (!player || player->IsGameMaster() || !player->IsInCombat())
                                continue;

                            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
                            {
                                Item const* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
                                if (!item || item->GetTemplate()->ItemLevel < 245 || std::find(DedicatedInsanityCloaks.begin(), DedicatedInsanityCloaks.end(), item->GetEntry()) != DedicatedInsanityCloaks.end())
                                    continue;

                                bool allowed = item->GetTemplate()->ItemLevel == 245;
                                if (allowed && item->GetTemplate()->Bonding != BIND_WHEN_EQUIPED && !item->GetTemplate()->HasFlag(ITEM_FLAG_HEROIC_TOOLTIP))
                                {
                                    allowed = std::any_of(DedicatedInsanityVendors.begin(), DedicatedInsanityVendors.end(), [item](uint32 vendorEntry)
                                    {
                                        VendorItemData const* vendorItems = sObjectMgr->GetNpcVendorItemList(vendorEntry);
                                        return vendorItems && std::any_of(vendorItems->m_items.begin(), vendorItems->m_items.end(), [item](VendorItem const& vendorItem)
                                        {
                                            return vendorItem.item == item->GetEntry();
                                        });
                                    });
                                }

                                if (!allowed)
                                {
                                    _tributeToDedicatedInsanity = false;
                                    SaveToDB();
                                    return;
                                }
                            }
                        }
                    });
                }
            }

            void OnPlayerEnter(Player* player) override
            {
                player->SendUpdateWorldState(WORLD_STATE_ATTEMPTS_SHOW, instance->IsHeroic() ? 1 : 0);
                if (instance->IsHeroic())
                    player->SendUpdateWorldState(WORLD_STATE_ATTEMPTS_COUNT, _attemptsLeft);

                if (GetBossState(DATA_TWIN_VALKIRIES) == DONE)
                    player->CastSpell(player, SPELL_CLEAR_VALKYR_ESSENCE, true);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                InstanceScript::OnCreatureCreate(creature);
                switch (creature->GetEntry())
                {
                    case NPC_GORMOK:
                    case NPC_SNOBOLD_VASSAL:
                    case NPC_FIRE_BOMB:
                    case NPC_DREADSCALE:
                    case NPC_ACIDMAW:
                    case NPC_SLIME_POOL:
                    case NPC_ICEHOWL:
                    case NPC_FURIOUS_CHARGE_STALKER:
                    case NPC_BEASTS_COMBAT_STALKER:
                    case NPC_BEASTS_TAPLIST:
                        _northrendBeastGUIDs.insert(creature->GetGUID());
                        break;
                    case NPC_LEGION_FLAME:
                    case NPC_INFERNAL_VOLCANO:
                    case NPC_FELFLAME_INFERNAL:
                    case NPC_NETHER_PORTAL:
                        _jaraxxusGUIDs.insert(creature->GetGUID());
                        break;
                    case NPC_MISTRESS_OF_PAIN:
                        _mistressGUIDs.insert(creature->GetGUID());
                        _jaraxxusGUIDs.insert(creature->GetGUID());
                        break;
                    case NPC_CONCENTRATED_DARKNESS:
                    case NPC_CONCENTRATED_LIGHT:
                        _bulletGUIDs.insert(creature->GetGUID());
                        break;
                    case NPC_JUMP_TARGET:
                        _jumpTargetGUIDs.push_back(creature->GetGUID());
                        break;
                    case NPC_ZHAAGRYM:
                    case NPC_CAT:
                        _championSummonGUIDs.push_back(creature->GetGUID());
                        break;
                    case NPC_TIRION_FORDRING:
                        _scheduler.Schedule(1s, [this](TaskContext context)
                        {
                            if (IsEncounterInProgress())
                                return;

                            context.CancelGroup(GROUP_STAGE);
                            for (ObjectGuid const& guid : GuidVector(_summonGUIDs))
                                if (Creature* summon = instance->GetCreature(guid))
                                    summon->DespawnOrUnsummon();

                            if (GetBossState(DATA_LICH_KING) == SPECIAL)
                                SetBossState(DATA_LICH_KING, NOT_STARTED);
                            HandleGameObject(GetGuidData(DATA_MAIN_GATE), false);
                            SummonAnnouncer();
                        });
                        break;
                    default:
                        break;
                }

                if (creature->GetEntry() == NPC_SNOBOLD_VASSAL)
                    _snoboldGUIDs.insert(creature->GetGUID());
                if (creature->IsSummon() && creature->ToTempSummon()->GetSummonerGUID().IsEmpty())
                    _summonGUIDs.push_back(creature->GetGUID());
            }

            void OnCreatureRemove(Creature* creature) override
            {
                InstanceScript::OnCreatureRemove(creature);
                _northrendBeastGUIDs.erase(creature->GetGUID());
                _snoboldGUIDs.erase(creature->GetGUID());
                _mistressGUIDs.erase(creature->GetGUID());
                _jaraxxusGUIDs.erase(creature->GetGUID());
                _bulletGUIDs.erase(creature->GetGUID());
                for (GuidVector* guids : { &_summonGUIDs, &_jumpTargetGUIDs, &_championGUIDs, &_championSummonGUIDs })
                    guids->erase(std::remove(guids->begin(), guids->end(), creature->GetGUID()), guids->end());
            }

            uint32 GetCreatureEntry(ObjectGuid::LowType /*guidLow*/, CreatureData const* data) override
            {
                if (data->id == NPC_ANUBARAK && instance->IsHeroic() && !_attemptsLeft)
                    return 0;

                return data->id;
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                InstanceScript::OnGameObjectCreate(go);
                if (go->GetEntry() == GO_ARGENT_COLISEUM_FLOOR && GetBossState(DATA_LICH_KING) == DONE)
                {
                    _scheduler.Schedule(1s, [this](TaskContext /*context*/)
                    {
                        if (GameObject* floor = GetGameObject(DATA_COLISEUM_FLOOR))
                            floor->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED, nullptr, true);
                    });
                }
            }

            void UpdateDoorState(GameObject* door) override
            {
                if (door->GetEntry() != GO_EAST_PORTCULLIS || !_portcullisHeld)
                    InstanceScript::UpdateDoorState(door);
            }

            void OnUnitDeath(Unit* unit) override
            {
                Player const* player = unit->ToPlayer();
                if (player && !player->IsGameMaster() && _tributeToImmortality && IsEncounterInProgress())
                {
                    _tributeToImmortality = false;
                    SaveToDB();
                }

                if (std::find(_championGUIDs.begin(), _championGUIDs.end(), unit->GetGUID()) != _championGUIDs.end())
                {
                    if (!_firstChampionDeath)
                        _firstChampionDeath = GameTime::Now();

                    if (GetAliveCreatureCount(_championGUIDs))
                        return;

                    if (Creature* controller = GetCreature(DATA_FACTION_CRUSADERS))
                    {
                        if (GameTime::Now() - *_firstChampionDeath <= 1min)
                            controller->CastSpell(controller, SPELL_CHAMPIONS_KILLED_IN_MINUTE, true);
                        controller->CastSpell(controller, SPELL_DEFEAT_FACTION_CHAMPIONS, true);
                    }
                    SetBossState(DATA_FACTION_CRUSADERS, DONE);
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (GetBossState(type) == IN_PROGRESS && ((type == DATA_NORTHREND_BEASTS && state == DONE) || (type == DATA_FACTION_CRUSADERS && state == FAIL)))
                {
                    _portcullisHeld = true;
                    _scheduler.Schedule(type == DATA_NORTHREND_BEASTS ? 2s : 5s, [this](TaskContext /*context*/)
                    {
                        _portcullisHeld = false;
                        if (GameObject* portcullis = GetGameObject(DATA_EAST_PORTCULLIS))
                            UpdateDoorState(portcullis);
                    });
                }

                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (state == FAIL)
                    _scheduler.CancelGroup(GROUP_STAGE);

                switch (type)
                {
                    case DATA_NORTHREND_BEASTS:
                        if (state == FAIL || state == DONE)
                        {
                            if (Creature* controller = GetCreature(DATA_BEASTS_CONTROLLER))
                                controller->RemoveAurasDueToSpell(SPELL_APPLY_VEHICLE_PERIODIC);

                            GuidSet const beastGUIDs = _northrendBeastGUIDs;
                            for (ObjectGuid const& guid : beastGUIDs)
                                if (Creature* creature = instance->GetCreature(guid))
                                    if (state == FAIL || creature->IsAlive())
                                        creature->DespawnOrUnsummon();

                            if (state == FAIL)
                            {
                                HandleGameObject(GetGuidData(DATA_MAIN_GATE), false);
                                CreatureTalk(DATA_FORDRING, SAY_TIRION_BEASTS_WIPE);
                                ScheduleTalkState(DATA_FORDRING, 0ms, 9500ms);
                                ScheduleAnnouncer(13s);
                            }
                            else
                            {
                                instance->PermBindAllPlayers();
                                CreatureTalk(DATA_FORDRING, SAY_TIRION_BEASTS_DONE);
                                ScheduleTalkState(DATA_FORDRING, 0ms, 5s);
                                _scheduler.Schedule(2s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureEmote(DATA_FORDRING, EMOTE_ONESHOT_EXCLAMATION);
                                });
                                ScheduleAnnouncer(6s);
                            }
                        }
                        break;
                    case DATA_JARAXXUS:
                        if (state == FAIL)
                        {
                            GuidSet const jaraxxusGUIDs = _jaraxxusGUIDs;
                            for (ObjectGuid const& guid : jaraxxusGUIDs)
                                if (Creature* creature = instance->GetCreature(guid))
                                    creature->DespawnOrUnsummon();

                            if (Creature* jaraxxus = GetCreature(DATA_JARAXXUS))
                                jaraxxus->DespawnOrUnsummon();

                            ScheduleAnnouncer(30s);
                        }
                        else if (state == DONE)
                        {
                            _scheduler.Schedule(7s, GROUP_STAGE, [this](TaskContext /*context*/)
                            {
                                CreatureTalk(DATA_FORDRING, SAY_TIRION_LAMENT);
                                ScheduleTalkState(DATA_FORDRING, 0ms, 14s);
                            })
                            .Schedule(21s, GROUP_STAGE, [this](TaskContext /*context*/)
                            {
                                CreatureTalk(DATA_GARROSH, SAY_LEADER_JARAXXUS_DEFEATED);
                                ScheduleEmote(DATA_GARROSH, EMOTE_ONESHOT_POINT_NO_SHEATHE, 3s);
                                ScheduleEmote(DATA_GARROSH, EMOTE_ONESHOT_EXCLAMATION, 6s);
                            })
                            .Schedule(31s, GROUP_STAGE, [this](TaskContext /*context*/)
                            {
                                CreatureTalk(DATA_VARIAN, SAY_LEADER_JARAXXUS_DEFEATED);
                                ScheduleEmote(DATA_VARIAN, EMOTE_ONESHOT_EXCLAMATION, 5s);
                            })
                            .Schedule(40s, GROUP_STAGE, [this](TaskContext /*context*/)
                            {
                                CreatureTalk(DATA_FORDRING, SAY_TIRION_CALM_DOWN);
                                ScheduleTalkState(DATA_FORDRING, 5s, 13s);
                                ScheduleEmote(DATA_FORDRING, EMOTE_ONESHOT_EXCLAMATION, 2s);
                                ScheduleEmote(DATA_FORDRING, EMOTE_ONESHOT_EXCLAMATION, 13s);
                            });
                            ScheduleAnnouncer(58s);
                        }
                        break;
                    case DATA_FACTION_CRUSADERS:
                        if (state == IN_PROGRESS)
                        {
                            for (GuidVector const& guids : { _championGUIDs, _championSummonGUIDs })
                            {
                                for (ObjectGuid const& guid : guids)
                                    if (Creature* creature = instance->GetCreature(guid))
                                        creature->AI()->DoZoneInCombat();
                            }
                        }
                        else if (state == FAIL || state == DONE)
                        {
                            if (Creature* controller = GetCreature(DATA_FACTION_CRUSADERS))
                                controller->CastSpell(controller, SPELL_DAZE_IMMUNITY_CANCEL, true);

                            for (GuidVector const& guids : { _championGUIDs, _championSummonGUIDs })
                            {
                                for (ObjectGuid const& guid : guids)
                                    if (Creature* creature = instance->GetCreature(guid))
                                        if (state == FAIL || creature->IsAlive())
                                            creature->DespawnOrUnsummon();
                            }

                            if (state == FAIL)
                                ScheduleAnnouncer(5s);
                            else
                            {
                                DoRespawnGameObject(GetGuidData(DATA_CRUSADERS_CHEST), 7_days);
                                _scheduler.Schedule(2s, [this](TaskContext /*context*/)
                                {
                                    if (GameObject* cache = GetGameObject(DATA_CRUSADERS_CHEST))
                                        cache->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                                });
                                CreatureTalk(_team == ALLIANCE ? DATA_VARIAN : DATA_GARROSH, SAY_LEADER_CHAMPIONS_DEFEATED);
                                _scheduler.Schedule(6s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(DATA_FORDRING, SAY_TIRION_TRAGIC_VICTORY);
                                    ScheduleTalkState(DATA_FORDRING, 0ms, 22s);
                                });
                                ScheduleAnnouncer(30s);
                            }
                        }
                        break;
                    case DATA_TWIN_VALKIRIES:
                        if (state == FAIL || state == DONE)
                        {
                            GuidSet const bulletGUIDs = _bulletGUIDs;
                            for (ObjectGuid const& guid : bulletGUIDs)
                                if (Creature* bullet = instance->GetCreature(guid))
                                    bullet->DespawnOrUnsummon();

                            for (ObjectGuid const& guid : GuidVector(_summonGUIDs))
                                if (Creature* summon = instance->GetCreature(guid))
                                    if (summon->GetEntry() == NPC_LIGHT_ESSENCE || summon->GetEntry() == NPC_DARK_ESSENCE)
                                        summon->DespawnOrUnsummon();

                            if (state == FAIL)
                            {
                                if (Creature* fjola = GetCreature(DATA_FJOLA_LIGHTBANE))
                                {
                                    fjola->CastSpell(fjola, SPELL_CLEAR_VALKYR_ESSENCE, true);
                                    fjola->CastSpell(fjola, SPELL_CLEAR_VALKYR_TOUCH, true);
                                    fjola->DespawnOrUnsummon();
                                }
                                if (Creature* eydis = GetCreature(DATA_EYDIS_DARKBANE))
                                    eydis->DespawnOrUnsummon();

                                HandleGameObject(GetGuidData(DATA_MAIN_GATE), false);
                                ScheduleAnnouncer(6s);
                            }
                            else
                            {
                                _scheduler.Schedule(5s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(_team == ALLIANCE ? DATA_VARIAN : DATA_GARROSH, SAY_LEADER_VALKYR_DEFEATED);
                                });
                                ScheduleAnnouncer(4s);
                            }
                        }
                        break;
                    case DATA_ANUBARAK:
                    {
                        _scheduler.CancelGroup(GROUP_WEB_DOOR);
                        Seconds doorDelay = 14s;
                        if (state == IN_PROGRESS)
                            doorDelay = 12s;
                        else if (state == DONE)
                            doorDelay = 10s;

                        _scheduler.Schedule(doorDelay, GROUP_WEB_DOOR, [this, state](TaskContext /*context*/)
                        {
                            HandleGameObject(GetGuidData(DATA_WEB_DOOR), state != IN_PROGRESS);
                        });

                        if (state == DONE)
                        {
                            _scheduler.Schedule(1s, [this](TaskContext /*context*/)
                            {
                                CreatureTalk(DATA_FORDRING_ANUBARAK, SAY_TIRION_OUTRO);
                            });

                            if (instance->IsHeroic())
                            {
                                uint32 tributeChest = DATA_TRIBUTE_CHEST_1;
                                if (_attemptsLeft == MAX_ATTEMPTS)
                                    tributeChest = DATA_TRIBUTE_CHEST_4;
                                else if (_attemptsLeft >= 45)
                                    tributeChest = DATA_TRIBUTE_CHEST_3;
                                else if (_attemptsLeft >= 25)
                                    tributeChest = DATA_TRIBUTE_CHEST_2;

                                DoRespawnGameObject(GetGuidData(tributeChest), 7_days);
                            }
                        }
                        break;
                    }
                    default:
                        break;
                }

                if (state == FAIL && instance->IsHeroic() && _attemptsLeft)
                {
                    --_attemptsLeft;
                    DoUpdateWorldState(WORLD_STATE_ATTEMPTS_COUNT, _attemptsLeft);
                    if (!_attemptsLeft)
                        if (Creature* anubarak = GetCreature(DATA_ANUBARAK))
                            anubarak->AI()->DoAction(ACTION_ANUBARAK_DESPAWN);
                    SaveToDB();
                }
                return true;
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_TEAM:
                        return _team;
                    case DATA_ALIVE_BULLETS:
                        return GetAliveCreatureCount(_bulletGUIDs);
                    case DATA_ANUBARAK_INTRO:
                        return _anubarakIntro;
                    default:
                        return 0;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                if (type < DATA_CHAMPION)
                    return InstanceScript::GetGuidData(type);

                std::size_t const index = type - DATA_CHAMPION;
                if (index < _championGUIDs.size())
                    return _championGUIDs[index];
                if (index < _championGUIDs.size() + _championSummonGUIDs.size())
                    return _championSummonGUIDs[index - _championGUIDs.size()];

                return ObjectGuid::Empty;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_ANNOUNCER_GOSSIP:
                    {
                        bool const retry = data != 0;
                        bool const alliance = _team == ALLIANCE;
                        switch (GetNextEncounter())
                        {
                            case DATA_NORTHREND_BEASTS:
                            {
                                Seconds const announceDelay = retry ? 0s : 24s;
                                if (!retry)
                                {
                                    CreatureTalk(DATA_FORDRING, SAY_TIRION_WELCOME);
                                    ScheduleTalkState(DATA_FORDRING, 0ms, 20500ms);
                                    _scheduler.Schedule(announceDelay + (alliance ? 11s : 12s), GROUP_STAGE, [this, alliance](TaskContext /*context*/)
                                    {
                                        CreatureTalk(alliance ? DATA_VARIAN : DATA_GARROSH, SAY_LEADER_BEASTS);
                                    });
                                }

                                _scheduler.Schedule(announceDelay, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(DATA_FORDRING, SAY_TIRION_GORMOK);
                                    ScheduleTalkState(DATA_FORDRING, 0ms, 9s);
                                })
                                .Schedule(announceDelay + 6s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureEmote(DATA_FORDRING, EMOTE_ONESHOT_EXCLAMATION);
                                })
                                .Schedule(announceDelay + (retry ? 10s : 12s), GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    _beastsStage = BEASTS_STAGE_GORMOK;
                                    HandleGameObject(GetGuidData(DATA_MAIN_GATE), true);
                                    instance->SummonCreatureGroup(SUMMON_GROUP_GORMOK);
                                });
                                break;
                            }
                            case DATA_JARAXXUS:
                                if (retry)
                                {
                                    if (Creature* jaraxxus = GetCreature(DATA_JARAXXUS))
                                        jaraxxus->AI()->DoAction(ACTION_JARAXXUS_ENGAGE);
                                    break;
                                }

                                _scheduler.Schedule(1s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(DATA_FORDRING, SAY_TIRION_WILFRED);
                                    ScheduleTalkState(DATA_FORDRING, 0ms, 6500ms);
                                })
                                .Schedule(7s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    HandleGameObject(GetGuidData(DATA_MAIN_GATE), true);
                                    instance->SummonCreatureGroup(SUMMON_GROUP_WILFRED);
                                })
                                .Schedule(31800ms, GROUP_STAGE, [this](TaskContext context)
                                {
                                    HandleGameObject(GetGuidData(DATA_MAIN_GATE), false);
                                    CreatureTalk(DATA_FIZZLEBANG, SAY_WILFRED_INTRO);
                                    context.Schedule(2s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureEmoteState(DATA_FIZZLEBANG, EMOTE_STATE_TALK);
                                    })
                                    .Schedule(10s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureEmoteState(DATA_FIZZLEBANG, EMOTE_ONESHOT_NONE);
                                    })
                                    .Schedule(11s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        instance->SummonCreatureGroup(SUMMON_GROUP_WILFRED_PORTAL);
                                        CreatureTalk(DATA_FIZZLEBANG, SAY_WILFRED_OBLIVION);
                                        if (Creature* wilfred = GetCreature(DATA_FIZZLEBANG))
                                            wilfred->CastSpell(wilfred, SPELL_OPEN_PORTAL);
                                    })
                                    .Schedule(22s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        instance->SummonCreatureGroup(SUMMON_GROUP_JARAXXUS);
                                        CreatureTalk(DATA_FIZZLEBANG, SAY_WILFRED_MASTER);
                                    })
                                    .Schedule(24s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureEmoteState(DATA_FIZZLEBANG, EMOTE_STATE_TALK);
                                    })
                                    .Schedule(26s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        Creature* wilfred = GetCreature(DATA_FIZZLEBANG);
                                        Creature* jaraxxus = GetCreature(DATA_JARAXXUS);
                                        if (wilfred && jaraxxus)
                                            wilfred->SetTarget(jaraxxus->GetGUID());
                                    })
                                    .Schedule(31s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureEmoteState(DATA_FIZZLEBANG, EMOTE_ONESHOT_NONE);
                                    })
                                    .Schedule(32s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureEmote(DATA_FIZZLEBANG, EMOTE_ONESHOT_POINT_NO_SHEATHE);
                                    })
                                    .Schedule(41s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureTalk(DATA_FIZZLEBANG, SAY_WILFRED_DEAD);
                                    })
                                    .Schedule(47s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureTalk(DATA_FORDRING, SAY_TIRION_KILL_JARAXXUS);
                                    })
                                    .Schedule(49s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureEmote(DATA_FORDRING, EMOTE_ONESHOT_TALK_NO_SHEATHE);
                                    });
                                });
                                break;
                            case DATA_FACTION_CRUSADERS:
                            {
                                Seconds const allowDelay = alliance ? 22s : 26s;
                                Seconds const fightDelay = retry ? 3s : allowDelay + 6s;
                                if (!retry)
                                {
                                    CreatureTalk(DATA_FORDRING, SAY_TIRION_CHAMPIONS);
                                    ScheduleTalkState(DATA_FORDRING, 0ms, 9s);
                                    _scheduler.Schedule(9s, GROUP_STAGE, [this, alliance](TaskContext /*context*/)
                                    {
                                        CreatureTalk(alliance ? DATA_GARROSH : DATA_VARIAN, SAY_LEADER_DEMAND_JUSTICE);
                                        if (!alliance)
                                        {
                                            ScheduleEmote(DATA_VARIAN, EMOTE_ONESHOT_TALK, 3s);
                                            ScheduleEmote(DATA_VARIAN, EMOTE_ONESHOT_EXCLAMATION, 6s);
                                            ScheduleEmote(DATA_VARIAN, EMOTE_ONESHOT_TALK, 8500ms);
                                            ScheduleEmote(DATA_VARIAN, EMOTE_ONESHOT_EXCLAMATION, 12500ms);
                                        }
                                    })
                                    .Schedule(allowDelay, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        CreatureTalk(DATA_FORDRING, SAY_TIRION_ALLOW_COMBAT);
                                        ScheduleEmote(DATA_FORDRING, EMOTE_ONESHOT_EXCLAMATION, 2s);
                                    });
                                    if (Creature* controller = GetCreature(DATA_FACTION_CRUSADERS))
                                        controller->CastSpell(controller, SPELL_DAZE_IMMUNITY, true);
                                }

                                _championGUIDs.clear();
                                _firstChampionDeath.reset();
                                if (_jumpTargetGUIDs.empty())
                                    instance->SummonCreatureGroup(alliance ? SUMMON_GROUP_HORDE_JUMP_TARGETS : SUMMON_GROUP_ALLIANCE_JUMP_TARGETS);

                                std::array<uint32, CHAMPIONS_POOL_SIZE> const& entries = alliance ? HordeChampions : AllianceChampions;
                                std::array<Position, 10> const& positions = alliance ? HordeStandPositions : AllianceStandPositions;
                                for (std::size_t i = 0; i < entries.size(); ++i)
                                {
                                    if (!(_championMask & (1 << i)))
                                        continue;

                                    std::size_t const slot = _championGUIDs.size();
                                    if (TempSummon* champion = instance->SummonCreature(entries[i], positions[slot]))
                                    {
                                        champion->SetCorpseDelay(10, true);
                                        champion->AI()->SetGUID(_jumpTargetGUIDs[slot], DATA_JUMP_TARGET);
                                        _championGUIDs.push_back(champion->GetGUID());
                                    }
                                }

                                _scheduler.Schedule(retry || alliance ? 2s : 4s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    HandleGameObject(GetGuidData(DATA_EAST_PORTCULLIS), false);
                                })
                                .Schedule(fightDelay, GROUP_STAGE, [this, alliance](TaskContext /*context*/)
                                {
                                    CreatureTalk(alliance ? DATA_GARROSH : DATA_VARIAN, SAY_LEADER_CHAMPIONS_FIGHT);
                                    if (!alliance)
                                        ScheduleEmote(DATA_VARIAN, EMOTE_ONESHOT_EXCLAMATION, 3500ms);
                                })
                                .Schedule(fightDelay + 1s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    if (Creature* controller = GetCreature(DATA_FACTION_CRUSADERS))
                                        controller->CastSpell(controller, SPELL_DAZE_IMMUNITY, true);
                                    for (ObjectGuid const& guid : _championGUIDs)
                                        if (Creature* champion = instance->GetCreature(guid))
                                            champion->AI()->DoAction(ACTION_CHAMPION_LEAP);
                                });
                                break;
                            }
                            case DATA_TWIN_VALKIRIES:
                                CreatureTalk(DATA_FORDRING, retry ? SAY_TIRION_GAME_BEGIN : SAY_TIRION_WORK_TOGETHER);
                                if (!retry)
                                {
                                    ScheduleTalkState(DATA_FORDRING, 500ms, 13s);
                                    ScheduleEmote(DATA_FORDRING, EMOTE_ONESHOT_EXCLAMATION, 13s);
                                }
                                _scheduler.Schedule(retry ? 5s : 17s, GROUP_STAGE, [this](TaskContext context)
                                {
                                    instance->SummonCreatureGroup(SUMMON_GROUP_VALKYR);
                                    context.Schedule(3s, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        HandleGameObject(GetGuidData(DATA_MAIN_GATE), true);
                                    })
                                    .Schedule(12100ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                    {
                                        HandleGameObject(GetGuidData(DATA_MAIN_GATE), false);
                                    });
                                });
                                break;
                            case DATA_LICH_KING:
                                SetBossState(DATA_LICH_KING, SPECIAL);
                                CreatureTalk(DATA_FORDRING, SAY_TIRION_UNITED);
                                ScheduleTalkState(DATA_FORDRING, 2500ms, 18s);
                                instance->SetZoneWeather(AREA_TRIAL_OF_THE_CRUSADER, WEATHER_STATE_LIGHT_SNOW, 0.5f);
                                _scheduler.Schedule(19s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(DATA_LICH_KING_VOICE, SAY_LICH_KING_VOICE_CHALLENGE);
                                    instance->SummonCreatureGroup(SUMMON_GROUP_ARTHAS_PORTAL);
                                })
                                .Schedule(21s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    instance->SetZoneWeather(AREA_TRIAL_OF_THE_CRUSADER, WEATHER_STATE_MEDIUM_SNOW, 0.75f);
                                })
                                .Schedule(22s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    if (Creature* portal = GetCreature(DATA_ARTHAS_PORTAL))
                                        portal->CastSpell(portal, SPELL_ARTHAS_PORTAL, true);
                                })
                                .Schedule(24s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    instance->SummonCreatureGroup(SUMMON_GROUP_LICH_KING);
                                })
                                .Schedule(26s, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(DATA_FORDRING, SAY_TIRION_ARTHAS);
                                    ScheduleTalkState(DATA_FORDRING, 2700ms, 7500ms);
                                })
                                .Schedule(34500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(DATA_LICH_KING, SAY_LICH_KING_EMPIRE);
                                })
                                .Schedule(38500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureEmoteState(DATA_LICH_KING, EMOTE_STATE_TALK);
                                })
                                .Schedule(41500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    instance->SetZoneWeather(AREA_TRIAL_OF_THE_CRUSADER, WEATHER_STATE_FOG, 0.0f);
                                })
                                .Schedule(48500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureEmote(DATA_LICH_KING, EMOTE_ONESHOT_EXCLAMATION);
                                })
                                .Schedule(51500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureEmote(DATA_LICH_KING, EMOTE_ONESHOT_KNEEL);
                                })
                                .Schedule(52500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    if (Creature* lichKing = GetCreature(DATA_LICH_KING))
                                    {
                                        lichKing->CastSpell(lichKing, SPELL_LK_FROST_NOVA, true);
                                        lichKing->CastSpell(lichKing, SPELL_CORPSE_TELEPORT, true);
                                        lichKing->DespawnOrUnsummon();
                                    }
                                    if (Creature* portal = GetCreature(DATA_ARTHAS_PORTAL))
                                        portal->DespawnOrUnsummon();
                                })
                                .Schedule(53500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    if (Creature* voice = GetCreature(DATA_LICH_KING_VOICE))
                                        voice->CastSpell(voice, SPELL_DESTROY_FLOOR_KNOCKUP, true);
                                    if (GameObject* floor = GetGameObject(DATA_COLISEUM_FLOOR))
                                        floor->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED, nullptr, true);
                                    SetBossState(DATA_LICH_KING, DONE);
                                })
                                .Schedule(54500ms, GROUP_STAGE, [this](TaskContext /*context*/)
                                {
                                    CreatureTalk(DATA_LICH_KING_VOICE, SAY_LICH_KING_VOICE_SOULS);
                                });
                                break;
                            default:
                                break;
                        }
                        break;
                    }
                    case DATA_BEASTS_STAGE:
                    {
                        if (data <= _beastsStage)
                            break;

                        _beastsStage = data;
                        bool const icehowl = data == BEASTS_STAGE_ICEHOWL;
                        CreatureTalk(DATA_FORDRING, icehowl ? SAY_TIRION_ICEHOWL : SAY_TIRION_JORMUNGARS);
                        ScheduleTalkState(DATA_FORDRING, 0ms, 9s);
                        HandleGameObject(GetGuidData(DATA_MAIN_GATE), true);
                        instance->SummonCreatureGroup(icehowl ? SUMMON_GROUP_ICEHOWL : SUMMON_GROUP_DREADSCALE);
                        _scheduler.Schedule(icehowl ? 6s : 7s, GROUP_STAGE, [this](TaskContext /*context*/)
                        {
                            CreatureEmote(DATA_FORDRING, EMOTE_ONESHOT_EXCLAMATION);
                        });
                        break;
                    }
                    case DATA_BEAST_ENGAGED:
                        HandleGameObject(GetGuidData(DATA_MAIN_GATE), false);
                        break;
                    case DATA_SUMMON_ACIDMAW:
                        instance->SummonCreatureGroup(SUMMON_GROUP_ACIDMAW);
                        break;
                    case DATA_CHAMPION_KILLED_PLAYER:
                        if (GameTime::Now() >= _nextLeaderTaunt)
                        {
                            _nextLeaderTaunt = GameTime::Now() + 5s;
                            CreatureTalk(_team == ALLIANCE ? DATA_GARROSH : DATA_VARIAN, SAY_LEADER_PLAYER_KILLED);
                        }
                        break;
                    default:
                        break;
                }
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                switch (type)
                {
                    case DATA_CHAMPION_SUMMON:
                        _championSummonGUIDs.push_back(data);
                        break;
                    case DATA_ANUBARAK_INTRO:
                        if (_anubarakIntro)
                            break;

                        _anubarakIntro = true;
                        if (Creature* anubarak = GetCreature(DATA_ANUBARAK))
                            if (GetBossState(DATA_ANUBARAK) == NOT_STARTED)
                                anubarak->AI()->SetGUID(data, DATA_ANUBARAK_INTRO);
                        break;
                    default:
                        break;
                }
            }

            void Update(uint32 diff) override
            {
                _scheduler.Update(diff);
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << _attemptsLeft << ' ' << uint32(_tributeToImmortality) << ' ' << _team << ' ' << _championMask << ' ' << uint32(_tributeToDedicatedInsanity);
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                uint32 tributeToImmortality = 0;
                uint32 team = 0;
                uint32 championMask = 0;
                uint32 tributeToDedicatedInsanity = 1;
                data >> _attemptsLeft >> tributeToImmortality >> team >> championMask >> tributeToDedicatedInsanity;
                _tributeToDedicatedInsanity = tributeToDedicatedInsanity != 0;
                _tributeToImmortality = tributeToImmortality != 0;
                if (team == ALLIANCE || team == HORDE)
                    _team = team;
                if (championMask)
                    _championMask = championMask;
            }

            bool CheckAchievementCriteriaMeet(uint32 criteriaId, Player const* /*source*/, Unit const* /*target*/, uint32 /*miscvalue1*/) override
            {
                if (criteriaId >= CRITERIA_STATISTICS_FIRST && criteriaId <= CRITERIA_STATISTICS_LAST)
                    return instance->GetSpawnMode() == StatisticsDifficulties[(criteriaId - CRITERIA_STATISTICS_FIRST) % StatisticsDifficulties.size()];

                switch (criteriaId)
                {
                    case CRITERIA_UPPER_BACK_PAIN_10:
                    case CRITERIA_UPPER_BACK_PAIN_10_HEROIC:
                        return GetAliveCreatureCount(_snoboldGUIDs) >= 2;
                    case CRITERIA_UPPER_BACK_PAIN_25:
                    case CRITERIA_UPPER_BACK_PAIN_25_HEROIC:
                        return GetAliveCreatureCount(_snoboldGUIDs) >= 4;
                    case CRITERIA_THREE_SIXTY_PAIN_SPIKE_10:
                    case CRITERIA_THREE_SIXTY_PAIN_SPIKE_10_HEROIC:
                    case CRITERIA_THREE_SIXTY_PAIN_SPIKE_25:
                    case CRITERIA_THREE_SIXTY_PAIN_SPIKE_25_HEROIC:
                        return GetAliveCreatureCount(_mistressGUIDs) >= 2;
                    case CRITERIA_TRIBUTE_TO_SKILL_10:
                    case CRITERIA_TRIBUTE_TO_SKILL_25:
                        return _attemptsLeft >= 25;
                    case CRITERIA_TRIBUTE_TO_MAD_SKILL_10:
                    case CRITERIA_TRIBUTE_TO_MAD_SKILL_25:
                        return _attemptsLeft >= 45;
                    case CRITERIA_TRIBUTE_TO_INSANITY_10:
                    case CRITERIA_TRIBUTE_TO_INSANITY_25:
                    case CRITERIA_REALM_FIRST_GRAND_CRUSADER:
                        return _attemptsLeft == MAX_ATTEMPTS;
                    case CRITERIA_TRIBUTE_TO_IMMORTALITY_HORDE:
                    case CRITERIA_TRIBUTE_TO_IMMORTALITY_ALLIANCE:
                        return _attemptsLeft == MAX_ATTEMPTS && _tributeToImmortality;
                    case CRITERIA_TRIBUTE_TO_DEDICATED_INSANITY:
                        return _attemptsLeft == MAX_ATTEMPTS && _tributeToDedicatedInsanity;
                    default:
                        return false;
                }
            }

            private:
                void RollChampions(uint32 first, uint32 last, std::size_t count)
                {
                    std::vector<uint32> champions(last - first);
                    std::iota(champions.begin(), champions.end(), first);
                    Trinity::Containers::RandomResize(champions, count);
                    for (uint32 champion : champions)
                        _championMask |= 1 << champion;
                }

                uint32 GetNextEncounter() const
                {
                    uint32 type = DATA_NORTHREND_BEASTS;
                    while (type < EncounterCount && GetBossState(type) == DONE)
                        ++type;
                    return type;
                }

                void SummonAnnouncer()
                {
                    if (IsEncounterInProgress() || (instance->IsHeroic() && !_attemptsLeft))
                        return;

                    switch (GetNextEncounter())
                    {
                        case DATA_NORTHREND_BEASTS:
                            instance->SummonCreatureGroup(instance->IsHeroic() ? SUMMON_GROUP_BARRETT_BEASTS_HEROIC : SUMMON_GROUP_BARRETT_BEASTS);
                            break;
                        case DATA_JARAXXUS:
                            instance->SummonCreatureGroup(SUMMON_GROUP_BARRETT_JARAXXUS);
                            if (GetBossState(DATA_JARAXXUS) == FAIL)
                                instance->SummonCreatureGroup(SUMMON_GROUP_JARAXXUS);
                            break;
                        case DATA_FACTION_CRUSADERS:
                            instance->SummonCreatureGroup(SUMMON_GROUP_BARRETT_CHAMPIONS);
                            break;
                        case DATA_TWIN_VALKIRIES:
                            instance->SummonCreatureGroup(SUMMON_GROUP_BARRETT_VALKYR);
                            break;
                        case DATA_LICH_KING:
                            instance->SummonCreatureGroup(SUMMON_GROUP_BARRETT_LICH_KING);
                            break;
                        default:
                            break;
                    }
                }

                void ScheduleAnnouncer(Seconds delay)
                {
                    _scheduler.Schedule(delay, GROUP_STAGE, [this](TaskContext /*context*/)
                    {
                        SummonAnnouncer();
                    });
                }

                void CreatureTalk(uint32 type, uint8 text)
                {
                    if (Creature* creature = GetCreature(type))
                        creature->AI()->Talk(text);
                }

                void CreatureEmote(uint32 type, Emote emote)
                {
                    if (Creature* creature = GetCreature(type))
                        creature->HandleEmoteCommand(emote);
                }

                void CreatureEmoteState(uint32 type, Emote emote)
                {
                    if (Creature* creature = GetCreature(type))
                        creature->SetEmoteState(emote);
                }

                void ScheduleTalkState(uint32 type, Milliseconds start, Milliseconds end)
                {
                    _scheduler.Schedule(start, [this, type](TaskContext /*context*/)
                    {
                        CreatureEmoteState(type, EMOTE_STATE_TALK);
                    })
                    .Schedule(end, [this, type](TaskContext /*context*/)
                    {
                        CreatureEmoteState(type, EMOTE_ONESHOT_NONE);
                    });
                }

                void ScheduleEmote(uint32 type, Emote emote, Milliseconds delay)
                {
                    _scheduler.Schedule(delay, [this, type, emote](TaskContext /*context*/)
                    {
                        CreatureEmote(type, emote);
                    });
                }

                template <typename Guids>
                uint32 GetAliveCreatureCount(Guids const& guids) const
                {
                    return std::count_if(guids.begin(), guids.end(), [this](ObjectGuid const& guid)
                    {
                        Creature const* creature = instance->GetCreature(guid);
                        return creature && creature->IsAlive();
                    });
                }

                TaskScheduler _scheduler;
                GuidSet _northrendBeastGUIDs;
                GuidSet _snoboldGUIDs;
                GuidSet _mistressGUIDs;
                GuidSet _jaraxxusGUIDs;
                GuidSet _bulletGUIDs;
                GuidVector _summonGUIDs;
                GuidVector _jumpTargetGUIDs;
                GuidVector _championGUIDs;
                GuidVector _championSummonGUIDs;
                Optional<TimePoint> _firstChampionDeath;
                TimePoint _nextLeaderTaunt;
                uint32 _team;
                uint32 _attemptsLeft;
                uint32 _championMask;
                uint32 _beastsStage;
                bool _tributeToImmortality;
                bool _tributeToDedicatedInsanity;
                bool _anubarakIntro;
                bool _portcullisHeld;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_trial_of_the_crusader_InstanceMapScript(map);
        }
};

void AddSC_instance_trial_of_the_crusader()
{
    new instance_trial_of_the_crusader();
}
