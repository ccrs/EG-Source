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
#include "AnticheatMgr.h"
#include "Channel.h"
#include "ChannelMgr.h"
#include "Chat.h"
#include "CrossRealmChatMgr.h"
#include "CustomFunctions.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "Item.h"
#include "Language.h"
#include "Mail.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Util.h"
#include "World.h"
#include "WorldSession.h"
#include <unordered_set>


class EG_AccountSpells : public PlayerScript
{
    public:
        EG_AccountSpells() : PlayerScript("EG_AccountSpells") { }

        void OnLevelChanged(Player* player, uint8/* oldLevel*/) override
        {
            if (!player->HasCustomFlag(CustomFlagsIndex::CUSTOM_ACCOUNT_RIDING, CustomFlags::CUSTOM_FLAG_ACCOUNT_RIDING_ACTIVE)
                || (player->HasSpell(34091) /*Artisan Riding (Artisan)*/ && player->HasSpell(54197) /*Cold Weather Flying (Passive)*/)  // Lets try to be efficient here...
            )
                return;

            uint32 playerAccountID = player->GetSession()->GetAccountId();
            CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_EXISTING_CHARACTER_SPELLS);
            stmt->setUInt32(0, playerAccountID);
            stmt->setUInt32(1, player->GetGUID().GetCounter());

            player->GetSession()->GetQueryProcessor().AddCallback(CharacterDatabase.AsyncQuery(stmt)
                .WithPreparedCallback([guid = player->GetGUID()](PreparedQueryResult resultCharacterSpells)
            {
                if (!resultCharacterSpells)
                    return;

                Player* player = ObjectAccessor::FindPlayer(guid);
                if (!player)
                    return;

                std::unordered_set<uint32> spellIds;
                do
                {
                    Field* fields = resultCharacterSpells->Fetch();
                    uint32 spellId = fields[0].GetUInt32();
                    spellIds.insert(spellId);
                }
                while (resultCharacterSpells->NextRow());

                bool searchForRiding = player->HasCustomFlag(CustomFlagsIndex::CUSTOM_ACCOUNT_RIDING, CustomFlags::CUSTOM_FLAG_ACCOUNT_RIDING_ACTIVE);
                for (uint32 spellId : spellIds)
                {
                    SpellInfo const* relatedInfo = sSpellMgr->GetSpellInfo(spellId);
                    if (!relatedInfo)
                        continue;
                    if (searchForRiding)
                    {
                        switch (relatedInfo->Id)
                        {
                            case 33388: // Apprentice Riding (Apprentice)
                            case 5784: // Felsteed (Summon)
                            case 13819: // Warhorse (Summon)
                            case 34769: // Summon Warhorse (Summon)
                                if (player->GetLevel() >= 20)
                                    player->LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                                break;
                            case 33391: // Journeyman Riding (Journeyman)
                            case 23161: // Dreadsteed (Summon)
                            case 23214: // Charger (Summon)
                            case 34767: // Summon Charger (Summon)
                            case 48778: // Acherus Deathcharger (Summon)
                                if (player->GetLevel() >= 40)
                                    player->LearnSpell(33391, false); // Journeyman Riding (Journeyman)
                                else if (player->GetLevel() >= 20)
                                    player->LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                                break;
                            case 34090: // Expert Riding (Expert)
                            case 33943: // Flight Form (Shapeshift)
                                if (player->GetLevel() >= 60)
                                    player->LearnSpell(34090, false); // Expert Riding (Expert)
                                else if (player->GetLevel() >= 40)
                                    player->LearnSpell(33391, false); // Journeyman Riding (Journeyman)
                                else if (player->GetLevel() >= 20)
                                    player->LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                                break;
                            case 34091: // Artisan Riding (Artisan)
                            case 40120: // Swift Flight Form (Shapeshift)
                                if (player->GetLevel() >= 70)
                                    player->LearnSpell(34091, false);
                                else if (player->GetLevel() >= 60)
                                    player->LearnSpell(34090, false); // Expert Riding (Expert)
                                else if (player->GetLevel() >= 40)
                                    player->LearnSpell(33391, false); // Journeyman Riding (Journeyman)
                                else if (player->GetLevel() >= 20)
                                    player->LearnSpell(33388, false); // Apprentice Riding (Apprentice)
                                break;
                            case 54197: // Cold Weather Flying (Passive)
                                if (player->GetLevel() >= 68)
                                    player->LearnSpell(relatedInfo->Id, false);
                                break;
                        }
                    }
                }
            }));
        }
};

class EG_WorldChat : public PlayerScript
{
    public:

        EG_WorldChat() : PlayerScript("EG_WorldChat") { }

        using PlayerScript::OnChat;

