-- Instances and Raids
DELETE FROM `disables` WHERE (`sourceType` = 2) AND (`entry` IN (249,603,624,631,632,649,650,658,668,724));
DELETE FROM `disables` WHERE (`sourceType` = 8) AND (`entry` IN (249,603,624,631,632,649,650,658,668,724));
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(2, 249, 3, '', '', "Onyxia\'s Lair"),
(2, 603, 3, '', '', 'Ulduar'),
(2, 631, 15, '', '', 'Icecrown Citadel'),
(2, 632, 3, '', '', 'The Forge of Souls'),
(2, 649, 15, '', '', 'Trial of the Crusader'),
(2, 650, 3, '', '', 'Trial of the Champion'),
(2, 658, 3, '', '', 'Pit of Saron'),
(2, 668, 3, '', '', 'Halls of Reflection'),
(2, 724, 15, '', '', 'Ruby Sanctum'),
(8, 249, 3, '', '', "Onyxia\'s Lair"),
(8, 603, 3, '', '', 'Ulduar'),
(8, 631, 15, '', '', 'Icecrown Citadel'),
(8, 632, 3, '', '', 'The Forge of Souls'),
(8, 649, 15, '', '', 'Trial of the Crusader'),
(8, 650, 3, '', '', 'Trial of the Champion'),
(8, 658, 3, '', '', 'Pit of Saron'),
(8, 668, 3, '', '', 'Halls of Reflection'),
(8, 724, 15, '', '', 'Ruby Sanctum');

-- Vault of Archavon: Emalon (Ulduar phase), Koralon (Trial of the Crusader phase) and Toravon (Icecrown Citadel phase)
DELETE FROM `instance_spawn_groups` WHERE `instanceMapId` = 624 AND `spawnGroupId` IN (29,30,31);

DELETE FROM `disables` WHERE (`sourceType` = 1) AND (`entry` IN (24585,24586,24587,24588,24589,24590));
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 24585, 0, '', '', 'Flame Leviathan Must Die!'),
(1, 24586, 0, '', '', 'Razorscale Must Die!'),
(1, 24587, 0, '', '', 'Ignis the Furnace Master Must Die!'),
(1, 24588, 0, '', '', 'XT-002 Deconstructor Must Die!'),
(1, 24589, 0, '', '', 'Lord Jaraxxus Must Die!'),
(1, 24590, 0, '', '', 'Lord Marrowgar Must Die!');

-- Only the weeklies of open raids are in the pool, a disabled weekly picked by the pool leaves the week without one
DELETE FROM `quest_pool_members` WHERE `questId` IN (24579,24580,24581,24582,24583,24584,24585,24586,24587,24588,24589,24590);
DELETE FROM `quest_pool_template` WHERE `poolId` = 5678;
INSERT INTO `quest_pool_template` (`poolId`, `numActive`, `description`) VALUES
(5678, 1, 'Raiding weeklies');
INSERT INTO `quest_pool_members` (`questId`, `poolId`, `poolIndex`, `description`) VALUES
(24584, 5678, 0, 'Malygos Must Die!'),
(24579, 5678, 1, 'Sartharion Must Die!'),
(24580, 5678, 2, 'Anub Rekhan Must Die!'),
(24581, 5678, 3, 'Noth the Plaguebringer Must Die!'),
(24582, 5678, 4, 'Instructor Razuvious Must Die!'),
(24583, 5678, 5, 'Patchwerk Must Die!');

-- 24579	Sartharion Must Die!
-- 24580	Anub'Rekhan Must Die!
-- 24581	Noth the Plaguebringer Must Die!
-- 24582	Instructor Razuvious Must Die!
-- 24583	Patchwerk Must Die!
-- 24584	Malygos Must Die!
UPDATE `quest_template` SET `RewardItem1` = 40753, `RewardItem2` = 40752 WHERE `ID` IN (24579,24580,24581,24582,24583,24584);

-- Daily
UPDATE `quest_template` SET `RewardItem1` = 40753 WHERE (`ID` = 24788);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 24789);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 24790);

-- Proof of Demise:
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13256);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13255);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13254);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13253);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13252);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13251);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13250);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13249);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13248);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13247);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13246);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13245);

