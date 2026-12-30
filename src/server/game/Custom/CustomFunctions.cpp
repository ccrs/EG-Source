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

#include "CustomFunctions.h"
#include "AuctionHouseBotSeller.h"
#include "BattlegroundMgr.h"
#include "BattlegroundPackets.h"
#include "BattlegroundQueue.h"
#include "InstanceSaveMgr.h"
#include "InstanceScript.h"
#include "BattlefieldMgr.h"
#include "CellImpl.h"
#include "Channel.h"
#include "ChannelPackets.h"
#include "CharacterCache.h"
#include "Chat.h"
#include "ChatPackets.h"
#include "CombatLogPackets.h"
#include "CombatPackets.h"
#include "Containers.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "GameEventMgr.h"
#include "GameObject.h"
#include "GameTime.h"
#include "GenericMovementGenerator.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Group.h"
#include "GroupMgr.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "Language.h"
#include "Map.h"
#include "MapInstanced.h"
#include "MapManager.h"
#include "MotionMaster.h"
#include "MovementInfo.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "Log.h"
#include "Object.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "ObjectMgr.h"
#include "Optional.h"
#include "OutdoorPvPMgr.h"
#include "PartyPackets.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerTaxi.h"
#include "Realm.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "SmartAI.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
#include "SpellInfo.h"
#include "SpellPackets.h"
#include "StringConvert.h"
#include "TemporarySummon.h"
#include "TradeData.h"
#include "Trainer.h"
#include "Transmogrification.h"
#include "Transport.h"
#include "Unit.h"
#include "UpdateData.h"
#include "Util.h"
#include "Vehicle.h"
#include "VehicleDefines.h"
#include "World.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <G3D/Vector3.h>
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    bool BoostedDayActive = false;

    enum RealmFirstAchievements
    {
        ACHIEV_REALM_FIRST_LEVEL_80_DEATH_KNIGHT = 461
    };
    std::set<uint32> RealmFirstRetiredOrigins;

    constexpr std::array<uint32, 9> AccountSharedScriptedMountIds =
    {
        58983, // spell_big_blizzard_bear
        71342, // spell_big_love_rocket
        74856, // spell_blazing_hippogryph
        75614, // spell_celestial_steed
        48025, // spell_headless_horseman_mount
        72286, // spell_invincible
        47977, // spell_magic_broom
        54729, // spell_winged_steed_of_the_ebon_blade
        75973, // spell_x53_touring_rocket
    };

    constexpr std::array<uint32, 34> AutoLearnExcludedSpellIds =
    {
        1710, // Summon Felsteed
        3561, // Teleport: Stormwind
        3562, // Teleport: Ironforge
        3563, // Teleport: Undercity
        3565, // Teleport: Darnassus
        3566, // Teleport: Thunder Bluff
        3567, // Teleport: Orgrimmar
        10059, // Portal: Stormwind
        11416, // Portal: Ironforge
        11417, // Portal: Orgrimmar
        11418, // Portal: Undercity
        11419, // Portal: Darnassus
        11420, // Portal: Thunder Bluff
        13820, // Summon Warhorse
        23161, // Dreadsteed
        23214, // Charger
        32266, // Portal: Exodar
        32267, // Portal: Silvermoon
        32271, // Teleport: Exodar
        32272, // Teleport: Silvermoon
        33690, // Teleport: Shattrath
        33691, // Portal: Shattrath
        33950, // Flight Form
        34767, // Summon Charger
        34768, // Summon Warhorse
        35715, // Teleport: Shattrath
        35717, // Portal: Shattrath
        40120, // Swift Flight Form
        49358, // Teleport: Stonard
        49359, // Teleport: Theramore
        49360, // Portal: Theramore
        49361, // Portal: Stonard
        53140, // Teleport: Dalaran
        53142, // Portal: Dalaran
    };

    constexpr std::array<uint32, 23> AutoLearnQuestSpellIds =
    {
        71, // Defensive Stance
        355, // Taunt
        691, // Summon Felhunter
        697, // Summon Voidwalker
        712, // Summon Succubus
        883, // Call Pet
        982, // Revive Pet
        1122, // Inferno
        1515, // Tame Beast
        2458, // Berserker Stance
        2641, // Dismiss Pet
        3599, // Searing Totem
        5394, // Healing Stream Totem
        5487, // Bear Form
        6795, // Growl
        6807, // Maul
        6991, // Feed Pet
        7328, // Redemption
        7386, // Sunder Armor
        8071, // Stoneskin Totem
        8946, // Cure Poison
        18540, // Ritual of Doom
        18960, // Teleport: Moonglade
    };

    constexpr std::array<std::pair<uint8 /*level*/, uint32 /*item*/>, 4> AutoLearnShamanTotemItems =
    {
        {
            { 4, 5175 }, // Earth Totem
            { 10, 5176 }, // Fire Totem
            { 20, 5177 }, // Water Totem
            { 30, 5178 } // Air Totem
        }
    };
}

void EG::SendHardcoreDeathMessage(Player const* player)
{
    if (!player->GetSession())
        return;

    ChatHandler handler(player->GetSession());
    if (!player->CanAbandonHardcore())
    {
        handler.SendSysMessage("|cffff0000You died in Hardcore mode. This death is permanent.|r");
        return;
    }

    handler.PSendSysMessage("|cffff0000You fell in Hardcore mode at level %u.|r Because you got past level %u you may abandon this run and return to regular play instead of staying dead.", uint32(player->GetLevel()), uint32(EG::HARDCORE_ABANDON_MIN_LEVEL));
    handler.SendSysMessage("To abandon Hardcore, type: |cffffffff.settings hardcore|r");
}

bool EG::IsBoostedDay()
{
    return BoostedDayActive;
}

void EG::SetBoostedDay(bool active)
{
    BoostedDayActive = active;
}

void EG::LearnClassSpells(Player* player)
{
    uint32 learnedCount = 0;
    for (uint32 spellId : AutoLearnQuestSpellIds)
    {
        if (player->HasSpell(spellId) || player->GetLevel() < sSpellMgr->AssertSpellInfo(spellId)->BaseLevel || !player->IsSpellFitByClassAndRace(spellId))
            continue;

        player->LearnSpell(spellId, false);
        ++learnedCount;
    }

    if (player->GetClass() == CLASS_SHAMAN)
        for (auto const& [level, itemId] : AutoLearnShamanTotemItems)
            if (player->GetLevel() >= level && !player->HasItemCount(itemId, 1, true) && !player->HasItemTotemCategory(sObjectMgr->GetItemTemplate(itemId)->GetTotemCategory()))
                player->AddItem(itemId, 1);

    bool hadNew = false;
    do
    {
        hadNew = false;
        for (Trainer::Trainer const* trainer : sObjectMgr->GetClassTrainers(player->GetClass()))
        {
            for (Trainer::Spell const& trainerSpell : trainer->GetSpells())
            {
                if (!trainer->CanTeachSpell(player, &trainerSpell) || std::ranges::find(AutoLearnExcludedSpellIds, trainerSpell.SpellId) != AutoLearnExcludedSpellIds.end())
                    continue;

                if (trainerSpell.IsCastable())
                    player->CastSpell(player, trainerSpell.SpellId, true);
                else
                    player->LearnSpell(trainerSpell.SpellId, false);

                if (trainer->CanTeachSpell(player, &trainerSpell))
                    continue;

                ++learnedCount;
                hadNew = true;
            }
        }
    }
    while (hadNew);

    if (learnedCount)
        ChatHandler(player->GetSession()).PSendSysMessage(LANG_AUTO_LEARN_SPELLS_LEARNED, learnedCount);
}

void EG::LoadRealmFirstRetiredOrigins(std::string const& originRealmIds)
{
    RealmFirstRetiredOrigins.clear();

    for (std::string_view token : Trinity::Tokenize(originRealmIds, ',', false))
        if (Optional<uint32> originRealmId = Trinity::StringTo<uint32>(token))
            if (*originRealmId)
                RealmFirstRetiredOrigins.insert(*originRealmId);
}

bool EG::IsRealmFirstRetiredOrigin(uint32 originRealmId)
{
    return originRealmId && RealmFirstRetiredOrigins.find(originRealmId) != RealmFirstRetiredOrigins.end();
}

std::set<uint32> const& EG::GetRealmFirstRetiredOrigins()
{
    return RealmFirstRetiredOrigins;
}

bool EG::CanEarnRealmFirst(Player const* player, AchievementEntry const* achievement)
{
    if (achievement->Flags != ACHIEVEMENT_FLAG_REALM_FIRST_REACH)
        return true;

    if (player->GetClass() == CLASS_DEATH_KNIGHT)
        return false;

    if (IsRealmFirstRetiredOrigin(player->GetOriginRealmId()))
        return false;

    if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_REALM_FIRST_BLOCK, CustomFlags::CUSTOM_FLAG_REALM_FIRST_BLOCKED))
        return false;

    if (player->GetCustomFlags(CustomFlagsIndex::CUSTOM_XPRATE_FLAGS) > CustomFlags::CUSTOM_FLAG_NONE)
        return false;

    if (player->GetCustomFlags(CustomFlagsIndex::CUSTOM_AUTO_LEARN) > CustomFlags::CUSTOM_FLAG_NONE)
        return false;

    return true;
}

void EG::ConvertTradeItems(Item* items[], TradeData* trade, Player const* receiver)
{
    for (uint8 i = 0; i < TRADE_SLOT_TRADED_COUNT; ++i)
    {
        if (!items[i])
            continue;

        trade->SetOriginalItemEntry(TradeSlots(i), items[i]->GetEntry());
        if (items[i]->IsBOPTradeable())
            items[i]->SetEntry(GetFactionItemId(items[i]->GetEntry(), receiver));
    }
}

uint32 EG::GetFactionItemId(uint32 itemId, Player const* player)
{
    ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
    if (!itemTemplate)
        return itemId;

    if (itemTemplate->HasFlag(ITEM_FLAG2_FACTION_ALLIANCE) && player->GetTeam() != ALLIANCE)
    {
        if (uint32 const* hordeItemId = Trinity::Containers::MapGetValuePtr(sObjectMgr->FactionChangeItems, itemId))
            return *hordeItemId;
    }
    else if (itemTemplate->HasFlag(ITEM_FLAG2_FACTION_HORDE) && player->GetTeam() != HORDE)
    {
        for (auto const& [allianceItemId, hordeItemId] : sObjectMgr->FactionChangeItems)
            if (hordeItemId == itemId)
                return allianceItemId;
    }

    return itemId;
}

void EG::RestoreTradeItems(Item* items[], TradeData const* trade)
{
    for (uint8 i = 0; i < TRADE_SLOT_TRADED_COUNT; ++i)
        if (items[i])
            items[i]->SetEntry(trade->GetOriginalItemEntry(TradeSlots(i)));
}

bool EG::MostHPMissingFriendlyUnitInRangeSearcher::operator()(Unit* unit)
{
    if (_includeSelf && _source == unit && unit->GetHealthPct() < _hp)
    {
        _hp = unit->GetHealthPct();
        return true;
    }

    if (((_playerOnly && unit->IsPlayer()) || !_playerOnly)
        && unit->IsAlive()
        && !unit->IsCritter()
        && ((_source->IsInCombat() && unit->IsInCombat()) || (!_source->IsInCombat()))
        && _source->IsValidAssistTarget(unit)
        && _source->IsWithinDistInMap(unit, _range)
        && _source->IsWithinLOSInMap(unit)
        && unit->GetHealthPct() < _hp
    )
    {
        _hp = unit->GetHealthPct();
        return true;
    }

    return false;
}

bool EG::AnyFriendlyUnitInObjectRangeCheck::operator()(Unit const* unit) const
{
    if (_options.Alive && !unit->IsAlive())
        return false;

    if (_options.MaxHealthPct && unit->GetHealthPct() > *_options.MaxHealthPct)
        return false;

    if (_options.IncludeSelf && _source == unit)
        return true;

    if (unit->IsCritter())
        return false;

    if (!_options.ExcludedEntries.empty() && _options.ExcludedEntries.contains(unit->GetEntry()))
        return false;

    if (((_options.PlayerOnly && unit->IsPlayer()) || !_options.PlayerOnly)
        && (!_source->IsUnit() || (_source->ToUnit()->IsInCombat() && unit->IsInCombat()) || (!_source->ToUnit()->IsInCombat()))
        && _source->IsValidAssistTarget(unit)
        && _source->IsWithinDistInMap(unit, _options.Range)
        && _source->IsWithinLOSInMap(unit)
    )
        return true;

    return false;
}