        void OnChat(Player* player, uint32 /*type*/, uint32 lang, std::string& msg, Channel* channel) override
        {
            if (sWorld->getBoolConfig(CONFIG_WORLD_CHAT) && lang != LANG_ADDON && Channel::IsWorldChat(channel->GetName()))
            {
                if (!player->isGMChat())
                {
                    std::string tags = Trinity::StringFormat("[{}]", player->GetTeamId() == TeamId::TEAM_ALLIANCE ? "|cff3399FFA|r" : "|cffCC0000H|r");

                    // EG - Hardcore
                    if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE))
                        tags += "[|cffFF7D0AHC|r]";

                    msg = Trinity::StringFormat("{} {}", tags, msg);
                }

                if (channel->CanSpeak(player->GetGUID()))
                    sCrossRealmChatMgr->Publish(channel->GetName(), player->GetName(), player->GetClass(), player->GetChatTag(), msg);
            }
        }
};

class EG_XPRate : public PlayerScript
{
    public:
        EG_XPRate() : PlayerScript("EG_XPRate") { }

        void OnGiveXP(Player* player, uint32& amount, Unit* /*unit*/) override
        {
            if (player->GetClass() == CLASS_DEATH_KNIGHT && player->GetMapId() == 609 && !player->IsGameMaster() && !player->HasSpell(50977))
                return;
            uint16 storedValue = player->GetCustomFlags(CustomFlagsIndex::CUSTOM_XPRATE_FLAGS);
            if (storedValue > CustomFlags::CUSTOM_FLAG_XPRATE_1)
            {
                uint8 index = 0;
                for (index = 0; index < 5; index++)
                    if (storedValue & (1 << index))
                        break;

                uint32 baseAmount = amount;
                amount *= ++index;

                if (!sWorld->getBoolConfig(CONFIG_MILESTONE_REWARDS) || player->IsMaxLevel())
                    return;

                uint32 levelXp = sObjectMgr->GetXPForLevel(player->GetLevel());
                if (!levelXp)
                    return;

                uint32 credit = player->GetCustomFlags(CustomFlagsIndex::CUSTOM_XPRATE_CREDIT) + uint32((uint64(amount - baseAmount) * 1000 + levelXp / 2) / levelXp);
                player->SetCustomFlags(CustomFlagsIndex::CUSTOM_XPRATE_CREDIT, CustomFlags(credit > 0xFFFF ? 0xFFFF : credit));
            }
        }
};

static void SendRewardMail(Player* player, std::string const& subject, std::string const& body, uint32 money, uint32 itemId, uint32 itemCount)
{
    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    MailDraft draft(subject, body);
    draft.AddMoney(money);
    for (uint32 i = 0; i < itemCount; ++i)
    {
        if (Item* item = Item::CreateItem(itemId, 1, player))
        {
            item->SetBinding(true);
            item->SaveToDB(trans);
            draft.AddItem(item);
        }
    }
    draft.SendMailTo(trans, player, MailSender(MAIL_NORMAL, 0, MAIL_STATIONERY_GM));
    CharacterDatabase.CommitTransaction(trans);
}

enum MilestoneRewardMisc
{
    MILESTONE_LEVEL_STEP = 20,
    MILESTONE_BAG_LEVEL_FIRST = 10,
    MILESTONE_BAG_LEVEL_SECOND = 20,
    ITEM_MILESTONE_BAG = 38145
};

class EG_LevelMilestones : public PlayerScript
{
    public:
        EG_LevelMilestones() : PlayerScript("EG_LevelMilestones") { }