-- Only one Proof of Demise daily is offered per day
DELETE FROM `quest_pool_members` WHERE `questId` IN (13245,13246,13247,13248,13249,13250,13251,13252,13253,13254,13255,13256,14199);
DELETE FROM `quest_pool_template` WHERE `poolId` = 5800;
INSERT INTO `quest_pool_template` (`poolId`, `numActive`, `description`) VALUES
(5800, 1, 'Proof of Demise dailies');
INSERT INTO `quest_pool_members` (`questId`, `poolId`, `poolIndex`, `description`) VALUES
(13245, 5800, 0, 'Ingvar the Plunderer'),
(13246, 5800, 1, 'Keristrasza'),
(13247, 5800, 2, 'Ley-Guardian Eregos'),
(13248, 5800, 3, 'King Ymiron'),
(13249, 5800, 4, 'The Prophet Tharon\'ja'),
(13250, 5800, 5, 'Gal\'darah'),
(13251, 5800, 6, 'Mal\'Ganis'),
(13252, 5800, 7, 'Sjonnir The Ironshaper'),
(13253, 5800, 8, 'Loken'),
(13254, 5800, 9, 'Anub\'arak'),
(13255, 5800, 10, 'Herald Volazj'),
(13256, 5800, 11, 'Cyanigosa');

DELETE FROM `creature_queststarter` WHERE `id` = 20735;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(20735, 13245),
(20735, 13246),
(20735, 13247),
(20735, 13248),
(20735, 13249),
(20735, 13250),
(20735, 13251),
(20735, 13252),
(20735, 13253),
(20735, 13254),
(20735, 13255),
(20735, 13256),
(20735, 24579),
(20735, 24580),
(20735, 24581),
(20735, 24582),
(20735, 24583),
(20735, 24584),
(20735, 24585),
(20735, 24586),
(20735, 24587),
(20735, 24588),
(20735, 24589),
(20735, 24590);

DELETE FROM `creature_questender` WHERE `id` = 20735;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(20735, 13245),
(20735, 13246),
(20735, 13247),
(20735, 13248),
(20735, 13249),
(20735, 13250),
(20735, 13251),
(20735, 13252),
(20735, 13253),
(20735, 13254),
(20735, 13255),
(20735, 13256),
(20735, 24579),
(20735, 24580),
(20735, 24581),
(20735, 24582),
(20735, 24583),
(20735, 24584),
(20735, 24585),
(20735, 24586),
(20735, 24587),
(20735, 24588),
(20735, 24589),
(20735, 24590);

-- Timear Foresees
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13244);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13243);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13241);
UPDATE `quest_template` SET `RewardItem1` = 40752 WHERE (`ID` = 13240);

-- 10 player raids: Emblem of Valor
UPDATE `creature_loot_template` SET `item` = 40753 WHERE `item` = 47241 AND `entry` IN (
15956, -- Anub'Rekhan
31125, -- Archavon the Stone Watcher
15932, -- Gluth
16060, -- Gothik the Harvester
15953, -- Grand Widow Faerlina
15931, -- Grobbulus
15936, -- Heigan the Unclean
16061, -- Instructor Razuvious
15990, -- Kel'Thuzad
16011, -- Loatheb
15952, -- Maexxna
15954, -- Noth the Plaguebringer
16028, -- Patchwerk
15989, -- Sapphiron
28860, -- Sartharion
30451, -- Shadron
30452, -- Tenebron
15928, -- Thaddius
30449); -- Vesperon
UPDATE `gameobject_loot_template` SET `item` = 40753 WHERE `item` = 47241 AND `entry` IN (
26094, -- Alexstrasza's Gift
25192); -- Four Horsemen Chest

-- 25 player raids: Emblem of Valor
UPDATE `creature_loot_template` SET `item` = 40753 WHERE `item` = 47241 AND `entry` IN (
29249, -- Anub'Rekhan (1)
31722, -- Archavon the Stone Watcher (1)
29417, -- Gluth (1)
29955, -- Gothik the Harvester (1)
29268, -- Grand Widow Faerlina (1)
29373, -- Grobbulus (1)
29701, -- Heigan the Unclean (1)
29940, -- Instructor Razuvious (1)
30061, -- Kel'Thuzad (1)
29718, -- Loatheb (1)
29278, -- Maexxna (1)
29615, -- Noth the Plaguebringer (1)
29324, -- Patchwerk (1)
29991, -- Sapphiron (1)
31311, -- Sartharion (1)
29448, -- Thaddius (1)
31535); -- Vesperon (1)
UPDATE `gameobject_loot_template` SET `item` = 40753 WHERE `item` = 47241 AND `entry` IN (
26097, -- Alexstrasza's Gift (1)
25193); -- Four Horsemen Chest (1)