EG::SetRaceMasqueradeSetting::SetRaceMasqueradeSetting(Player* owner, Races selectedRace) : _owner(owner), _selectedRace(selectedRace)
{
}

bool EG::SetRaceMasqueradeSetting::Execute(uint64, uint32)
{
    if (!_owner->IsInWorld())
    {
        _owner->m_Events.AddEvent(this, _owner->m_Events.CalculateTime(100ms));
        return false;
    }

    _owner->SetMasqueradeRace(_selectedRace);
    return true;
}

EG::CleanRaceMasquerade::CleanRaceMasquerade(Player* owner) : _owner(owner)
{
}

bool EG::CleanRaceMasquerade::Execute(uint64, uint32)
{
    if (_owner->CleanMasqueradeRaceValue())
        return true;

    _owner->m_Events.AddEvent(this, _owner->m_Events.CalculateTime(100ms));
    return false;
}

void EG::WorldObjectViewerCollector::Visit(GridRefManager<Creature>& creatures)
{
    for (GridReference<Creature> const& ref : creatures)
        if (ref.GetSource() != _removedObject)
            for (Player* player : ref.GetSource()->GetSharedVisionList())
                _viewers.push_back(player);
}

void EG::WorldObjectViewerCollector::Visit(GridRefManager<DynamicObject>& dynamicObjects)
{
    for (GridReference<DynamicObject> const& ref : dynamicObjects)
        if (Unit* caster = ref.GetSource()->GetCaster())
            if (Player* player = caster->ToPlayer(); player && player->m_seer == ref.GetSource())
                _viewers.push_back(player);
}

void EG::WorldObjectViewerCollector::Visit(GridRefManager<Player>& players)
{
    for (GridReference<Player> const& ref : players)
    {
        if (ref.GetSource() == _removedObject)
            continue;

        _viewers.push_back(ref.GetSource());

        for (Player* player : ref.GetSource()->GetSharedVisionList())
            _viewers.push_back(player);
    }
}

void Aura::AddGenerator(ObjectGuid generatorGuid)
{
    if (std::find(_generatorGuids.begin(), _generatorGuids.end(), generatorGuid) == _generatorGuids.end())
        _generatorGuids.push_back(generatorGuid);
}

bool Aura::UpdateGenerators()
{
    Trinity::Containers::EraseIf(_generatorGuids, [this](ObjectGuid const& generatorGuid)
    {
        GameObject* generator = GetOwner()->GetMap()->GetGameObject(generatorGuid);
        return !generator || !generator->IsWithinDistInMap(GetOwner(), float(generator->GetGOInfo()->auraGenerator.radius));
    });

    return !_generatorGuids.empty();
}

float Creature::GetMinSwimDepth(bool swimming) const
{
    float const startDepth = std::max(CREATURE_SURFACE_SWIM_DEPTH, GetCollisionHeight() * CREATURE_SWIM_START_DEPTH_FACTOR);
    return swimming ? startDepth * CREATURE_SWIM_STOP_DEPTH_RATIO : startDepth;
}

void Creature::ProcessDelayedLOSEntries()
{
    if (_LOSQueue.empty() || !IsAlive() || HasUnitState(UNIT_STATE_SIGHTLESS) || !IsAIEnabled())
    {
        _LOSQueue = {};
        _uniqueLOSEntries.clear();
        _moveInLOSLockStatus = LOS_LOCK_NONE;
        return;
    }

    _moveInLOSLockStatus = LOS_LOCK_PROCESSING;
    for (auto itr = _LOSQueue.begin(); itr != _LOSQueue.end();)
    {
        if (Unit* current = ObjectAccessor::GetUnit(*this, *itr))
        {
            if (Creature* currentCreature = current->ToCreature())
                if (currentCreature->GetLOSLockStatus() == LOS_LOCK_SPAWN)
                {
                    ++itr;
                    continue;
                }

            if (current->IsAlive() && !current->IsInFlight() && CanSeeOrDetect(current, false, true))
                AI()->MoveInLineOfSight(current);
        }
        _uniqueLOSEntries.erase(*itr);
        itr = _LOSQueue.erase(itr);
    }

    _moveInLOSLockStatus = LOS_LOCK_NONE;
}

void Creature::InsertLOSEntry(ObjectGuid guid)
{
    if (!_uniqueLOSEntries.contains(guid))
    {
        _uniqueLOSEntries.insert(guid);
        _LOSQueue.push_back(guid);
    }
}

bool Creature::IsInSwimmableWater() const
{
    if (!IsInWater())
        return false;

    Optional<float> const liquidLevel = GetLiquidLevel();
    float const floorZ = GetStaticFloorZ();
    if (!liquidLevel || floorZ <= INVALID_HEIGHT)
        return true;

    return *liquidLevel - floorZ >= GetMinSwimDepth(IsSwimming());
}

void Creature::LoadCreaturesAddonAuras()
{
    CreatureAddon const* creatureAddon = GetCreatureAddon();
    if (!creatureAddon || creatureAddon->auras.empty())
        return;

    for (std::vector<uint32>::const_iterator itr = creatureAddon->auras.begin(); itr != creatureAddon->auras.end(); ++itr)
    {
        SpellInfo const* AdditionalSpellInfo = sSpellMgr->GetSpellInfo(*itr);
        if (!AdditionalSpellInfo)
        {
            TC_LOG_ERROR("sql.sql", "Creature {} has wrong spell {} defined in `auras` field.", GetGUID().ToString(), *itr);
            continue;
        }

        // skip already applied aura
        if (HasAura(*itr))
            continue;

        AddAura(*itr, this);
        TC_LOG_DEBUG("entities.unit", "Spell: {} added to creature {}", *itr, GetGUID().ToString());
    }
}

EG::HolidayRule const* GameEventMgr::GetHolidayRule(uint32 holidayId) const
{
    auto itr = _holidayRules.find(holidayId);
    return itr != _holidayRules.end() ? &itr->second : nullptr;
}

void GameEventMgr::LoadHolidayRules()
{
    uint32 oldMSTime = getMSTime();

    _holidayRules.clear();

    //                                               0        1         2      3    4        5          6          7            8
    QueryResult result = WorldDatabase.Query("SELECT holiday, ruleType, month, day, weekday, dayOffset, startHour, startMinute, occurrence FROM game_event_holiday_rule WHERE enabled = 1");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 holiday scheduling rules. DB table `game_event_holiday_rule` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        EG::HolidayRule rule;
        rule.HolidayId = fields[0].GetUInt32();
        rule.Type = EG::HolidayRuleType(fields[1].GetUInt8());
        rule.DayOffset = std::chrono::days(fields[5].GetInt16());
        rule.Occurrence = fields[8].GetUInt8();

        uint8 const month = fields[2].GetUInt8();
        uint8 const day = fields[3].GetUInt8();
        uint8 const weekday = fields[4].GetUInt8();
        uint8 const startHour = fields[6].GetUInt8();
        uint8 const startMinute = fields[7].GetUInt8();

        if (!sHolidaysStore.LookupEntry(rule.HolidayId))
        {
            TC_LOG_ERROR("sql.sql", "`game_event_holiday_rule` has nonexisting holiday id {}.", rule.HolidayId);
            continue;
        }

        if (rule.Type >= EG::HolidayRuleType::Max)
        {
            TC_LOG_ERROR("sql.sql", "`game_event_holiday_rule` holiday {} has invalid ruleType {}.", rule.HolidayId, uint32(rule.Type));
            continue;
        }

        if (day > 31 || weekday > 6 || startHour > 23 || startMinute > 59)
        {
            TC_LOG_ERROR("sql.sql", "`game_event_holiday_rule` holiday {} has an out of range date field.", rule.HolidayId);
            continue;
        }

        bool const usesMonth = rule.Type == EG::HolidayRuleType::FixedDate
            || rule.Type == EG::HolidayRuleType::NthWeekday
            || rule.Type == EG::HolidayRuleType::FirstWeekdayOfMonth
            || rule.Type == EG::HolidayRuleType::WeekdayOnOrAfter;

        bool const usesDay = rule.Type == EG::HolidayRuleType::FixedDate
            || rule.Type == EG::HolidayRuleType::WeekdayOnOrAfter;

        if (usesMonth && (month < 1 || month > 12))
        {
            TC_LOG_ERROR("sql.sql", "`game_event_holiday_rule` holiday {} uses ruleType {} but has no valid month.", rule.HolidayId, uint32(rule.Type));
            continue;
        }

        if (usesDay && day < 1)
        {
            TC_LOG_ERROR("sql.sql", "`game_event_holiday_rule` holiday {} uses ruleType {} but has no valid day.", rule.HolidayId, uint32(rule.Type));
            continue;
        }

        // A month never holds more than five of any weekday, and the Darkmoon rotation only has three slots
        if (rule.Type == EG::HolidayRuleType::NthWeekday && (rule.Occurrence < 1 || rule.Occurrence > 5))
        {
            TC_LOG_ERROR("sql.sql", "`game_event_holiday_rule` holiday {} is an nth weekday rule but has occurrence {}, expected 1 to 5.", rule.HolidayId, uint32(rule.Occurrence));
            continue;
        }

        if (rule.Type == EG::HolidayRuleType::QuarterMonthFirstWeekday && rule.Occurrence > 2)
        {
            TC_LOG_ERROR("sql.sql", "`game_event_holiday_rule` holiday {} is a quarter month rule but has occurrence {}, expected 0 to 2.", rule.HolidayId, uint32(rule.Occurrence));
            continue;
        }

        rule.Month = std::chrono::month(usesMonth ? month : 1);
        rule.Day = std::chrono::day(usesDay ? day : 1);
        rule.Weekday = std::chrono::weekday(weekday);
        rule.TimeOfDay = Hours(startHour) + Minutes(startMinute);

        _holidayRules[rule.HolidayId] = rule;
        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} holiday scheduling rules in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void GameEventMgr::LoadLocalScheduleEvents()
{
    uint32 oldMSTime = getMSTime();

    _localScheduleEvents.clear();

    QueryResult result = WorldDatabase.Query("SELECT eventEntry FROM game_event_local_schedule WHERE enabled = 1");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 locally scheduled game events. DB table `game_event_local_schedule` is empty.");
        return;
    }

    do
    {
        _localScheduleEvents[result->Fetch()[0].GetUInt16()] = 0;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} locally scheduled game events in {} ms", uint32(_localScheduleEvents.size()), GetMSTimeDiffToNow(oldMSTime));
}

void GameEventMgr::ReanchorLocalScheduleEvents()
{
    if (_localScheduleEvents.empty())
        return;

    time_t const curTime = GameTime::GetGameTime();
    std::vector<uint16> unusable;

    for (auto& [eventId, originalStart] : _localScheduleEvents)
    {
        if (!originalStart || eventId >= mGameEvent.size())
        {
            TC_LOG_ERROR("sql.sql", "`game_event_local_schedule` event {} does not exist in `game_event` or has no start_time. Dropping it.", eventId);
            unusable.push_back(eventId);
            continue;
        }

        GameEventData& event = mGameEvent[eventId];
        if (event.state != GAMEEVENT_NORMAL || !event.occurence)
            continue;

        if (IsActiveEvent(eventId) || _manuallyOverriddenEvents.contains(eventId))
            continue;

        Optional<time_t> const anchor = EG::HolidayCalendar::GetLocalWallClockAnchor(originalStart, Minutes(event.occurence), curTime);
        if (!anchor)
        {
            TC_LOG_ERROR("sql.sql", "`game_event_local_schedule` event {} has occurence {} minutes, which neither divides nor is a multiple of a day. Dropping it.", eventId, event.occurence);
            unusable.push_back(eventId);
            continue;
        }

        event.start = *anchor;
    }

    for (uint16 eventId : unusable)
        _localScheduleEvents.erase(eventId);
}