        void OnLevelChanged(Player* player, uint8 /*oldLevel*/) override
        {
            if (!sWorld->getBoolConfig(CONFIG_MILESTONE_REWARDS))
                return;

            if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE))
                return;

            uint8 level = player->GetLevel();
            GrantBag(player, level);

            if (level >= 20 && level <= 80 && level % MILESTONE_LEVEL_STEP == 0)
                GrantMilestone(player, level);
        }

    private:
        static void GrantBag(Player* player, uint8 level)
        {
            if (level != MILESTONE_BAG_LEVEL_FIRST && level != MILESTONE_BAG_LEVEL_SECOND)
                return;

            SendRewardMail(player, Trinity::StringFormat("Leveling milestone reached: Level {}", level), "Some extra bag space to help you on your way.", 0, ITEM_MILESTONE_BAG, 1);

            ChatHandler handler(player->GetSession());
            handler.PSendSysMessage(LANG_MILESTONE_REWARD, uint32(level));
        }

        static void GrantMilestone(Player* player, uint8 level)
        {
            uint8 tierIndex = uint8(level / MILESTONE_LEVEL_STEP - 1);
            CustomFlags claimFlag = CustomFlags(CUSTOM_FLAG_MILESTONE_REWARD_20 << tierIndex);
            if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_MILESTONE_REWARD, claimFlag))
                return;

            uint32 credit = player->GetCustomFlags(CustomFlagsIndex::CUSTOM_XPRATE_CREDIT);

            uint8 startLevel = player->GetClass() == CLASS_DEATH_KNIGHT ? uint8(sWorld->getIntConfig(CONFIG_START_DEATH_KNIGHT_PLAYER_LEVEL)) : uint8(sWorld->getIntConfig(CONFIG_START_PLAYER_LEVEL));
            uint8 bracketStart = level - MILESTONE_LEVEL_STEP > startLevel ? uint8(level - MILESTONE_LEVEL_STEP) : startLevel;
            if (bracketStart >= level)
                return;

            player->SetCustomFlags(CustomFlagsIndex::CUSTOM_XPRATE_CREDIT, CustomFlags::CUSTOM_FLAG_NONE);

            uint32 share = credit / (uint32(level - bracketStart) * 10);
            if (share > 100)
                share = 100;

            if (share < 10)
                return;

            uint32 money = 0;

            switch (level)
            {
                case 20:
                    money = 5 * GOLD;
                    break;
                case 40:
                    money = 60 * GOLD;
                    break;
                case 60:
                    money = 100 * GOLD;
                    break;
                case 80:
                    money = 250 * GOLD;
                    break;
                default:
                    return;
            }

            money = money * share / 100;

            player->AddCustomFlag(CustomFlagsIndex::CUSTOM_MILESTONE_REWARD, claimFlag);

            SendRewardMail(player, Trinity::StringFormat("Leveling milestone reached: Level {}", level), "Small token of appreciation for your leveling efforts.", money, 0, 0);

            ChatHandler handler(player->GetSession());
            handler.PSendSysMessage(LANG_MILESTONE_REWARD, uint32(level));
        }
};

class EG_Hardcore : public PlayerScript
{
    public:
        EG_Hardcore() : PlayerScript("EG_Hardcore") { }

        void OnLogin(Player* player, bool /*firstLogin*/) override
        {
            ChatHandler handler(player->GetSession());

            if (!player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE))
            {
                if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_COMPLETED))
                    handler.SendSysMessage("|cffff8000This character was levelled to max level in Hardcore mode.|r");
                else if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_RETIRED))
                    handler.SendSysMessage("|cffff8000This character fell in Hardcore mode and abandoned the run.|r");

                return;
            }

            if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_DEAD))
            {
                if (player->IsAlive())
                    player->setDeathState(JUST_DIED);

                EG::SendHardcoreDeathMessage(player);
            }
            else
            {
                handler.SendSysMessage("|cffff8000Hardcore mode is active on this character: death is permanent.|r");
                AnnounceGracePeriod(player, handler);
            }
        }

        void OnLevelChanged(Player* player, uint8 /*oldLevel*/) override
        {
            if (!player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_ACTIVE)
                || player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, CustomFlags::CUSTOM_FLAG_HARDCORE_DEAD))
                return;

            if (player->GetLevel() % 10 == 0)
                GrantMilestone(player, player->GetLevel());

            if (player->GetLevel() >= sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL))
            {
                ChatHandler handler(player->GetSession());
                AnnounceGracePeriod(player, handler);
            }
        }

    private:
        static void AnnounceGracePeriod(Player* player, ChatHandler& handler)
        {
            uint32 secondsLeft = player->GetHardcoreGraceSecondsLeft();
            if (!secondsLeft)
                return;

            handler.SendSysMessage("|cffff0000=== HARDCORE: ONE-TIME CHOICE ===|r");
            handler.PSendSysMessage("You reached max level in Hardcore mode. For the next |cffffffff%s|r of played time you may retire Hardcore on this character.",
                secsToTimeString(secondsLeft, TimeFormat::ShortText).c_str());
            handler.SendSysMessage("Retiring keeps a permanent record that you levelled this character in Hardcore, unlocks every other character setting and returns you to regular play.");
            handler.SendSysMessage("To retire Hardcore now, type: |cffffffff.settings hardcore|r");
            handler.SendSysMessage("|cffff0000If you let this time run out, Hardcore stays on this character: the only way out then is to fall and abandon the run, which is recorded as a failed run.|r");
        }

        static void GrantMilestone(Player* player, uint8 tier)
        {
            uint32 money = 0;
            uint32 itemId = 0;
            uint32 itemCount = 0;
            uint32 spellId = 0;

            switch (tier)
            {
                case 10:
                    money = 1 * GOLD;
                    break;
                case 20:
                    money = 25000;
                    break;
                case 30:
                    money = 5 * GOLD;
                    itemId = 21841; // Netherweave Bag
                    itemCount = 2;
                    break;
                case 40:
                    money = 25 * GOLD;
                    itemId = 28788; // Tabard of the Protector
                    itemCount = 1;
                    break;
                case 50:
                    money = 50 * GOLD;
                    itemId = 21841; // Netherweave Bag
                    itemCount = 2;
                    break;
                case 60:
                    money = 125 * GOLD;
                    break;
                case 70:
                    money = 250 * GOLD;
                    spellId = 63318; // Summon Murkimus the Gladiator
                    break;
                case 80:
                    money = 500 * GOLD;
                    spellId = 51412; // Big Battle Bear
                    break;
                default:
                    return;
            }

            CustomFlags rewardFlag = CustomFlags(CUSTOM_FLAG_HARDCORE_REWARD_10 << (tier / 10 - 1));
            if (player->HasCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, rewardFlag))
                return;

            player->AddCustomFlag(CustomFlagsIndex::CUSTOM_HARDCORE, rewardFlag);

            SendRewardMail(player, Trinity::StringFormat("Hardcore Milestone: Level {}", tier), "Your dedication to the one-life journey has been noticed. Take these supplies and press on.", money, itemId, itemCount);

            if (spellId)
                player->LearnSpell(spellId, false);

            ChatHandler handler(player->GetSession());
            if (tier == 80)
                handler.PSendSysMessage(LANG_HARDCORE_MILESTONE_FINAL, uint32(tier));
            else
                handler.PSendSysMessage(LANG_HARDCORE_MILESTONE, uint32(tier), uint32(tier) + 10);
        }
};