-- Heroic dungeons: Emblem of Heroism
UPDATE `creature_loot_template` SET `item` = 40752 WHERE `item` IN (40753, 47241) AND `entry` IN (
31463, -- Amanitar (1)
30529, -- Anomalus (1)
31610, -- Anub'arak (1)
31215, -- Chrono-Lord Epoch (1)
30397, -- Commander Kolurg (1)
30398, -- Commander Stoutbeard (1)
31506, -- Cyanigosa (1)
31367, -- Drakkari Elemental (1)
31558, -- Drakos the Interrogator (1)
29932, -- Eck the Ferocious
31456, -- Elder Nadox (1)
31507, -- Erekem (1)
31368, -- Gal'darah (1)
31533, -- General Bjarngrim (1)
30774, -- Gortok Palehoof (1)
30510, -- Grand Magus Telestra (1)
31611, -- Hadronox (1)
31464, -- Herald Volazj (1)
31508, -- Ichoron (1)
32313, -- Infinite Corruptor (1)
31674, -- Ingvar the Plunderer (1)
31537, -- Ionar (1)
31465, -- Jedoga Shadowseeker (1)
30540, -- Keristrasza (1)
31349, -- King Dred (1)
30788, -- King Ymiron (1)
31612, -- Krik'thir the Gatewatcher (1)
31381, -- Krystallus (1)
31509, -- Lavanthor (1)
31538, -- Loken (1)
31560, -- Mage-Lord Urom (1)
31384, -- Maiden of Grief (1)
31211, -- Meathook (1)
30530, -- Moorabi (1)
31510, -- Moragg (1)
31350, -- Novos the Summoner (1)
30532, -- Ormorok the Tree-Shaper (1)
30748, -- Prince Keleseth (1)
31469, -- Prince Taldaram (1)
31212, -- Salramm the Fleshcrafter (1)
31386, -- Sjonnir The Ironshaper (1)
30807, -- Skadi the Ruthless (1)
31679, -- Skarvald the Constructor (1)
31370, -- Slad'ran (1)
30810, -- Svala Sorrowgrave (1)
31360, -- The Prophet Tharon'ja (1)
31362, -- Trollgore (1)
31559, -- Varos Cloudstrider (1)
31536, -- Volkhan (1)
31511, -- Xevozz (1)
31512); -- Zuramat the Obliterator (1)
UPDATE `item_loot_template` SET `item` = 40752 WHERE `item` IN (40753, 47241) AND `entry` IN (
43346, -- Large Satchel of Spoils
43347); -- Satchel of Spoils
UPDATE `gameobject_loot_template` SET `item` = 40752 WHERE `item` IN (40753, 47241) AND `entry` IN (
24524, -- Cache of Eregos
24589, -- Dark Runed Chest
26260); -- Tribunal Chest

-- Holiday dungeon bosses
UPDATE `item_loot_template` SET `item` = 40753 WHERE `item` IN (45624, 49426) AND `entry` IN (
54535, -- Keg-Shaped Treasure Chest
54536); -- Satchel of Chilled Goods

-- Ulduar encounters
UPDATE `creature_loot_template` SET `item` = 45624 WHERE `item` = 47241 AND `entry` IN (
33515, -- Auriaya
34175, -- Auriaya (1)
33271, -- General Vezax
33449, -- General Vezax (1)
33118, -- Ignis the Furnace Master
33190, -- Ignis the Furnace Master (1)
33186, -- Razorscale
33724, -- Razorscale (1)
32927, -- Runemaster Molgeim
33692, -- Runemaster Molgeim (1)
32867, -- Steelbreaker
33693, -- Steelbreaker (1)
32857, -- Stormcaller Brundir
33694, -- Stormcaller Brundir (1)
33293, -- XT-002 Deconstructor
33885, -- XT-002 Deconstructor (1)
33288, -- Yogg-Saron
33955); -- Yogg-Saron (1)
UPDATE `item_loot_template` SET `item` = 45624 WHERE `item` = 47241 AND `entry` IN (
45875, -- Algalon
45878); -- Algalon HC
UPDATE `gameobject_loot_template` SET `item` = 45624 WHERE `item` = 47241 AND `entry` IN (
27085, -- Cache of Innovation
26963, -- Cache of Innovation
27086, -- Cache of Innovation
26967, -- Cache of Innovation
27061, -- Cache of Living Stone
26929, -- Cache of Living Stone
27073, -- Cache of Storms
27074, -- Cache of Storms
26955, -- Cache of Storms
26956, -- Cache of Storms
27068, -- Cache of Winter
26946, -- Cache of Winter
27069, -- Rare Cache of Winter
26950, -- Rare Cache of Winter
27078, -- Freya's Gift
27079, -- Freya's Gift
27080, -- Freya's Gift
27081, -- Freya's Gift
26959, -- Freya's Gift
26960, -- Freya's Gift
26961, -- Freya's Gift
26962, -- Freya's Gift
27030, -- Gift of the Observer
26974); -- Gift of the Observer
UPDATE `reference_loot_template` SET `Item` = 45624 WHERE `Item` = 47241 AND `entry` IN (
34349
-- 31311,Sartharion(1)
-- 31311,Sartharion(1)
-- 31311,Sartharion(1)
-- 31313,Flame Leviathan
-- 31313,Flame Leviathan
-- 31313,Flame Leviathan
-- 31313,Flame Leviathan
-- 31313,Flame Leviathan
-- 33288,Yogg-Saron
-- 33288,Yogg-Saron
-- 33955,Yogg-Saron(1)
-- 33955,Yogg-Saron(1)
-- 34003,Flame Leviathan(1)
-- 34003,Flame Leviathan(1)
-- 34003,Flame Leviathan(1)
-- 34003,Flame Leviathan(1)
-- 34003,Flame Leviathan(1)
);