void GameEventMgr::RebuildHolidayDates()
{
    if (_holidayRules.empty())
        return;

    std::chrono::year const currentYear{ TimeBreakdown(GameTime::GetGameTime()).tm_year + 1900 };

    for (auto const& itr : _holidayRules)
    {
        EG::HolidayRule const& rule = itr.second;
        if (rule.IsWeekly())
            continue;

        HolidaysEntry* entry = const_cast<HolidaysEntry*>(sHolidaysStore.LookupEntry(rule.HolidayId));
        if (!entry)
            continue;

        if (((entry->Date[0] >> 24) & 0x1F) == 31)
            continue;

        uint8 dateId = 0;
        for (std::chrono::year year = currentYear - std::chrono::years(1); year <= EG::HolidayPackedDateMaxYear && dateId < MAX_HOLIDAY_DATES; ++year)
        {
            for (time_t occurrence : EG::HolidayCalendar::GetYearOccurrences(rule, year))
            {
                if (dateId >= MAX_HOLIDAY_DATES)
                    break;

                if (Optional<uint32> packed = EG::HolidayCalendar::PackDate(occurrence))
                    entry->Date[dateId++] = *packed;
            }
        }

        while (dateId < MAX_HOLIDAY_DATES)
            entry->Date[dateId++] = 0;

        auto pos = std::ranges::lower_bound(modifiedHolidays, entry->ID);
        if (pos == modifiedHolidays.end() || *pos != entry->ID)
            modifiedHolidays.insert(pos, entry->ID);
    }
}

void GameEventMgr::RecalculateScheduledEventTimes()
{
    if (!_holidayRules.empty())
    {
        RebuildHolidayDates();

        for (uint16 eventId = 1; eventId < mGameEvent.size(); ++eventId)
        {
            GameEventData& event = mGameEvent[eventId];
            if (event.holiday_id == HOLIDAY_NONE || !GetHolidayRule(event.holiday_id))
                continue;
            if (IsActiveEvent(eventId) || _manuallyOverriddenEvents.contains(eventId))
                continue;

            SetHolidayEventTime(event);
        }
    }

    ReanchorLocalScheduleEvents();
}

bool GameEventMgr::SetHolidayEventTimeFromRule(GameEventData& event, EG::HolidayRule const& rule, time_t stageOffset)
{
    time_t const curTime = GameTime::GetGameTime();

    if (rule.IsWeekly())
    {
        Optional<time_t> const anchor = EG::HolidayCalendar::GetWeeklyAnchor(rule, curTime);
        if (!anchor)
            return false;

        event.start = *anchor + stageOffset;
        return true;
    }

    time_t const window = stageOffset + time_t(event.length) * MINUTE;
    std::chrono::year const currentYear{ TimeBreakdown(curTime).tm_year + 1900 };

    for (std::chrono::year year = currentYear - std::chrono::years(1); year <= currentYear + std::chrono::years(2); ++year)
    {
        for (time_t occurrence : EG::HolidayCalendar::GetYearOccurrences(rule, year))
        {
            if (curTime < occurrence + window)
            {
                event.start = occurrence + stageOffset;
                return true;
            }
        }
    }

    return false;
}

void Group::ConvertFromBattlefieldGroup()
{
    if (!isBFGroup())
        return;

    m_bfGroup = nullptr;
    m_groupType = GroupType(m_groupType & ~GROUPTYPE_BG);

    InitializeStoredGroup(ObjectAccessor::FindConnectedPlayer(m_leaderGuid));
    for (MemberSlot const& member : m_memberSlots)
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(member.guid);
        InitializeStoredMember(member, player);
        if (player && !player->GetGroup())
            player->SetGroup(this, member.group);

        sScriptMgr->OnGroupAddMember(this, member.guid);
    }

    SendUpdate();
}

uint8 Group::GetClientGroupType() const
{
    return isBFGroup() ? uint8(m_groupType & ~GROUPTYPE_BG) : uint8(m_groupType);
}

void Group::InitializeStoredGroup(Player* leader)
{
    if (leader)
    {
        m_dungeonDifficulty = leader->GetDungeonDifficultyID();
        m_raidDifficulty = leader->GetRaidDifficultyID();
    }

    m_dbStoreId = sGroupMgr->GenerateNewGroupDbStoreId();
    sGroupMgr->RegisterGroupDbStoreId(m_dbStoreId, this);

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GROUP);

    uint8 index = 0;

    stmt->setUInt32(index++, m_dbStoreId);
    stmt->setUInt32(index++, m_leaderGuid.GetCounter());
    stmt->setUInt8(index++, uint8(m_lootMethod));
    stmt->setUInt32(index++, m_looterGuid.GetCounter());
    stmt->setUInt8(index++, uint8(m_lootThreshold));
    stmt->setUInt64(index++, m_targetIcons[0].GetRawValue());
    stmt->setUInt64(index++, m_targetIcons[1].GetRawValue());
    stmt->setUInt64(index++, m_targetIcons[2].GetRawValue());
    stmt->setUInt64(index++, m_targetIcons[3].GetRawValue());
    stmt->setUInt64(index++, m_targetIcons[4].GetRawValue());
    stmt->setUInt64(index++, m_targetIcons[5].GetRawValue());
    stmt->setUInt64(index++, m_targetIcons[6].GetRawValue());
    stmt->setUInt64(index++, m_targetIcons[7].GetRawValue());
    stmt->setUInt8(index++, uint8(m_groupType));
    stmt->setUInt32(index++, uint8(m_dungeonDifficulty));
    stmt->setUInt32(index++, uint8(m_raidDifficulty));
    stmt->setUInt32(index++, m_masterLooterGuid.GetCounter());

    CharacterDatabase.Execute(stmt);

    if (leader)
        ConvertLeaderInstancesToGroup(leader, this, false);
}

void Group::InitializeStoredMember(MemberSlot const& member, Player* player)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GROUP_MEMBER);
    stmt->setUInt32(0, m_dbStoreId);
    stmt->setUInt32(1, member.guid.GetCounter());
    stmt->setUInt8(2, member.flags);
    stmt->setUInt8(3, member.group);
    stmt->setUInt8(4, member.roles);
    CharacterDatabase.Execute(stmt);

    if (player && !IsLeader(member.guid))
    {
        player->ResetInstances(INSTANCE_RESET_GROUP_JOIN, false);
        player->ResetInstances(INSTANCE_RESET_GROUP_JOIN, true);
    }
}

bool Group::SwapMembersGroups(ObjectGuid firstGuid, ObjectGuid secondGuid)
{
    if (!isRaidGroup())
        return false;

    member_witerator firstSlot = _getMemberWSlot(firstGuid);
    member_witerator secondSlot = _getMemberWSlot(secondGuid);
    if (firstSlot == m_memberSlots.end() || secondSlot == m_memberSlots.end() || firstSlot->group == secondSlot->group)
        return false;

    std::swap(*firstSlot, *secondSlot);
    std::swap(firstSlot->group, secondSlot->group);

    if (!isBGGroup() && !isBFGroup())
    {
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        for (member_witerator slot : { firstSlot, secondSlot })
        {
            CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GROUP_MEMBER_SUBGROUP);
            stmt->setUInt8(0, slot->group);
            stmt->setUInt32(1, slot->guid.GetCounter());
            trans->Append(stmt);
        }
        CharacterDatabase.CommitTransaction(trans);
    }

    for (member_witerator slot : { firstSlot, secondSlot })
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(slot->guid);
        if (!player)
            continue;

        if (player->GetGroup() == this)
            player->GetGroupRef().setSubGroup(slot->group);
        else if (player->GetOriginalGroup() == this)
            player->GetOriginalGroupRef().setSubGroup(slot->group);
    }

    SendUpdate();
    return true;
}

uint32 LootItem::GetItemIdForPlayer(Player const* player) const
{
    return FactionConvertible ? EG::GetFactionItemId(itemid, player) : itemid;
}

void Map::UpdateTransportsVisibility(Player* player, uint32 oldPhaseMask)
{
    UpdateData data;
    for (Transport* transport : _transports)
    {
        if (transport == player->GetTransport())
            continue;

        bool const visible = transport->IsPhaseVisibleFor(player->GetPhaseMask());
        if (visible == transport->IsPhaseVisibleFor(oldPhaseMask))
            continue;

        if (visible)
            transport->BuildCreateUpdateBlockForPlayer(&data, player);
        else
            transport->BuildOutOfRangeUpdateBlock(&data);
    }

    if (!data.HasData())
        return;

    WorldPacket packet;
    data.BuildPacket(&packet);
    player->SendDirectMessage(&packet);
}

void ObjectMgr::LoadTaxiNodeAreas()
{
    uint32 oldMSTime = getMSTime();

    _taxiNodeAreaStore.clear();

    QueryResult result = WorldDatabase.Query("SELECT area, node, team FROM taxi_node_area");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 taxi node areas. DB table `taxi_node_area` is empty.");
        return;
    }

    do
    {
        Field* fields = result->Fetch();

        uint32 node = fields[1].GetUInt32();
        if (!sTaxiNodesStore.LookupEntry(node))
        {
            TC_LOG_ERROR("sql.sql", "`taxi_node_area` has nonexisting taxi node id {}.", node);
            continue;
        }

        _taxiNodeAreaStore.emplace(fields[0].GetUInt32(), std::make_pair(node, uint32(fields[2].GetUInt16())));
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} taxi node areas in {} ms", _taxiNodeAreaStore.size(), GetMSTimeDiffToNow(oldMSTime));
}

Item* Player::GetWeaponForDamageMods(WeaponAttackType attackType) const
{
    uint8 slot;
    switch (attackType)
    {
        case BASE_ATTACK:   slot = EQUIPMENT_SLOT_MAINHAND; break;
        case OFF_ATTACK:    slot = EQUIPMENT_SLOT_OFFHAND;  break;
        case RANGED_ATTACK: slot = EQUIPMENT_SLOT_RANGED;   break;
        default: return nullptr;
    }

    Item* item = GetUseableItemByPos(INVENTORY_SLOT_BAG_0, slot);
    if (!item || item->GetTemplate()->Class != ITEM_CLASS_WEAPON)
        return nullptr;

    if (item->IsBroken())
        return nullptr;

    return item;
}

void Player::_LoadCustomSettings(PreparedQueryResult result)
{
    if (!result)
        return;

    Field* fields = result->Fetch();
    std::string value = fields[0].GetString();
    if (!value.empty())
    {
        std::istringstream data(value);
        for (uint16 itr = 0; itr < CUSTOM_FLAGS_MAX; itr++)
        {
            uint16 temp = 0;
            data >> temp;
            _customFlags[itr] = temp;
        }
    }

    _originRealmId = fields[1].GetUInt8();
}

void Player::_LoadAccountXPRate(PreparedQueryResult result)
{
    _accountUsedXPRate = result != nullptr;
}

void Player::_LoadTransmogrifications(PreparedQueryResult result)
{
    if (result)
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 lowGUID = fields[0].GetUInt32();
            uint32 fakeEntry = fields[1].GetUInt32();

            ObjectGuid itemGUID = ObjectGuid::Create<HighGuid::Item>(lowGUID);

            // Only load items that are in inventory / bank / etc
            if (sObjectMgr->GetItemTemplate(fakeEntry) && GetItemByGuid(itemGUID))
            {
                InsertTransmogrificationEntry(itemGUID, fakeEntry);
            }
            else
            {
                // Ignore, will be erased on next save.
                // Additionally this can happen if an item was deleted from DB but still exists for the player
                TC_LOG_DEBUG("transmogrification", "Item entry (Entry: {}, itemGUID: {}, playerGUID: {}) does not exist, ignoring.", fakeEntry, itemGUID.ToString(), GetGUID().ToString());
            }
        } while (result->NextRow());
    }
}

void Player::_LoadMasqueradeRace()
{
    uint16 storedValue = GetCustomFlags(CustomFlagsIndex::CUSTOM_RACE_MASQUERADE);
    if (storedValue > CustomFlags::CUSTOM_FLAG_RACE_MASQUERADE_HIDE)
    {
        uint8 index = 1;
        for (; index < 11; index++)
            if (storedValue & (1 << index))
                break;

        if (index > 10)
            return;

        if (index > 8)
            ++index;
        _masqueradeRace = Races(index);
        m_Events.AddEvent(new EG::SetRaceMasqueradeSetting(this, _masqueradeRace), m_Events.CalculateTime(1s));
    }
}