class EG_AutoLearn : public PlayerScript
{
    public:
        EG_AutoLearn() : PlayerScript("EG_AutoLearn") { }

        void OnFreeTalentPointsChanged(Player* player, uint32 /*points*/) override
        {
            LearnIfActive(player);
        }

        void OnLevelChanged(Player* player, uint8 /*oldLevel*/) override
        {
            LearnIfActive(player);
        }

        void OnLogin(Player* player, bool /*firstLogin*/) override
        {
            LearnIfActive(player);
        }

    private:
        static void LearnIfActive(Player* player)
        {
            if (player->IsInWorld() && player->HasCustomFlag(CustomFlagsIndex::CUSTOM_AUTO_LEARN, CustomFlags::CUSTOM_FLAG_AUTO_LEARN_ACTIVE))
                EG::LearnClassSpells(player);
        }
};

class EG_AnticheatPlayerScript : public PlayerScript
{
    public:
        EG_AnticheatPlayerScript() : PlayerScript("EG_AnticheatPlayerScript") { }

        void OnLogin(Player* player, bool /*firstLogin*/) override
        {
            sAnticheatMgr->HandlePlayerLogin(player);
        }

        void OnLogout(Player* player) override
        {
            sAnticheatMgr->HandlePlayerLogout(player);
        }
};

class EG_TaxiNodeAreaDiscovery : public PlayerScript
{
    public:
        EG_TaxiNodeAreaDiscovery() : PlayerScript("EG_TaxiNodeAreaDiscovery") { }

        void OnUpdateArea(Player* player, uint32 newArea) override
        {
            if (!player->IsAlive() || player->IsInFlight())
                return;

            AreaTableEntry const* area = sAreaTableStore.LookupEntry(newArea);
            if (!area)
                return;

            bool discovered = false;
            for (uint32 areaId : { newArea, area->ParentAreaID })
            {
                for (auto const& [_, nodeTeam] : sObjectMgr->GetTaxiNodeAreas(areaId))
                {
                    if (nodeTeam.second && nodeTeam.second != player->GetTeam())
                        continue;

                    if (player->m_taxi.IsTaximaskNodeKnown(nodeTeam.first) || sTaxiNodesStore.AssertEntry(nodeTeam.first)->ContinentID != player->GetMapId())
                        continue;

                    player->GetSession()->SendDiscoverNewTaxiNode(nodeTeam.first);
                    discovered = true;
                }
            }

            if (discovered)
                player->SendTaxiNodeStatusMultiple();
        }
};

void AddSC_EG_player_scripts()
{
    new EG_AccountSpells();
    if (sWorld->getBoolConfig(CONFIG_WORLD_CHAT))
        new EG_WorldChat();
    new EG_XPRate();
    new EG_LevelMilestones();
    new EG_Hardcore();
    new EG_AutoLearn();
    if (sWorld->getBoolConfig(CONFIG_ANTICHEAT_ENABLE))
        new EG_AnticheatPlayerScript();
    new EG_TaxiNodeAreaDiscovery();
}