-- Arenas
DELETE FROM `disables` WHERE (`sourceType` = 3) AND (`entry` IN (10,11));
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(3, 10, 0, '', '', 'Dalaran Sewers'),
(3, 11, 0, '', '', 'The Ring of Valor');

-- Honor armor quartermasters of arena season 8, on the spots of the season 5 ones
DELETE FROM `creature` WHERE `guid` IN (125689, 125691, 125693, 133917, 133919, 133920);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`) VALUES
(125689, 34060, 1, 0, 0, 1, 1, 0, 0, 1673.07, -4201.89, 56.3826, 3.62927, 25, 0, 0, 55888, 0, 0, 0, 0, 0, 0),
(125691, 34063, 1, 0, 0, 1, 1, 0, 1, 1670.17, -4199.26, 56.3827, 3.98664, 300, 0, 0, 11828, 0, 0, 0, 0, 0, 0),
(125693, 34038, 1, 0, 0, 1, 1, 0, 1, 1669.09, -4196.78, 56.3827, 4.10416, 300, 0, 0, 11828, 0, 0, 0, 0, 0, 0),
(133917, 40607, 0, 0, 0, 1, 1, 0, 1, -8775.85, 423.96, 105.233, 5.73298, 300, 0, 0, 11828, 0, 0, 0, 0, 0, 0),
(133919, 34078, 0, 0, 0, 1, 1, 0, 1, -8773.78, 425.804, 105.233, 4.80621, 300, 0, 0, 11828, 0, 0, 0, 0, 0, 0),
(133920, 34075, 0, 0, 0, 1, 1, 0, 1, -8781.18, 419.883, 105.233, 6.18459, 300, 0, 0, 7048, 0, 0, 0, 0, 0, 0);
DELETE FROM `creature_addon` WHERE `guid` IN (133917, 133919, 133920);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(133917, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, NULL),
(133919, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, NULL),
(133920, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, NULL);
DELETE FROM `game_event_creature` WHERE `guid` IN (125689, 125691, 125693, 133917, 133919, 133920);
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(60, 125689),
(60, 125691),
(60, 125693),
(60, 133917),
(60, 133919),
(60, 133920);

-- Kirin Tor rings
DELETE FROM `npc_vendor` WHERE `entry` = 32172;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
-- (32172, 0, 36919, 0, 0, 2706, 0), -- Cardinal Ruby
-- (32172, 0, 36922, 0, 0, 2706, 0), -- King's Amber
-- (32172, 0, 36925, 0, 0, 2706, 0), -- Majestic Zircon
-- (32172, 0, 36928, 0, 0, 2484, 0), -- Dreadstone
-- (32172, 0, 36931, 0, 0, 2484, 0), -- Ametrine
-- (32172, 0, 36934, 0, 0, 2484, 0), -- Eye of Zul
(32172, 0, 40585, 0, 0, 0, 0),
(32172, 0, 40586, 0, 0, 0, 0),
(32172, 0, 40678, 0, 0, 2523, 0),
(32172, 0, 40679, 0, 0, 2523, 0),
(32172, 0, 40680, 0, 0, 2523, 0),
(32172, 0, 40681, 0, 0, 2523, 0),
(32172, 0, 40717, 0, 0, 2534, 0),
(32172, 0, 40718, 0, 0, 2534, 0),
(32172, 0, 40719, 0, 0, 2534, 0),
(32172, 0, 40720, 0, 0, 2534, 0),
(32172, 0, 44934, 0, 0, 0, 0),
(32172, 0, 44935, 0, 0, 0, 0);

-- Titanium Ore prospecting
UPDATE `prospecting_loot_template` SET `Reference` = 45010 WHERE (`Entry` = 36910) AND (`Reference` = 13005);
-- Icy Prism
UPDATE `item_loot_template` SET `Reference` = 45010 WHERE (`Entry` = 44943) AND (`Reference` = 10008);
-- Emblem of Heroism, jewelcrafting honor vendor
DELETE FROM `npc_vendor` WHERE (`entry` IN (31580,31582,34040)) AND (`item` IN (36919,36922,36925,36928,36931,36934));
-- INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
-- (31580, 0, 36919, 0, 0, 2706, 0), -- Cardinal Ruby
-- (31580, 0, 36922, 0, 0, 2706, 0), -- King's Amber
-- (31580, 0, 36925, 0, 0, 2706, 0), -- Majestic Zircon
-- (31580, 0, 36928, 0, 0, 2484, 0), -- Dreadstone
-- (31580, 0, 36931, 0, 0, 2484, 0), -- Ametrine
-- (31580, 0, 36934, 0, 0, 2484, 0), -- Eye of Zul
-- (31582, 0, 36919, 0, 0, 2706, 0), -- Cardinal Ruby
-- (31582, 0, 36922, 0, 0, 2706, 0), -- King's Amber
-- (31582, 0, 36925, 0, 0, 2706, 0), -- Majestic Zircon
-- (31582, 0, 36928, 0, 0, 2484, 0), -- Dreadstone
-- (31582, 0, 36931, 0, 0, 2484, 0), -- Ametrine
-- (31582, 0, 36934, 0, 0, 2484, 0), -- Eye of Zul
-- (34040, 0, 36919, 0, 0, 2588, 0), -- Cardinal Ruby
-- (34040, 0, 36922, 0, 0, 2588, 0), -- King's Amber
-- (34040, 0, 36925, 0, 0, 2588, 0), -- Majestic Zircon
-- (34040, 0, 36928, 0, 0, 2588, 0), -- Dreadstone
-- (34040, 0, 36931, 0, 0, 2588, 0), -- Ametrine
-- (34040, 0, 36934, 0, 0, 2588, 0); -- Eye of Zul

-- Epic gem designs
-- (npc, 0, item, 0, 0, 2436, 0)
DELETE FROM `npc_vendor` WHERE (`entry` IN (28701,33637,33680)) AND (`item` IN (
    46897,46898,46899,46900,46901,46902,46903,46904,46905,46906,
    46907,46908,46909,46910,46911,46912,46913,46914,46915,46916,
    46917,46918,46919,46920,46921,46922,46923,46924,46925,46926,
    46927,46928,46929,46930,46931,46932,46933,46934,46935,46936,
    46937,46938,46939,46940,46941,46942,46943,46944,46945,46946,
    46947,46948,46949,46950,46951,46952,46953,46956,47007,47008,
    47010,47011,47012,47015,47016,47017,47018,47019,47020,47021,
    47022,47023,49112
));

-- Epic gem transmutes
DELETE FROM `trainer_spell` WHERE `TrainerId` IN (65, 122) AND `SpellId` IN (66658, 66660, 66662, 66663, 66664);

-- Wintergrasp quartermasters: only Naxxramas phase goods, the Ulduar (213), Trial of the Crusader (226/232) and Icecrown Citadel (245/251) goods are removed
DELETE FROM `npc_vendor` WHERE `entry` IN (32294, 32296) AND `item` IN (46057, 46058, 46059, 46060, 46061, 46062, 46063, 46064, 46065, 46066, 46071, 46072, 46073, 46074, 46075, 46076, 46077, 46078, 46079, 46080, 46081, 46082, 46083, 46084, 46085, 46086, 46087, 46088, 48974, 48975, 48976, 48977, 48978, 48979, 48980, 48981, 48982, 48983, 48987, 48988, 48990, 48991, 48992, 48993, 48994, 48997, 48998, 48999, 49000);
DELETE FROM `npc_vendor` WHERE `entry` IN (39172, 39173);
