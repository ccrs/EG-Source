--
DELETE FROM `player_factionchange_items` WHERE `alliance_id` IN (20045, 20046, 20052, 20053, 20059, 20060, 27833, 27834) AND `horde_id` IN (20167, 20171, 20175, 20186, 20190, 20194, 27830, 27832);
INSERT INTO `player_factionchange_items` (`race_A`, `alliance_id`, `commentA`, `race_H`, `horde_id`, `commentH`) VALUES
(0, 20045, 'Highlanders Leather Girdle', 0, 20190, 'Defilers Leather Girdle'),
(0, 20046, 'Highlanders Lizardhide Girdle', 0, 20171, 'Defilers Lizardhide Girdle'),
(0, 20052, 'Highlanders Leather Boots', 0, 20186, 'Defilers Leather Boots'),
(0, 20053, 'Highlanders Lizardhide Boots', 0, 20167, 'Defilers Lizardhide Boots'),
(0, 20059, 'Highlanders Leather Shoulders', 0, 20194, 'Defilers Leather Shoulders'),
(0, 20060, 'Highlanders Lizardhide Shoulders', 0, 20175, 'Defilers Lizardhide Shoulders'),
(0, 27833, 'Band of the Victor', 0, 27832, 'Band of the Victor'),
(0, 27834, 'Circlet of the Victor', 0, 27830, 'Circlet of the Victor');

-- Reins of the Ancient Frostsaber -> Green Kodo, Reins of the Nightsaber -> Teal Kodo
DELETE FROM `player_factionchange_items` WHERE `alliance_id` IN (12302, 12303) AND `horde_id` IN (15292, 15293);

-- Solid Gold Coin -> Horde quest items
DELETE FROM `player_factionchange_items` WHERE `alliance_id` = 45978 AND `horde_id` IN (2839, 3317, 4851, 4854, 4881, 4903, 4926, 5099, 5102, 5103, 5138, 5877, 7666, 8524, 9370, 10621, 12558, 12563, 12564, 16304, 16305, 16408, 16782, 16790, 17008, 20483, 21776, 22597, 23228, 23249, 25549, 28552, 30431, 34091, 34777, 34815, 36744, 37432, 37599, 46362, 46880, 46881, 46882, 46883, 46884);

-- Alliance quest items -> Solid Gold Coin
DELETE FROM `player_factionchange_items` WHERE `alliance_id` IN (1307, 1962, 1972, 2794, 2874, 3668, 3706, 4433, 5179, 5352, 5791, 6172, 10000, 11463, 11668, 12780, 20807, 23678, 23759, 23837, 23850, 23870, 23900, 23910, 24132, 24344, 24414, 24483, 31363, 34469, 34984, 35116, 36958, 46875, 46876, 46877, 46878, 46879) AND `horde_id` = 45978;

DELETE FROM `player_factionchange_items` WHERE `alliance_id` IN (37571, 46875, 46876, 46877, 46878, 46879) AND `horde_id` IN (37599, 46880, 46881, 46882, 46883, 46884);
INSERT INTO `player_factionchange_items` (`race_A`, `alliance_id`, `commentA`, `race_H`, `horde_id`, `commentH`) VALUES
(0, 37571, 'Brew of the Month Club Membership Form', 0, 37599, 'Brew of the Month Club Membership Form'),
(0, 46875, 'Riding Training Pamphlet', 0, 46880, 'Riding Training Pamphlet'),
(0, 46876, 'Riding Training Pamphlet', 0, 46881, 'Riding Training Pamphlet'),
(0, 46877, 'Riding Training Pamphlet', 0, 46883, 'Riding Training Pamphlet'),
(0, 46878, 'Riding Training Pamphlet', 0, 46884, 'Riding Training Pamphlet'),
(0, 46879, 'Riding Training Pamphlet', 0, 46882, 'Riding Training Pamphlet');

DELETE FROM `player_factionchange_items` WHERE `alliance_id` = 43959 AND `horde_id` = 44083;
INSERT INTO `player_factionchange_items` (`race_A`, `alliance_id`, `commentA`, `race_H`, `horde_id`, `commentH`) VALUES
(0, 43959, 'Reins of the Grand Black War Mammoth', 0, 44083, 'Reins of the Grand Black War Mammoth');

-- Black Nightsaber -> Teal Kodo, Ancient Frostsaber -> Green Kodo, Pink Elekk -> Purple Hawkstrider
DELETE FROM `player_factionchange_spells` WHERE `alliance_id` IN (16055, 16056, 49908) AND `horde_id` IN (18991, 18992, 35018);

DELETE FROM `player_factionchange_spells` WHERE `alliance_id` IN (10969, 17454, 23223, 35710, 35711, 59799, 61465, 61470, 67081, 67094) AND `horde_id` IN (18990, 23248, 34795, 35018, 35020, 59797, 61467, 61469, 67133, 67137);
INSERT INTO `player_factionchange_spells` (`alliance_id`, `horde_id`) VALUES
(10969, 35020), -- Blue Mechanostrider -> Blue Hawkstrider
(17454, 18990), -- Unpainted Mechanostrider -> Brown Kodo
(23223, 23248), -- Swift White Mechanostrider -> Great Gray Kodo
(35710, 34795), -- Gray Elekk -> Red Hawkstrider
(35711, 35018), -- Purple Elekk -> Purple Hawkstrider
(59799, 59797), -- Ice Mammoth
(61465, 61467), -- Grand Black War Mammoth
(61470, 61469), -- Grand Ice Mammoth
(67081, 67137), -- Black Chitin Bracers (recipe)
(67094, 67133); -- Titanium Spikeguards (recipe)