void Player::_LoadAccountSharedSpells(PreparedQueryResult result)
{
    if (result)
    {
        std::unordered_multimap<uint32/*team*/, uint32/*spellId*/> spellIdsByTeam;
        do
        {
            Field* fields = result->Fetch();
            uint32 spellId = fields[0].GetUInt32();
            uint8 race = fields[1].GetUInt8();
            spellIdsByTeam.emplace(Player::TeamForRace(race), spellId);
        }
        while (result->NextRow());

        uint32 playerTeam = GetTeam();
        bool searchForMounts = HasCustomFlag(CustomFlagsIndex::CUSTOM_ACCOUNT_MOUNT, CustomFlags::CUSTOM_FLAG_ACCOUNT_MOUNT_ACTIVE);
        bool searchForRiding = HasCustomFlag(CustomFlagsIndex::CUSTOM_ACCOUNT_RIDING, CustomFlags::CUSTOM_FLAG_ACCOUNT_RIDING_ACTIVE);
        bool searchForPets = HasCustomFlag(CustomFlagsIndex::CUSTOM_ACCOUNT_PET, CustomFlags::CUSTOM_FLAG_ACCOUNT_PET_ACTIVE);

        for (std::unordered_multimap<uint32/*team*/, uint32/*spellId*/>::value_type const& currentValue : spellIdsByTeam)
        {
            uint32 team = currentValue.first;
            uint32 spellId = currentValue.second;
            SpellInfo const* relatedInfo = sSpellMgr->GetSpellInfo(spellId);
            if (!relatedInfo)
                continue;
            if (searchForMounts
                && team == playerTeam
                && relatedInfo->GetEffect(SpellEffIndex::EFFECT_0).Effect == SPELL_EFFECT_APPLY_AURA
                && relatedInfo->GetEffect(SpellEffIndex::EFFECT_0).ApplyAuraName == SPELL_AURA_MOUNTED
            )
            {
                LearnSpell(relatedInfo->Id, false);
                continue;
            }
            if (searchForMounts
                && std::find(std::begin(AccountSharedScriptedMountIds), std::end(AccountSharedScriptedMountIds), relatedInfo->Id) != std::end(AccountSharedScriptedMountIds)
            )
            {
                LearnSpell(relatedInfo->Id, false);
                continue;
            }
            if (searchForPets
                && relatedInfo->IsAbilityOfSkillType(SkillType::SKILL_COMPANIONS)
                && relatedInfo->GetEffect(SpellEffIndex::EFFECT_0).Effect == SPELL_EFFECT_SUMMON)
            {
                LearnSpell(relatedInfo->Id, false);
                continue;
            }
            if (searchForRiding)
            {
                switch (relatedInfo->Id)
                {
                    case 33388: // Apprentice Riding (Apprentice)
                    case 5784: // Felsteed (Summon)
                    case 13819: // Warhorse (Summon)
                    case 34769: // Summon Warhorse (Summon)
                        if (GetLevel() >= 20)
                            LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                        break;
                    case 33391: // Journeyman Riding (Journeyman)
                    case 23161: // Dreadsteed (Summon)
                    case 23214: // Charger (Summon)
                    case 34767: // Summon Charger (Summon)
                    case 48778: // Acherus Deathcharger (Summon)
                        if (GetLevel() >= 40)
                            LearnSpell(33391, false); // Journeyman Riding (Journeyman)
                        else if (GetLevel() >= 20)
                            LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                        break;
                    case 34090: // Expert Riding (Expert)
                    case 33943: // Flight Form (Shapeshift)
                        if (GetLevel() >= 60)
                            LearnSpell(34090, false); // Expert Riding (Expert)
                        else if (GetLevel() >= 40)
                            LearnSpell(33391, false); // Journeyman Riding (Journeyman)
                        else if (GetLevel() >= 20)
                            LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                        break;
                    case 34091: // Artisan Riding (Artisan)
                    case 40120: // Swift Flight Form (Shapeshift)
                        if (GetLevel() >= 70)
                            LearnSpell(34091, false);
                        else if (GetLevel() >= 60)
                            LearnSpell(34090, false); // Expert Riding (Expert)
                        else if (GetLevel() >= 40)
                            LearnSpell(33391, false); // Journeyman Riding (Journeyman)
                        else if (GetLevel() >= 20)
                            LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                        break;
                    case 54197: // Cold Weather Flying (Passive)
                        if (GetLevel() >= 68)
                            LearnSpell(relatedInfo->Id, false);
                        break;
                    default:
                        break;
                }
            }
        }
    }
}

void Player::_LoadAccountCharacters(PreparedQueryResult result)
{
    if (result)
    {
        if (GetClass() != CLASS_DEATH_KNIGHT && HasCustomFlag(CustomFlagsIndex::CUSTOM_ACCOUNT_TAXI, CustomFlags::CUSTOM_FLAG_ACCOUNT_TAXI_ACTIVE))
        {
            do
            {
                Field* fields = result->Fetch();
                std::string taximask = fields[0].GetString();
                uint8 race = fields[1].GetUInt8();
                uint8 characterClass = fields[2].GetUInt8();
                if (Player::TeamForRace(race) != GetTeam())
                    continue;
                if (characterClass == CLASS_DEATH_KNIGHT)
                    continue;

                std::vector<std::string_view> tokens = Trinity::Tokenize(taximask, ' ', false);
                for (size_t index = 0; (index < m_taxi.size()) && (index < tokens.size()); ++index)
                {
                    if (Optional<uint32> mask = Trinity::StringTo<uint32>(tokens[index]))
                        m_taxi.AddSubmaskToTaximask(index, *mask);
                }
            }
            while (result->NextRow());
        }
    }
}

void Player::_SaveCustomSettings()
{
    std::ostringstream data;
    for (uint16 value : _customFlags)
        data << value << ' ';

    if (!_originRealmId)
        _originRealmId = uint8(realm.Id.Realm);

    if (CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_CUSTOM_SETTINGS))
    {
        stmt->setUInt32(0, GetGUID().GetCounter());
        stmt->setString(1, data.str());
        stmt->setUInt8(2, _originRealmId);
        CharacterDatabase.Execute(stmt);
    }
}

void Player::_SaveTransmogrifications()
{
    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    uint32 lowguid = GetGUID().GetCounter();
    
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_TRANSMOGRIFICATIONS);
    stmt->setUInt32(0, lowguid);
    trans->Append(stmt);

    if (HasTransmogrifications())
    {
        std::unordered_map<ObjectGuid, uint32> _map = GetTransmogrificationContainer();

        // Only save items that are in inventory / bank / etc
        std::vector<ObjectGuid> items = sTransmogrification->GetItemList(this);
        for (ObjectGuid const& itemGUID : items)
        {
            auto itr = _map.find(itemGUID);
            if (itr == _map.end())
                continue;

            CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_TRANSMOGRIFICATION);
            stmt->setUInt32(0, itr->first.GetCounter());
            stmt->setUInt32(1, itr->second);
            stmt->setUInt32(2, lowguid);
            trans->Append(stmt);
        }
    }

    CharacterDatabase.CommitTransaction(trans);
}

bool Player::HasCustomFlag(CustomFlagsIndex const i, CustomFlags const f) const
{
    uint16 index = i;
    uint16 value = f;

    if ((_customFlags[index] & value) != 0)
        return true;

    return false;
}

bool Player::HasPendingCharmUpdate() const
{
    return _changesMask.GetBit(UNIT_FIELD_CHARM);
}

void Player::SetCustomFlags(CustomFlagsIndex const i, CustomFlags const f)
{
    uint16 index = i;
    uint16 value = f;
    _customFlags[index] = value;
}

void Player::AddCustomFlag(CustomFlagsIndex const i, CustomFlags const f)
{
    uint16 index = i;
    uint16 value = f;
    _customFlags[index] |= value;
}

void Player::RemoveCustomFlag(CustomFlagsIndex const i, CustomFlags const f)
{
    uint16 index = i;
    uint16 value = f;
    _customFlags[index] &= ~value;
}

uint16 Player::GetCustomFlags(CustomFlagsIndex const i) const
{
    uint16 index = i;
    return _customFlags[index];
}

void Player::ActivateHardcore()
{
    bool hadVisuals = GetCustomFlags(CustomFlagsIndex::CUSTOM_VISUALS) != 0;

    for (uint16 i = 0; i < static_cast<uint16>(CustomFlagsIndex::CUSTOM_FLAGS_MAX); ++i)
        if (i != CustomFlagsIndex::CUSTOM_HARDCORE)
            SetCustomFlags(CustomFlagsIndex(i), CustomFlags::CUSTOM_FLAG_NONE);

    SetCustomFlags(CustomFlagsIndex::CUSTOM_TRANSMOG_FLAGS, CustomFlags(CUSTOM_FLAG_TRANSMOG_HIDE | CUSTOM_FLAG_TRANSMOG_HIDE_LEGENDARY));
    SetCustomFlags(CustomFlagsIndex::CUSTOM_RACE_MASQUERADE, CustomFlags::CUSTOM_FLAG_RACE_MASQUERADE_HIDE);
    AddCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE);

    StoredLootView.clear();
    StoredLoot.clear();
    if (hadVisuals)
        if (Pet* pet = GetPet())
            pet->Remove(PET_SAVE_NOT_IN_SLOT, true);
    if (IsMasqueradingRace())
        SetMasqueradeRace(RACE_NONE);

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_EXISTING_CHARACTER_SPELLS);
    stmt->setUInt32(0, GetSession()->GetAccountId());
    stmt->setUInt32(1, GetGUID().GetCounter());

    static constexpr uint32 ridingSpellIds[] =
    {
        33388, // Apprentice Riding (Apprentice)
        33391, // Journeyman Riding (Journeyman)
        34090, // Expert Riding (Expert)
        34091, // Artisan Riding (Artisan)
        54197, // Cold Weather Flying (Passive)
    };

    if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 spellId = fields[0].GetUInt32();
            if (!HasSpell(spellId))
                continue;
            SpellInfo const* relatedInfo = sSpellMgr->GetSpellInfo(spellId);
            if (!relatedInfo)
                continue;

            bool isAccountShared = (relatedInfo->GetEffect(SpellEffIndex::EFFECT_0).Effect == SPELL_EFFECT_APPLY_AURA && relatedInfo->GetEffect(SpellEffIndex::EFFECT_0).ApplyAuraName == SPELL_AURA_MOUNTED)
                || std::find(std::begin(AccountSharedScriptedMountIds), std::end(AccountSharedScriptedMountIds), spellId) != std::end(AccountSharedScriptedMountIds)
                || (relatedInfo->IsAbilityOfSkillType(SkillType::SKILL_COMPANIONS) && relatedInfo->GetEffect(SpellEffIndex::EFFECT_0).Effect == SPELL_EFFECT_SUMMON)
                || std::find(std::begin(ridingSpellIds), std::end(ridingSpellIds), spellId) != std::end(ridingSpellIds);

            if (isAccountShared)
                RemoveSpell(spellId, false, false);
        }
        while (result->NextRow());
    }

    m_taxi.ResetTaximask();
    InitTaxiNodesForLevel();

    _SaveCustomSettings();
}

void Player::DisableHardcore()
{
    bool abandoned = CanAbandonHardcore();
    if (!abandoned && !GetHardcoreGraceSecondsLeft())
        return;

    SetCustomFlags(CustomFlagsIndex::CUSTOM_HARDCORE, abandoned ? CustomFlags::CUSTOM_FLAG_HARDCORE_RETIRED : CustomFlags::CUSTOM_FLAG_HARDCORE_COMPLETED);
    SetCustomFlags(CustomFlagsIndex::CUSTOM_TRANSMOG_FLAGS, CustomFlags::CUSTOM_FLAG_NONE);
    SetCustomFlags(CustomFlagsIndex::CUSTOM_RACE_MASQUERADE, CustomFlags::CUSTOM_FLAG_NONE);

    _SaveCustomSettings();

    RefreshForcedPvPState(false);
}

bool Player::CanAbandonHardcore() const
{
    if (!HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE))
        return false;

    if (!HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_DEAD))
        return false;

    return GetLevel() > EG::HARDCORE_ABANDON_MIN_LEVEL;
}

uint32 Player::GetHardcoreGraceSecondsLeft() const
{
    if (!HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE))
        return 0;

    if (HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_DEAD))
        return 0;

    if (GetLevel() < sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL))
        return 0;

    uint32 grace = sWorld->getIntConfig(CONFIG_HARDCORE_GRACE_PERIOD) * HOUR;
    if (!grace)
        return 0;

    uint32 played = GetLevelPlayedTime();
    if (played >= grace)
        return 0;

    return grace - played;
}

