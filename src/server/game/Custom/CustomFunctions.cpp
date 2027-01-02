#include "CustomFunctions.h"
#include "AuctionHouseBotSeller.h"
#include "InstanceSaveMgr.h"
#include "InstanceScript.h"
#include "BattlefieldMgr.h"
#include "CellImpl.h"
#include "Channel.h"
#include "ChannelMgr.h"
#include "CharacterCache.h"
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
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SmartAI.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
#include "SpellPackets.h"
#include "TemporarySummon.h"
#include "TradeData.h"
#include "Transport.h"
#include "Unit.h"
#include "UpdateData.h"
#include "Vehicle.h"
#include "VehicleDefines.h"
#include "World.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <G3D/Vector3.h>
#include <algorithm>
#include <unordered_set>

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

void ChannelMgr::JoinSystemChannel(Player* player, uint32 channelId, AreaTableEntry const* zoneEntry)
{
    std::lock_guard<std::mutex> lock(_channelsLock);
    GetSystemChannel(channelId, zoneEntry)->JoinChannel(player);
}

void ChannelMgr::LeaveSystemChannel(Player* player, Channel* channel, bool send /*= true*/, bool suspend /*= false*/)
{
    std::lock_guard<std::mutex> lock(_channelsLock);
    channel->LeaveChannel(player, send, suspend);
    player->LeftChannel(channel);
    LeftChannel(channel->GetChannelId(), channel->GetZoneEntry());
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

template <class T>
void Player::GetSpellModValues(SpellInfo const* spellInfo, SpellModOp op, Spell* spell, T base, int32* flat, float* pct) const
{
    *flat = 0;
    *pct = 1.0f;

    auto calculateSpellMod = [&](SpellModifier* mod)
    {
        switch (mod->type)
        {
            case SPELLMOD_FLAT:
                *flat += mod->value;
                break;
            case SPELLMOD_PCT:
                // special case (skip > 10sec spell casts for instant cast setting)
                if (op == SPELLMOD_CASTING_TIME && mod->value <= -100 && base >= T(10000))
                    return;
                else if (!Player::HasSpellModApplied(mod, spell))
                {
                    // Special case for Surge of Light, do not apply critical chance reduction if others mods was not applied (i.e. procs while casting another spell)
                    // (Surge of Light is the only PCT_MOD on critical chance)
                    if (op == SPELLMOD_CRITICAL_CHANCE)
                        return;
                    // Special case for Backdraft: do not apply GCD reduction if cast time reduction was not applied (i.e. when Backlash is consumed first).
                    // (Backdraft is the only PCT_MOD on global cooldown)
                    else if (op == SPELLMOD_GLOBAL_COOLDOWN)
                        return;
                }

                *pct += CalculatePct(1.0f, mod->value);
                break;
        }

        Player::ApplyModToSpell(mod, spell);
    };

    // Drop charges for triggering spells instead of triggered ones
    if (m_spellModTakingSpell)
        spell = m_spellModTakingSpell;

    SpellModifier* chargedMod = nullptr;
    for (SpellModifier* mod : m_spellMods[op])
    {
        if (!IsAffectedBySpellmod(spellInfo, mod, spell))
            continue;

        if (mod->ownerAura->IsUsingCharges())
        {
            if (!chargedMod || (chargedMod->ownerAura->GetSpellInfo()->Priority < mod->ownerAura->GetSpellInfo()->Priority))
                chargedMod = mod;
            continue;
        }

        calculateSpellMod(mod);
    }

    if (chargedMod)
        calculateSpellMod(chargedMod);
}

template TC_GAME_API void Player::GetSpellModValues(SpellInfo const* spellInfo, SpellModOp op, Spell* spell, int32 base, int32* flat, float* pct) const;
template TC_GAME_API void Player::GetSpellModValues(SpellInfo const* spellInfo, SpellModOp op, Spell* spell, uint32 base, int32* flat, float* pct) const;
template TC_GAME_API void Player::GetSpellModValues(SpellInfo const* spellInfo, SpellModOp op, Spell* spell, float base, int32* flat, float* pct) const;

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

bool Player::HasPendingCharmUpdate() const
{
    return _changesMask.GetBit(UNIT_FIELD_CHARM);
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

    if (sBattlefieldMgr->GetBattlefieldToZoneId(GetZoneId()) || sOutdoorPvPMgr->GetZoneScript(GetZoneId()))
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