void Player::HandleHardcoreDeath(Unit* killer)
{
    if (!HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE) || HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_DEAD))
        return;

    AddCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_DEAD);
    _SaveCustomSettings();

    Player* killerPlayer = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    if (killerPlayer && killerPlayer != this)
        sWorld->SendWorldText(LANG_HARDCORE_DEATH_PLAYER, GetName().c_str(), uint32(GetLevel()), killerPlayer->GetName().c_str());
    else if (killer && killer != this && killer->GetTypeId() == TYPEID_UNIT)
        sWorld->SendWorldText(LANG_HARDCORE_DEATH_CREATURE, GetName().c_str(), uint32(GetLevel()), killer->GetName().c_str());
    else
        sWorld->SendWorldText(LANG_HARDCORE_DEATH_GENERIC, GetName().c_str(), uint32(GetLevel()));

    EG::SendHardcoreDeathMessage(this);
}

/*static*/ bool Player::IsHardcoreCharacter(ObjectGuid guid)
{
    if (Player* player = ObjectAccessor::FindConnectedPlayer(guid))
        return player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE);

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_CUSTOM_SETTINGS);
    stmt->setUInt32(0, guid.GetCounter());
    PreparedQueryResult result = CharacterDatabase.Query(stmt);
    if (!result)
        return false;

    std::vector<std::string_view> tokens = Trinity::Tokenize(result->Fetch()[0].GetStringView(), ' ', false);
    if (tokens.size() <= CustomFlagsIndex::CUSTOM_HARDCORE)
        return false;

    Optional<uint16> hardcoreFlags = Trinity::StringTo<uint16>(tokens[CustomFlagsIndex::CUSTOM_HARDCORE]);
    return hardcoreFlags && (*hardcoreFlags & CUSTOM_FLAG_HARDCORE_ACTIVE);
}

void Player::ClearHardcoreDeath()
{
    RemoveCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_DEAD);
    _SaveCustomSettings();
}

/*static*/ void Player::OfflineClearHardcoreDeath(ObjectGuid::LowType guid)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_CUSTOM_SETTINGS);
    stmt->setUInt32(0, guid);
    PreparedQueryResult result = CharacterDatabase.Query(stmt);
    if (!result)
        return;

    std::vector<std::string_view> tokens = Trinity::Tokenize(result->Fetch()[0].GetStringView(), ' ', false);
    if (tokens.size() <= CustomFlagsIndex::CUSTOM_HARDCORE)
        return;

    Optional<uint16> hardcoreFlags = Trinity::StringTo<uint16>(tokens[CustomFlagsIndex::CUSTOM_HARDCORE]);
    if (!hardcoreFlags || !(*hardcoreFlags & CUSTOM_FLAG_HARDCORE_DEAD))
        return;

    std::ostringstream data;
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        if (i == CustomFlagsIndex::CUSTOM_HARDCORE)
            data << uint16(*hardcoreFlags & ~CUSTOM_FLAG_HARDCORE_DEAD) << ' ';
        else
            data << tokens[i] << ' ';
    }

    stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_CUSTOM_SETTINGS);
    stmt->setUInt32(0, guid);
    stmt->setString(1, data.str());
    CharacterDatabase.Execute(stmt);
}

uint32 Player::GetTransmogrificationEntry(ObjectGuid itemGUID) const
{
    auto it = _transmogrificationMap.find(itemGUID);
    if (it == _transmogrificationMap.end())
        return 0;

    return it->second;
}

bool Player::EraseTransmogrificationEntry(ObjectGuid itemGUID)
{
    return _transmogrificationMap.erase(itemGUID) != 0;
}

void Player::InsertTransmogrificationEntry(ObjectGuid itemGUID, uint32 entry)
{
    _transmogrificationMap[itemGUID] = entry;
}

uint32 Player::GetHiddenTransmogrificationEntry(uint8 itemIndex) const
{
    auto it = _transmogrificationHideMap.find(itemIndex);
    if (it == _transmogrificationHideMap.end())
        return 0;

    return it->second;
}

Loot* Player::GetLootFromAOELoot(ObjectGuid lootGUID) const
{
    if (!HasCustomFlag(CUSTOM_AOELOOT_FLAGS, CUSTOM_FLAG_AOELOOT_ACTIVE))
        return nullptr;

    if (lootGUID.IsEmpty())
        return nullptr;

    if (StoredLoot.empty() || StoredLoot.size() < 2)
        return nullptr;

    for (LootReference const& currentLoot : StoredLoot)
    {
        if (currentLoot.ContainerEntityGUID == lootGUID)
            return currentLoot.RelatedLoot;
    }
    return nullptr;
}

Optional<uint8> Player::GetLootViewSlot(Loot const* loot, uint8 itemIndex) const
{
    for (auto const& [viewSlot, reference] : StoredLootView)
        if (reference.RelatedLoot == loot && reference.ItemIndex == itemIndex)
            return viewSlot;

    return {};
}

uint32 Player::GetOriginalDisplayId() const
{
    PlayerInfo const* info = sObjectMgr->GetPlayerInfo(GetRace(), GetClass());
    if (!info)
    {
        TC_LOG_ERROR("entities.player", "Player::InitDisplayIds: Player '{}' ({}) has incorrect race/class pair. Can't init display ids.", GetName(), GetGUID().ToString());
        return 0;
    }

    uint8 gender = GetNativeGender();
    switch (gender)
    {
        case GENDER_FEMALE:
            return info->displayId_f;
        case GENDER_MALE:
        default:
            return info->displayId_m;
    }
}

void Player::SetMasqueradeRace(Races race)
{
    _masqueradeRace = race;
    InitDisplayIds();
    RestoreDisplayId();

    _changesMask.SetBit(UNIT_FIELD_BYTES_0);
    _changesMask.SetBit(UNIT_FIELD_DISPLAYID);
    _changesMask.SetBit(UNIT_FIELD_NATIVEDISPLAYID);
    AddToObjectUpdateIfNeeded();
}

Races Player::GetMasqueradeRace() const
{
    if (!_masqueradeRace)
        return Races(GetRace());
    return _masqueradeRace;
}

bool Player::CleanMasqueradeRaceValue()
{
    if (!IsInWorld() || !HaveAtClient(this))
        return false;

    ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_0);
    return true;
}

bool Player::InArenaQueue() const
{
    for (uint32 i = 0; i < PLAYER_MAX_BATTLEGROUND_QUEUES; ++i)
        if (GetBattlegroundQueueTypeId(i).BattlemasterListId == BATTLEGROUND_AA)
            return true;
    return false;
}

void Player::NearTeleportPetToOwner()
{
    Pet* pet = GetPet();
    if (!pet || pet->IsInCombat() || pet->IsMovedByClient())
        return;

    Position petTeleportPosition;
    GetNearPoint(pet, petTeleportPosition.m_positionX, petTeleportPosition.m_positionY, petTeleportPosition.m_positionZ, PET_FOLLOW_DIST, GetOrientation() + pet->GetFollowAngle());
    petTeleportPosition.SetOrientation(GetOrientation());
    pet->NearTeleportTo(petTeleportPosition);
}

void Player::UpdateHostileAreaState(AreaTableEntry const* zone)
{
    // a boosted day forces the realm to behave like a PvP realm for flagging purposes
    bool const boostedForcing = EG::IsBoostedDay() && sWorld->getBoolConfig(CONFIG_XP_BOOST_FORCE_PVP) && !HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE);
    bool const pvpRules = sWorld->IsPvPRealm() || boostedForcing;

    // in PvP, any not controlled zone (except zone->FactionGroupMask == 6, default case)
    // in PvE, only opposition team capital
    switch (zone->FactionGroupMask)
    {
        case AREATEAM_ALLY:
            pvpInfo.IsInHostileArea = GetTeam() != ALLIANCE && (pvpRules || zone->Flags & AREA_FLAG_CAPITAL);
            break;
        case AREATEAM_HORDE:
            pvpInfo.IsInHostileArea = GetTeam() != HORDE && (pvpRules || zone->Flags & AREA_FLAG_CAPITAL);
            break;
        case AREATEAM_NONE:
            // overwrite for battlegrounds, maybe batter some zone flags but current known not 100% fit to this
            pvpInfo.IsInHostileArea = pvpRules || InBattleground() || zone->Flags & AREA_FLAG_WINTERGRASP;
            break;
        default:                                            // 6 in fact
            pvpInfo.IsInHostileArea = false;
            break;
    }

    // Treat players having a quest flagging for PvP as always in hostile area
    pvpInfo.IsHostile = pvpInfo.IsInHostileArea || HasPvPForcingQuest();
}

void Player::RefreshForcedPvPState(bool hardClear)
{
    AreaTableEntry const* zone = sAreaTableStore.LookupEntry(GetZoneId());
    if (!zone)
        return;

    UpdateHostileAreaState(zone);

    if (!hardClear || pvpInfo.IsHostile)
        UpdatePvPState();
    else
        UpdatePvP(false, true);
}

void Player::FlushNonArenaBattlegroundQueues()
{
    for (uint32 i = 0; i < PLAYER_MAX_BATTLEGROUND_QUEUES; ++i)
    {
        BattlegroundQueueTypeId qid = GetBattlegroundQueueTypeId(i);
        if (qid == BATTLEGROUND_QUEUE_NONE || qid.BattlemasterListId == BATTLEGROUND_AA)
            continue;

        BattlegroundQueue& bgQueue = sBattlegroundMgr->GetBattlegroundQueue(qid);
        bgQueue.RemovePlayer(GetGUID(), true);
        RemoveBattlegroundQueueId(qid);

        WorldPackets::Battleground::BattlefieldStatusNone status;
        BattlegroundMgr::BuildBattlegroundStatusNone(&status, i);
        SendDirectMessage(status.Write());
    }
}

void ScriptedAI::DoAddEvent(Milliseconds timer, std::function<bool(WorldObject*)>&& func, WorldObject* who/* = nullptr*/)
{
    if (!who)
        who = me;
    DoAddEvent(timer, new Trinity::Helpers::Events::GenericEvent(who, std::move(func)), who);
}

uint32 SellerConfiguration::GetRandomStackMaxPerClass(ItemClass itemClass) const
{
    return _itemSharedClassInfo[itemClass].RandomStackMax;
}

void SellerConfiguration::SetRandomStackMaxPerClass(ItemClass itemClass, uint32 value)
{
    _itemSharedClassInfo[itemClass].RandomStackMax = value;
}

void Spell::SendCurrentPower(Player const* receiver) const
{
    Unit const* unitCaster = m_caster->ToUnit();
    if (!unitCaster || m_spellInfo->PowerType < POWER_MANA || m_spellInfo->PowerType >= MAX_POWERS || m_spellInfo->PowerType == POWER_RUNE)
        return;

    WorldPackets::Combat::PowerUpdate packet;
    packet.Guid = unitCaster->GetGUID();
    packet.Power.PowerType = m_spellInfo->PowerType;
    packet.Power.Power = unitCaster->GetPower(m_spellInfo->PowerType);
    receiver->SendDirectMessage(packet.Write());
}

void Spell::SendForcedSpellCooldown()
{
    Unit* unitCaster = m_caster->ToUnit();
    if (!unitCaster || IsIgnoringCooldowns() || m_spellInfo->IsCooldownStartedOnEvent() || m_spellInfo->IsPassive())
        return;

    Player* player = unitCaster->GetCharmerOrOwnerPlayerOrPlayerItself();
    if (!player)
        return;

    uint32 cooldown = unitCaster->GetSpellHistory()->GetRemainingCooldown(m_spellInfo);
    if (!cooldown)
        return;

    WorldPackets::Spells::SpellCooldown spellCooldown;
    spellCooldown.Caster = unitCaster->GetGUID();
    spellCooldown.Flags = SPELL_COOLDOWN_FLAG_NONE;
    spellCooldown.SpellCooldowns.emplace_back(m_spellInfo->Id, cooldown);
    player->SendDirectMessage(spellCooldown.Write());
}

bool SpellHistory::IsCooldownStartedOnEvent(SpellInfo const* spellInfo, uint32 itemId)
{
    if (spellInfo->HasAttribute(SPELL_ATTR0_DISABLED_WHILE_ACTIVE))
        return true;

    uint32 categoryId = 0;
    GetCooldownDurations(spellInfo, itemId, nullptr, &categoryId, nullptr);

    SpellCategoryEntry const* category = sSpellCategoryStore.LookupEntry(categoryId);
    return category && category->Flags & SPELL_CATEGORY_FLAG_COOLDOWN_STARTS_ON_EVENT;
}

int32 SpellInfo::CalcBaseManaCost(Unit const* caster) const
{
    return int32(ManaCost + CalculatePct(caster->GetCreateMana(), ManaCostPercentage));
}

Optional<uint32> Unit::AdvancePowerRegen(Powers power, uint32 elapsed)
{
    uint32 const maxValue = GetMaxPower(power);
    if (!maxValue || !HasUnitFlag2(UNIT_FLAG2_REGENERATE_POWER))
        return {};

    uint32 curValue = GetPower(power);
    float change = GetPowerRegen(power) * 0.001f * elapsed;
    if (change == 0.0f || (change < 0.0f && curValue == 0) || (change > 0.0f && curValue == maxValue))
        return {};

    change += _powerFraction[power];
    uint32 const integerValue = uint32(std::fabs(change));

    if (change < 0.0f)
    {
        if (curValue <= integerValue)
        {
            _powerFraction[power] = 0.0f;
            return 0;
        }

        curValue -= integerValue;
        _powerFraction[power] = change + integerValue;
    }
    else
    {
        curValue += integerValue;
        if (curValue > maxValue)
        {
            _powerFraction[power] = 0.0f;
            return maxValue;
        }

        _powerFraction[power] = change - integerValue;
    }

    return curValue;
}

void Unit::ExitVehicleHandling(Vehicle* vehicle, Position const& pos, UnitVehicleExitParameters params)
{
    if (params.ExitSpline)
        GetMotionMaster()->MoveExitVehicle(pos, vehicle->GetBase());

    if (Player* player = ToPlayer())
    {
        player->SetCanTeleport(true);
        if (params.ResummonPet && !m_Events.HasEventType(EventType::EVENT_TYPE_VEHICLE_JOIN))
            player->ResummonPetTemporaryUnSummonedIfAny();
    }

    bool despawn = false;
    if (params.Despawn)
    {
        if (vehicle->GetBase()->HasUnitTypeMask(UNIT_MASK_MINION) && vehicle->GetBase()->GetTypeId() == TYPEID_UNIT)
            if (((Minion*)vehicle->GetBase())->GetOwner() == this)
                vehicle->GetBase()->ToCreature()->DespawnOrUnsummon(vehicle->GetDespawnDelay());

        if (HasUnitTypeMask(UNIT_MASK_ACCESSORY))
        {
            // Vehicle just died, we die too
            if (vehicle->GetBase()->getDeathState() == JUST_DIED)
                setDeathState(JUST_DIED);
            // If for other reason we as minion are exiting the vehicle (ejected, master dismounted) - unsummon
            else
                ToTempSummon()->UnSummon(2000); // Approximation
            despawn = true;
        }
    }

    if (IsAlive() && !despawn && params.Evade && GetTypeId() == TYPEID_UNIT)
    {
        Creature* toCreature = ToCreature();
        toCreature->SetSpawnHealth();
        toCreature->LoadCreaturesAddon();
        if (toCreature->IsVehicle())
            toCreature->GetVehicleKit()->Reset(true);
    }
}

Milliseconds Unit::GetDeathFallTime() const
{
    if (IsAlive() || movespline->Finalized() || !movespline->isFalling())
        return 0ms;

    return Milliseconds(movespline->Duration() - movespline->timePassed());
}

void Unit::HandleCharmLinkedAuras(Unit const* charmer, bool apply)
{
    std::vector<std::pair<AuraApplication*, AuraEffect*>> linkedEffects;
    for (AuraApplicationMap::value_type const& pair : m_appliedAuras)
    {
        AuraApplication* aurApp = pair.second;
        if (aurApp->GetBase()->GetCasterGUID() != charmer->GetGUID() || !aurApp->GetBase()->GetSpellInfo()->HasAura(SPELL_AURA_CONTROL_VEHICLE))
            continue;

        for (uint8 effIndex = 0; effIndex < MAX_SPELL_EFFECTS; ++effIndex)
            if (aurApp->HasEffect(effIndex) && aurApp->GetBase()->GetEffect(effIndex)->GetAuraType() == SPELL_AURA_LINKED)
                linkedEffects.emplace_back(aurApp, aurApp->GetBase()->GetEffect(effIndex));
    }

    for (auto const& [aurApp, aurEff] : linkedEffects)
        aurEff->HandleEffect(aurApp, AURA_EFFECT_HANDLE_CHARM, apply);
}

void Unit::InterruptSpellsCastedOnMe(bool killDelayed, bool interruptFriendlySpells)
{
    UnitList targets;
    Trinity::AnyUnitInObjectRangeCheck u_check(this, 100.0f);
    Trinity::UnitListSearcher<Trinity::AnyUnitInObjectRangeCheck> searcher(this, targets, u_check);
    Cell::VisitAllObjects(this, searcher, GetMap()->GetVisibilityRange());

    for (const auto& target : targets)
    {
        if (target->GetVictim() == this)
        {
            if (Player* player = target->ToPlayer())
            {
                player->ClearUnitState(UNIT_STATE_MELEE_ATTACKING);
                player->InterruptSpell(CURRENT_MELEE_SPELL);
                player->SendMeleeAttackStop(this);
                player->SendAttackSwingCancelAttack();
            }
            else
            {
                target->InterruptSpell(CURRENT_MELEE_SPELL);
                target->SendMeleeAttackStop(this);
            }
        }

        if (!interruptFriendlySpells && IsFriendlyTo(target))
            continue;

        for (uint32 itr = CURRENT_FIRST_NON_MELEE_SPELL; itr < CURRENT_MAX_SPELL; ++itr)
            if (Spell* spell = target->GetCurrentSpell(CurrentSpellTypes(itr)))
                if (spell->m_targets.GetUnitTargetGUID() == GetGUID())
                    if (killDelayed || (spell->getState() == SPELL_STATE_PREPARING && spell->GetTimer()) || itr == CURRENT_CHANNELED_SPELL)
                        target->InterruptSpell(CurrentSpellTypes(itr), true);

        if (!killDelayed)
            continue;

        std::multimap<uint64, BasicEvent*> toIterate = target->m_Events.GetEvents();
        for (auto itr = toIterate.begin(); itr != toIterate.end(); ++itr)
            if (itr->second->Type == EventType::EVENT_TYPE_SPELL)
                if (SpellEvent* event = dynamic_cast<SpellEvent*>(itr->second))
                    if (event->GetSpell()->m_targets.GetUnitTargetGUID() == GetGUID())
                        if (event->GetSpell()->getState() != SPELL_STATE_FINISHED)
                            event->GetSpell()->cancel();
    }
}

bool Unit::HasShieldedCast() const
{
    for (uint32 i = CURRENT_FIRST_NON_MELEE_SPELL; i < CURRENT_AUTOREPEAT_SPELL; ++i)
        if (Spell const* spell = m_currentSpells[i])
            if (spell->m_spellInfo->HasAttribute(SPELL_ATTR0_CU_UNINTERRUPTIBLE))
                return true;

    return false;
}

void Unit::RecalculateLevelScaledPassives()
{
    for (AuraMap::value_type const& pair : m_ownedAuras)
    {
        Aura* aura = pair.second;
        if (!aura->IsPassive() || aura->GetCasterGUID() != GetGUID())
            continue;

        for (SpellEffectInfo const& spellEffectInfo : aura->GetSpellInfo()->GetEffects())
            if (AuraEffect* aurEff = aura->GetEffect(spellEffectInfo.EffectIndex); aurEff && spellEffectInfo.RealPointsPerLevel != 0.0f)
                aurEff->RecalculateAmount(this);
    }
}

void Unit::RemoveAurasBrokenByDamage(Unit const* attacker, uint32 spellId)
{
    if (!HasInterruptFlag(AURA_INTERRUPT_FLAG_TAKE_DAMAGE))
        return;

    SpellInfo const* channelInfo = nullptr;
    if (Spell const* channel = GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        if (channel->GetSpellInfo()->ChannelInterruptFlags & AURA_INTERRUPT_FLAG_TAKE_DAMAGE)
            channelInfo = channel->GetSpellInfo();

    WorldPackets::CombatLog::SpellBreakLog packet;
    for (AuraApplication const* aurApp : m_interruptableAuras)
    {
        Aura const* aura = aurApp->GetBase();
        if (!(aura->GetSpellInfo()->AuraInterruptFlags & AURA_INTERRUPT_FLAG_TAKE_DAMAGE) || (spellId && aura->GetId() == spellId))
            continue;

        if (aura->GetSpellInfo() == channelInfo && aura->GetCasterGUID() == GetGUID())
            continue;

        packet.Auras.emplace_back(aura->GetId(), !aurApp->IsPositive());
    }

    RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_TAKE_DAMAGE, spellId);

    if (packet.Auras.empty())
        return;

    packet.Victim = GetGUID();
    if (attacker && (attacker != this || spellId))
        packet.Attacker = attacker->GetGUID();

    packet.SpellID = spellId;
    SendMessageToSet(packet.Write(), true);
}

float Unit::SpellHealingPctTaken(Unit* caster, SpellInfo const* spellProto, DamageEffectType damagetype) const
{
    float TakenTotalMod = 1.0f;

    // Healing taken percent
    float minval = float(GetMaxNegativeAuraModifier(SPELL_AURA_MOD_HEALING_PCT));
    if (minval)
        AddPct(TakenTotalMod, minval);

    float maxval = float(GetMaxPositiveAuraModifier(SPELL_AURA_MOD_HEALING_PCT));
    if (maxval)
        AddPct(TakenTotalMod, maxval);

    // Nourish cast
    if (spellProto->SpellFamilyName == SPELLFAMILY_DRUID && spellProto->SpellFamilyFlags[1] & 0x2000000)
    {
        // Rejuvenation, Regrowth, Lifebloom, or Wild Growth
        if (GetAuraEffect(SPELL_AURA_PERIODIC_HEAL, SPELLFAMILY_DRUID, 0x50, 0x4000010, 0))
            // increase healing by 20%
            TakenTotalMod *= 1.2f;
    }

    if (damagetype == DOT)
    {
        // Healing over time taken percent
        float minval_hot = float(GetMaxNegativeAuraModifier(SPELL_AURA_MOD_HOT_PCT));
        if (minval_hot)
            AddPct(TakenTotalMod, minval_hot);

        float maxval_hot = float(GetMaxPositiveAuraModifier(SPELL_AURA_MOD_HOT_PCT));
        if (maxval_hot)
            AddPct(TakenTotalMod, maxval_hot);
    }

    if (caster)
    {
        TakenTotalMod *= GetTotalAuraMultiplier(SPELL_AURA_MOD_HEALING_RECEIVED, [caster, spellProto](AuraEffect const* aurEff) -> bool
        {
            if (caster->GetGUID() == aurEff->GetCasterGUID() && aurEff->IsAffectingSpell(spellProto))
                return true;
            return false;
        });
    }

    return TakenTotalMod;
}

/*static*/ float Vehicle::GetSeatOrientationOffset(VehicleSeatEntry const* seatInfo, VehicleSeatAddon const* seatAddon)
{
    if (seatAddon)
        return seatAddon->SeatOrientationOffset;

    if (seatInfo && std::isfinite(seatInfo->PassengerYaw))
        return seatInfo->PassengerYaw;

    return 0.0f;
}

void Vehicle::CancelBoarding(VehicleJoinEvent* event)
{
    TC_LOG_DEBUG("entities.vehicle", "Passenger {}, board on vehicle {} cancelled", event->Passenger->GetGUID().ToString(), _me->GetGUID().ToString());

    _pendingJoinEvents.remove(event);
    event->Target = nullptr;
    _me->RemoveAurasByType(SPELL_AURA_CONTROL_VEHICLE, event->Passenger->GetGUID());
}

float Vehicle::GetSeatOrientationOffsetForPassenger(Unit const* passenger) const
{
    return GetSeatOrientationOffset(GetSeatForPassenger(passenger), GetSeatAddonForSeatOfPassenger(passenger));
}

bool Vehicle::NormalizePassengerMovementInfo(Unit const* passenger, MovementInfo& movementInfo) const
{
    SeatMap::const_iterator seat = Seats.end();

    for (SeatMap::const_iterator itr = Seats.begin(); itr != Seats.end(); ++itr)
    {
        if (itr->second.Passenger.Guid == passenger->GetGUID())
        {
            seat = itr;
            break;
        }
    }

    if (seat == Seats.end())
        return false;

    VehicleSeatEntry const* seatInfo = seat->second.SeatInfo;
    VehicleSeatAddon const* seatAddon = seat->second.SeatAddon;

    float localX = seatInfo->AttachmentOffset.X;
    float localY = seatInfo->AttachmentOffset.Y;
    float localZ = seatInfo->AttachmentOffset.Z;
    // EG - sniff-derived seat position override (see VehicleSeatAddon::AttachmentOffset)
    if (seatAddon && seatAddon->AttachmentOffset)
    {
        localX = seatAddon->AttachmentOffset->GetPositionX();
        localY = seatAddon->AttachmentOffset->GetPositionY();
        localZ = seatAddon->AttachmentOffset->GetPositionZ();
    }
    float localO = GetSeatOrientationOffset(seatInfo, seatAddon);

    // For turning seats, preserve only the passenger's local orientation.
    // Never preserve client-sent local x/y/z.
    if (seatInfo->Flags & VEHICLE_SEAT_FLAG_ALLOW_TURNING)
    {
        if (movementInfo.HasMovementFlag(MOVEMENTFLAG_ONTRANSPORT))
            localO = movementInfo.transport.pos.GetOrientation();
        else
            localO = passenger->m_movementInfo.transport.pos.GetOrientation();
    }

    localO = Position::NormalizeOrientation(localO);

    float worldX = localX;
    float worldY = localY;
    float worldZ = localZ;
    float worldO = localO;

    CalculatePassengerPosition(worldX, worldY, worldZ, &worldO);

    if (!Trinity::IsValidMapCoord(worldX, worldY, worldZ, worldO))
        return false;

    movementInfo.AddMovementFlag(MOVEMENTFLAG_ONTRANSPORT);
    movementInfo.transport.guid = GetBase()->GetGUID();
    movementInfo.transport.seat = seat->first;
    movementInfo.transport.time = 0;
    movementInfo.transport.pos.Relocate(localX, localY, localZ, localO);
    movementInfo.pos.Relocate(worldX, worldY, worldZ, worldO);

    return true;
}

void World::RecalculateScheduledEventTimes()
{
    sGameEventMgr->RecalculateScheduledEventTimes();

    // Run the event pass right away so an anchor that moved takes effect without waiting out the pending event timer
    uint32 nextGameEvent = sGameEventMgr->Update();
    m_timers[WUPDATE_EVENTS].SetInterval(nextGameEvent);
    m_timers[WUPDATE_EVENTS].Reset();

    m_NextHolidayRecalc = GetLocalHourTimestamp(GameTime::GetGameTime(), 0);
}

Unit* WorldObject::DoFindLowestHPFriendlyInRange(FriendlySearchOptions options) const
{
    std::vector<Unit*> potentialFriendlies;
    EG::AnyFriendlyUnitInObjectRangeCheck checker(this, options);
    Trinity::UnitListSearcher<EG::AnyFriendlyUnitInObjectRangeCheck> searcher(this, potentialFriendlies, checker);
    Cell::VisitAllObjects(this, searcher, options.Range);
    if (potentialFriendlies.empty())
        return nullptr;

    Unit* unit = nullptr;
    float hp = 100.f;
    Trinity::Containers::RandomShuffle(potentialFriendlies);
    for (Unit* potential : potentialFriendlies)
    {
        if (potential->GetHealthPct() < hp)
        {
            unit = potential;
            hp = unit->GetHealthPct();
        }
    }
    if (!unit)
        unit = *potentialFriendlies.begin();

    return unit;
}

void WorldObject::GetHitSpherePointFor(Position const* reference, Position const& dest, float& x, float& y, float& z) const
{
    G3D::Vector3 vReference(reference->GetPositionX(), reference->GetPositionY(), reference->GetPositionZ() + GetCollisionHeight());
    G3D::Vector3 vDest(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ());
    G3D::Vector3 contactPoint = vReference + (vDest - vReference).directionOrZero() * std::min(dest.GetExactDist(reference), GetCombatReach());

    x = contactPoint.x;
    y = contactPoint.y;
    z = contactPoint.z;
}

void WorldObject::GetNearPoint2D(WorldObject const* searcher, Position const* reference, float& x, float& y, float distance, float absAngle) const
{
    float effectiveReach = GetCombatReach();

    if (searcher)
    {
        effectiveReach += searcher->GetCombatReach();

        if (this != searcher)
        {
            float myHover = 0.0f, searcherHover = 0.0f;
            if (Unit const* unit = ToUnit())
                myHover = unit->GetHoverOffset();
            if (Unit const* searchUnit = searcher->ToUnit())
                searcherHover = searchUnit->GetHoverOffset();

            float hoverDelta = myHover - searcherHover;
            if (hoverDelta != 0.0f)
                effectiveReach = std::sqrt(std::max(effectiveReach * effectiveReach - hoverDelta * hoverDelta, 0.0f));
        }
    }

    x = reference->GetPositionX() + (effectiveReach + distance) * std::cos(absAngle);
    y = reference->GetPositionY() + (effectiveReach + distance) * std::sin(absAngle);

    Trinity::NormalizeMapCoord(x);
    Trinity::NormalizeMapCoord(y);
}

void WorldObject::GetNearPoint(WorldObject const* searcher, Position const* reference, float& x, float& y, float& z, float distance2d, float absAngle) const
{
    GetNearPoint2D(searcher, reference, x, y, distance2d, absAngle);
    z = reference->GetPositionZ();
    (searcher ? searcher : this)->UpdateAllowedPositionZ(x, y, z);

    // if detection disabled, return first point
    if (!sWorld->getBoolConfig(CONFIG_DETECT_POS_COLLISION))
        return;

    // return if the point is already in LoS
    Position destination(x, y, z);
    if (IsWithinLOSInMap(&destination, searcher))
        return;

    // remember first point
    float first_x = x;
    float first_y = y;
    float first_z = z;

    // loop in a circle to look for a point in LoS using small steps
    for (float angle = float(M_PI) / 8; angle < float(M_PI) * 2; angle += float(M_PI) / 8)
    {
        GetNearPoint2D(searcher, reference, x, y, distance2d, absAngle + angle);
        z = reference->GetPositionZ();
        (searcher ? searcher : this)->UpdateAllowedPositionZ(x, y, z);
        destination.Relocate(x, y, z);
        if (IsWithinLOSInMap(&destination, searcher))
            return;
    }

    // still not in LoS, give up and return first position found
    x = first_x;
    y = first_y;
    z = first_z;
}

bool WorldObject::IsWithinLOSInMap(Position const* reference, WorldObject const* obj, LineOfSightChecks checks, VMAP::ModelIgnoreFlags ignoreFlags) const
{
    if (!IsInMap(obj))
        return false;

    float ox, oy, oz;
    if (obj->GetTypeId() == TYPEID_PLAYER)
    {
        obj->GetPosition(ox, oy, oz);
        oz += GetCollisionHeight();
    }
    else
        obj->GetHitSpherePointFor({ reference->GetPositionX(), reference->GetPositionY(), reference->GetPositionZ() + GetCollisionHeight() }, ox, oy, oz);

    float x, y, z;
    if (GetTypeId() == TYPEID_PLAYER)
    {
        reference->GetPosition(x, y, z);
        z += GetCollisionHeight();
    }
    else
        GetHitSpherePointFor(reference, { obj->GetPositionX(), obj->GetPositionY(), obj->GetPositionZ() + obj->GetCollisionHeight() }, x, y, z);

    return GetMap()->isInLineOfSight(x, y, z, ox, oy, oz, GetPhaseMask(), checks, ignoreFlags);
}

void WorldObject::UpdateWorldZoneScript()
{
    if (GetTypeId() != TYPEID_UNIT && GetTypeId() != TYPEID_GAMEOBJECT)
        return;

    Map* map = FindMap();
    if (!map || map->Instanceable())
        return;

    if (m_zoneScript && !dynamic_cast<WorldZoneScript*>(m_zoneScript))
        return;

    if (sBattlefieldMgr->GetBattlefield(GetZoneId()) || sOutdoorPvPMgr->GetZoneScript(GetZoneId()))
        return;

    ZoneScript* zoneScript = sScriptMgr->GetWorldZoneScript(map->GetId(), GetZoneId(), GetPhaseMask());
    if (zoneScript == m_zoneScript)
        return;

    if (IsInWorld() && m_zoneScript)
    {
        if (Creature* creature = ToCreature())
            m_zoneScript->OnCreatureRemove(creature);
        else if (GameObject* gameObject = ToGameObject())
            m_zoneScript->OnGameObjectRemove(gameObject);
    }

    m_zoneScript = zoneScript;

    if (IsInWorld() && m_zoneScript)
    {
        if (Creature* creature = ToCreature())
            m_zoneScript->OnCreatureCreate(creature);
        else if (GameObject* gameObject = ToGameObject())
            m_zoneScript->OnGameObjectCreate(gameObject);
    }
}

void SmartAI::SetCombatMovement()
{
    if (!me->IsAlive() || !CanCombatMove() || !me->GetVictim())
        return;

    Optional<ChaseRange> chaseRange = _combatChaseParameters.CombatDistance ? ChaseRange(_combatChaseParameters.CombatDistance) : Optional<ChaseRange>{ };
    Optional<ChaseAngle> chaseAngle = _combatChaseParameters.CombatAngle ? ChaseAngle(_combatChaseParameters.CombatAngle) : Optional<ChaseAngle>{ };
    me->GetMotionMaster()->MoveChase(me->GetVictim(), chaseRange, chaseAngle);
}

void WorldSession::HandleGroupSwapSubGroupOpcode(WorldPackets::Party::SwapSubGroups& packet)
{
    Group* group = GetPlayer()->GetGroup();
    ObjectGuid senderGuid = GetPlayer()->GetGUID();
    if (!group || (!group->IsLeader(senderGuid) && !group->IsAssistant(senderGuid)) || !normalizePlayerName(packet.FirstTarget) || !normalizePlayerName(packet.SecondTarget))
    {
        SendPartyResult(PARTY_OP_SWAP, "", ERR_GROUP_SWAP_FAILED);
        return;
    }

    if (!group->SwapMembersGroups(sCharacterCache->GetCharacterGuidByName(packet.FirstTarget), sCharacterCache->GetCharacterGuidByName(packet.SecondTarget)))
        SendPartyResult(PARTY_OP_SWAP, "", ERR_GROUP_SWAP_FAILED);
}

bool WorldSession::NormalizeTransportMovementInfo(Unit* mover, MovementInfo& movementInfo)
{
    Player* plrMover = mover->ToPlayer();

    if (movementInfo.HasMovementFlag(MOVEMENTFLAG_ONTRANSPORT))
    {
        Transport* transport = nullptr;
        Transport* currentTransport = plrMover ? plrMover->GetTransport() : nullptr;

        if (plrMover)
        {
            transport = plrMover->GetMap()->GetTransport(movementInfo.transport.guid);

            if (!transport && currentTransport && currentTransport->GetGUID() == movementInfo.transport.guid)
                transport = currentTransport;
        }
        else if (Transport* moverTransport = mover->GetTransport())
        {
            if (moverTransport->GetGUID() == movementInfo.transport.guid)
            {
                movementInfo.transport.guid = moverTransport->GetGUID();
                movementInfo.transport.pos.Relocate(mover->GetTransOffsetX(), mover->GetTransOffsetY(), mover->GetTransOffsetZ());

                float wx = movementInfo.transport.pos.GetPositionX();
                float wy = movementInfo.transport.pos.GetPositionY();
                float wz = movementInfo.transport.pos.GetPositionZ();
                float wo = movementInfo.transport.pos.GetOrientation();
                moverTransport->CalculatePassengerPosition(wx, wy, wz, &wo);
                if (!Trinity::IsValidMapCoord(wx, wy, wz, wo))
                    return false;

                movementInfo.pos.Relocate(wx, wy, wz, wo);
                return true;
            }
        }

        float localX = movementInfo.transport.pos.GetPositionX();
        float localY = movementInfo.transport.pos.GetPositionY();
        float localZ = movementInfo.transport.pos.GetPositionZ();

        // Reject bogus transport offsets before changing transport membership.
        if (std::fabs(localX) > 75.0f || std::fabs(localY) > 75.0f || std::fabs(localZ) > 75.0f)
            return false;

        if (transport)
        {
            float worldX = movementInfo.transport.pos.GetPositionX();
            float worldY = movementInfo.transport.pos.GetPositionY();
            float worldZ = movementInfo.transport.pos.GetPositionZ();
            float worldO = movementInfo.transport.pos.GetOrientation();

            transport->CalculatePassengerPosition(worldX, worldY, worldZ, &worldO);

            // Reject invalid derived world coordinates before changing transport membership.
            if (!Trinity::IsValidMapCoord(worldX, worldY, worldZ, worldO))
                return false;

            if (plrMover)
            {
                if (!currentTransport)
                    transport->AddPassenger(plrMover);
                else if (currentTransport != transport)
                {
                    currentTransport->RemovePassenger(plrMover);
                    transport->AddPassenger(plrMover);
                }
            }

            movementInfo.transport.guid = transport->GetGUID();
            movementInfo.pos.Relocate(worldX, worldY, worldZ, worldO);
        }
        else
        {
            // No server-side Transport object for this GUID.
            // This can still be a non-map GAMEOBJECT_TYPE_TRANSPORT, so preserve that behavior.
            bool validGameObjectTransport = false;

            if (GameObject* go = mover->GetMap()->GetGameObject(movementInfo.transport.guid))
                validGameObjectTransport = go->GetGoType() == GAMEOBJECT_TYPE_TRANSPORT;

            if (plrMover && currentTransport && currentTransport->GetGUID() != movementInfo.transport.guid)
                currentTransport->RemovePassenger(plrMover);

            if (!validGameObjectTransport)
            {
                movementInfo.RemoveMovementFlag(MOVEMENTFLAG_ONTRANSPORT);
                movementInfo.transport.Reset();
            }
        }
    }
    else if (plrMover && plrMover->GetTransport())
    {
        plrMover->GetTransport()->RemovePassenger(plrMover);
        movementInfo.transport.Reset();
    }

    return true;
}

bool Channel::CanSpeak(ObjectGuid const& guid) const
{
    PlayerContainer::const_iterator itr = _playersStore.find(guid);
    return itr != _playersStore.end() && !itr->second.IsMuted();
}

void Channel::SayRemote(std::string const& senderName, std::string const& what, uint8 chatTag) const
{
    if (what.empty() || senderName.empty())
        return;

    ObjectGuid const senderGuid = ObjectGuid::Create<HighGuid::Player>(CROSS_REALM_CHAT_SENDER_GUID);

    auto builder = [&](WorldPacket& data, LocaleConstant locale)
    {
        LocaleConstant localeIdx = sWorld->GetAvailableDbcLocale(locale);

        WorldPackets::Chat::Chat packet;
        packet.Initialize(CHAT_MSG_CHANNEL, LANG_UNIVERSAL, nullptr, nullptr, what, 0, GetName(localeIdx), DEFAULT_LOCALE);
        packet.SenderGUID = senderGuid;
        packet.TargetGUID = senderGuid;
        packet.SetRemoteSender(senderName);
        packet.ChatTag = chatTag;

        packet.Write();

        data = packet.Move();
    };

    // Inlined rather than SendToAll, that template is only defined in Channel.cpp
    Trinity::LocalizedPacketDo<decltype(builder)> localizer(builder);
    for (PlayerContainer::value_type const& member : _playersStore)
        if (Player* player = ObjectAccessor::FindConnectedPlayer(member.first))
            localizer(player);
}

void WorldSession::SendWorldChannelInvite()
{
    if (_worldChatInvited || !sWorld->getBoolConfig(CONFIG_WORLD_CHAT))
        return;

    _worldChatInvited = true;

    Player* player = GetPlayer();
    if (!player || !player->IsInWorld())
        return;

    player->m_Events.AddEventAtOffset([player]
    {
        for (Channel* channel : player->GetJoinedChannels())
            if (Channel::IsWorldChat(channel->GetName()))
                return;

        WorldPackets::Channel::ChannelNotify notify;
        notify.Type = CHAT_INVITE_NOTICE;
        notify._Channel = std::string(WORLD_CHAT);
        notify.SenderGuid = ObjectGuid::Create<HighGuid::Player>(WORLD_CHAT_INVITER_GUID);
        player->GetSession()->SendPacket(notify.Write());
    }, 5s);
}

void InstanceMap::PermBindPlayers(std::vector<ObjectGuid> const& players)
{
    InstanceSave* save = sInstanceSaveMgr->GetInstanceSave(GetInstanceId());
    if (!save)
    {
        Map* selfLookup = sMapMgr->FindMap(GetId(), GetInstanceId());
        uint32 groupBoundInstanceId = 0;
        for (MapRefManager::iterator itr = m_mapRefManager.begin(); itr != m_mapRefManager.end(); ++itr)
        {
            Player* player = itr->GetSource();
            if (player->IsGameMaster())
                continue;

            if (Group* group = player->GetGroup())
                if (InstanceGroupBind* bind = group->GetBoundInstance(this))
                    if (bind->save)
                        groupBoundInstanceId = bind->save->GetInstanceId();

            break;
        }

        InstanceScript const* script = GetInstanceScript();
        TC_LOG_ERROR("maps", "Cannot bind players to instance map (Name: {}, Entry: {}, Difficulty: {}, ID: {}) because no instance save is available! [players: {}, self-lookup: {}, group-bound-instance: {}, save-under-group-bind: {}, encounters: {}]", GetMapName(), GetId(), static_cast<uint32>(GetDifficultyID()), GetInstanceId(), GetPlayersCountExceptGMs(), selfLookup == this ? "self" : (selfLookup ? "other-map" : "null"), groupBoundInstanceId, groupBoundInstanceId ? (sInstanceSaveMgr->GetInstanceSave(groupBoundInstanceId) ? "present" : "missing") : "n/a", script ? script->GetEncounterStateNames() : "no-script");
        return;
    }

    for (ObjectGuid const& guid : players)
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(guid);
        if (!player)
            continue;

        InstancePlayerBind* bind = player->GetBoundInstance(save->GetMapId(), save->GetDifficultyID());
        if (bind && bind->perm)
        {
            if (bind->save && bind->save->GetInstanceId() != save->GetInstanceId())
            {
                TC_LOG_ERROR("maps", "Player ({}, Name: {}) is in instance map (Name: {}, Entry: {}, Difficulty: {}, ID: {}) that is being bound, but already has a save for the map on ID {}!", player->GetGUID().ToString(), player->GetName(), GetMapName(), save->GetMapId(), static_cast<uint32>(save->GetDifficultyID()), save->GetInstanceId(), bind->save->GetInstanceId());
            }
            else if (!bind->save)
            {
                TC_LOG_ERROR("maps", "Player ({}, Name: {}) is in instance map (Name: {}, Entry: {}, Difficulty: {}, ID: {}) that is being bound, but already has a bind (without associated save) for the map!", player->GetGUID().ToString(), player->GetName(), GetMapName(), save->GetMapId(), static_cast<uint32>(save->GetDifficultyID()), save->GetInstanceId());
            }
        }
        else
        {
            player->BindToInstance(save, true);
            WorldPacket data(SMSG_INSTANCE_SAVE_CREATED, 4);
            data << uint32(0);
            player->SendDirectMessage(&data);
            player->GetSession()->SendCalendarRaidLockoutAdded(save);

            // if group leader is in instance, group also gets bound
            if (Group* group = player->GetGroup())
                if (group->GetLeaderGUID() == player->GetGUID())
                    group->BindToInstance(save, true);
        }
    }
}

void InstanceMap::UpdateEntrySnapshot()
{
    _entryPlayerCount = GetPlayersCountExceptGMs();
    _entryEncounterInProgress = i_data && i_data->IsEncounterInProgress();
}

void InstanceSaveManager::HandleInstanceMapEvent(InstanceMapEvent&& event)
{
    if (!sMapMgr->IsUpdatingMaps())
    {
        ProcessInstanceMapEvent(event);
        return;
    }

    std::lock_guard<std::mutex> lock(_instanceMapEventsLock);
    _instanceMapEvents.push_back(std::move(event));
}

void InstanceSaveManager::ProcessInstanceMapEvents()
{
    std::vector<InstanceMapEvent> events;
    {
        std::lock_guard<std::mutex> lock(_instanceMapEventsLock);
        events.swap(_instanceMapEvents);
    }

    for (InstanceMapEvent const& event : events)
        ProcessInstanceMapEvent(event);
}

void InstanceSaveManager::ProcessInstanceMapEvent(InstanceMapEvent const& event)
{
    switch (event.Type)
    {
        case INSTANCE_MAP_EVENT_PLAYER_LEFT:
            if (Map* map = sMapMgr->FindMap(event.MapId, event.InstanceId))
                if (InstanceMap* instanceMap = map->ToInstanceMap())
                    instanceMap->SetResetSchedule(true);
            UnloadInstanceSave(event.InstanceId);
            break;
        case INSTANCE_MAP_EVENT_NORMAL_RESET_TIME:
            if (InstanceSave* save = GetInstanceSave(event.InstanceId))
                if (save->GetResetTime() < event.ResetTime)
                    save->SetResetTime(event.ResetTime);
            break;
        case INSTANCE_MAP_EVENT_PERM_BIND:
        {
            Map* map = sMapMgr->FindMap(event.MapId, event.InstanceId);
            if (InstanceMap* instanceMap = map ? map->ToInstanceMap() : nullptr)
                instanceMap->PermBindPlayers(event.Players);
            else
                TC_LOG_ERROR("maps", "InstanceSaveManager::ProcessInstanceMapEvent: map {} instance {} is not loaded, {} players were not bound", event.MapId, event.InstanceId, event.Players.size());
            break;
        }
        case INSTANCE_MAP_EVENT_PENDING_BIND:
            if (Player* player = ObjectAccessor::FindConnectedPlayer(event.PlayerGuid))
            {
                if (player->GetPendingBindId() == event.InstanceId)
                {
                    player->BindToInstance();
                    player->SetPendingBind(0, 0);
                }
            }
            break;
        default:
            break;
    }
}

void InstanceScript::EnforceItemLevelCap()
{
    AccessRequirement const* ar = sObjectMgr->GetAccessRequirement(instance->GetId(), instance->GetDifficultyID());
    if (!ar || !ar->item_level_max)
        return;

    std::vector<Player*> violators;
    for (MapReference const& ref : instance->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && player->GetAverageItemLevel() > float(ar->item_level_max))
                violators.push_back(player);

    for (Player* player : violators)
    {
        TC_LOG_INFO("scripts", "InstanceScript: removing {} from map {} instance {}, average item level {} exceeds the cap of {}.",
            player->GetName(), instance->GetId(), instance->GetInstanceId(), uint32(std::ceil(player->GetAverageItemLevel())), ar->item_level_max);

        ChatHandler(player->GetSession()).PSendSysMessage(LANG_INSTANCE_ILVL_MAX, ar->item_level_max, uint32(std::ceil(player->GetAverageItemLevel())));
        player->TeleportTo(player->m_homebindMapId, player->m_homebindX, player->m_homebindY, player->m_homebindZ, 0.0f);
    }
}

void InstanceScript::ForceRespawnQueuedCreaturesByEntry(std::vector<uint32> const& entries)
{
    std::vector<RespawnInfo const*> respawnData;
    instance->GetRespawnInfo(respawnData, SPAWN_TYPEMASK_CREATURE);
    for (RespawnInfo const* info : respawnData)
    {
        bool matched = false;
        for (uint32 entry : entries)
            if (info->entry == entry) { matched = true; break; }
        if (!matched)
            continue;

        bool aliveExists = false;
        std::vector<Creature*> deadCopies;
        auto bounds = instance->GetCreatureBySpawnIdStore().equal_range(info->spawnId);
        for (auto itr = bounds.first; itr != bounds.second; ++itr)
        {
            Creature* creature = itr->second;
            if (!creature)
                continue;
            if (creature->IsAlive())
                aliveExists = true;
            else
                deadCopies.push_back(creature);
        }

        for (Creature* creature : deadCopies)
            creature->RemoveCorpse(false, true);

        if (!aliveExists)
            instance->Respawn(info->type, info->spawnId);
    }
}

void MapInstanced::DestroyPendingInstances()
{
    for (uint32 instanceId : _pendingDestroys)
    {
        InstancedMaps::iterator itr = m_InstancedMaps.find(instanceId);
        if (itr != m_InstancedMaps.end())
            DestroyInstance(itr);
    }

    _pendingDestroys.clear();
}
