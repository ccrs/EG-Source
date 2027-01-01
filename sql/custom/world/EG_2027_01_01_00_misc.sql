--
DELETE FROM `spell_custom_attr` WHERE `entry` IN (24933, 48734, 52944, 52966, 52973, 54193, 54537, 56350);
INSERT INTO `spell_custom_attr` (`entry`, `attributes`) VALUES
(24933, 1073741824), -- Cannon (Steam Tonk)
(48734, 1073741824), -- Destructive Barrage (Destructive Ward)
(52944, 1073741824), -- Lightning Strike (Jaloot)
(52966, 1073741824), -- Spark Frenzy (Jaloot)
(52973, 1073741824), -- Frost Breath (Moodle)
(54193, 1073741824), -- Earth's Fury (Dajik the Wasp Hunter)
(54537, 1073741824), -- Detonation (Improved Land Mine)
(56350, 1073741824); -- Saronite Bomb

DELETE FROM `spell_proc` WHERE `SpellId` IN (-31244, -20177, 20375, 21084, 31801, 53736, 67653);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-31244, 0, 8, 3801088, 9, 0, 0, 5, 2, 2748, 0, 0, 0, 0, 0, 0), -- Quick Recovery
(-20177, 0, 0, 0, 0, 0, 0, 1, 0, 8195, 0, 0, 0, 0, 0, 0), -- Reckoning
(20375, 1, 0, 0, 0, 0, 0, 1, 2, 9219, 0, 0, 0, 0, 0, 0), -- Seal of Command
(21084, 0, 0, 0, 0, 0, 0, 1, 2, 9219, 2, 0, 0, 0, 0, 0), -- Seal of Righteousness
(31801, 0, 0, 0, 0, 0, 0, 1, 2, 9219, 2, 0, 0, 0, 0, 0), -- Seal of Vengeance
(53736, 0, 0, 0, 0, 0, 0, 1, 2, 9219, 2, 0, 0, 0, 0, 0), -- Seal of Corruption
(67653, 0, 0, 0, 0, 0, 0, 1, 0, 9219, 0, 0, 0, 0, 50000, 0); -- The Black Heart

DELETE FROM `spell_script_names` WHERE `spell_id` = 33695 AND `ScriptName` = 'spell_pal_exorcism_and_holy_wrath_damage'; -- Libram of Wracking

DELETE FROM `spell_bonus_data` WHERE `entry` = 33778; -- Lifebloom (Final Heal)

DELETE FROM `spell_bonus_data` WHERE `entry` IN (2098, 22568); -- Eviscerate, Ferocious Bite

DELETE FROM `spell_bonus_data` WHERE `entry` IN (779, 1495, 1776, 6343, 6572, 19306, 57755, 64382);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(779, 1, 0, 0.063, -1, 'Druid - Swipe (Bear)'),
(1495, 1, 0, 0.2, 0, 'Hunter - Mongoose Bite'),
(1776, 1, 0, 0.21, 0, 'Rogue - Gouge'),
(6343, 0, -1, 0.12, -1, 'Warrior - Thunder Clap'),
(6572, 1, -1, 0.31, -1, 'Warrior - Revenge'),
(19306, 1, 0, 0.2, 0, 'Hunter - Counterattack'),
(57755, 0, -1, 0.5, -1, 'Warrior - Heroic Throw'),
(64382, 0, -1, 0.5, -1, 'Warrior - Shattering Throw');

DELETE FROM `spell_proc` WHERE `SpellId` = 53386;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(53386, 48, 15, 270338, 6, 128, 0, 5, 2, 0, 2, 0, 0, 0, 0, 0); -- Cinderglacier

DELETE FROM `spell_proc` WHERE `SpellId` = 49028;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(49028, 0, 0, 0, 0, 0, 0, 5, 1, 0, 0, 0, 0, 0, 0, 0); -- Dancing Rune Weapon

DELETE FROM `spell_bonus_data` WHERE `entry` IN (16827, 17253, 24423, 24640, 24844, 34889, 35387, 49966, 50245, 50256, 50271, 50274, 50479, 50498, 50518, 50519, 50541, 53508, 53574, 53575, 54644, 54680, 54706, 55749, 56626, 57386, 58604, 59881, 61193, 63900);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(16827, 0, 0, 0.07, 0, 'Pet Skills - Claw'),
(17253, 0, 0, 0.07, 0, 'Pet Skills - Bite'),
(24423, 0, 0, 0.07, 0, 'Pet Skills - Demoralizing Screech'),
(24640, 0, 0, 0, 0.014, 'Pet Skills - Scorpid Poison'),
(24844, 0, 0, 0.049, 0, 'Pet Skills - Lightning Breath'),
(34889, 0, 0, 0.049, 0.049, 'Pet Skills - Fire Breath'),
(35387, 0, 0, 0, 0.01225, 'Pet Skills - Poison Spit'),
(49966, 0, 0, 0.07, 0, 'Pet Skills - Smack'),
(50245, 0, 0, 0, 0.045, 'Pet Skills - Pin'),
(50256, 0, 0, 0.07, 0, 'Pet Skills - Swipe'),
(50271, 0, 0, 0.07, 0, 'Pet Skills - Tendon Rip'),
(50274, 0, 0, 0, 0.0163, 'Pet Skills - Spore Cloud'),
(50479, 0, 0, 0.049, 0, 'Pet Skills - Nether Shock'),
(50498, 0, 0, 0.07, 0.0385, 'Pet Skills - Savage Rend'),
(50518, 0, 0, 0.07, 0, 'Pet Skills - Ravage'),
(50519, 0, 0, 0.049, 0, 'Pet Skills - Sonic Blast'),
(50541, 0, 0, 0.07, 0, 'Pet Skills - Snatch'),
(53508, 0, 0, 0.07, 0, 'Pet Skills - Wolverine Bite'),
(53574, 0, 0, 0, 0, 'Pet Skills - Tendon Rip rank 5'),
(53575, 0, 0, 0, 0, 'Pet Skills - Tendon Rip rank 6'),
(54644, 0, 0, 0.049, 0, 'Pet Skills - Froststorm Breath'),
(54680, 0, 0, 0.07, 0, 'Pet Skills - Monstrous Bite'),
(54706, 0, 0, 0, 0.06, 'Pet Skills - Venom Web Spray'),
(55749, 0, 0, 0.049, 0, 'Pet Skills - Acid Spit'),
(56626, 0, 0, 0.049, 0, 'Pet Skills - Sting'),
(57386, 0, 0, 0.07, 0, 'Pet Skills - Stampede'),
(58604, 0, 0, 0.049, 0, 'Pet Skills - Lava Breath'),
(59881, 0, 0, 0.0175, 0.0175, 'Pet Skills - Rake'),
(61193, 0, 0, 0.04, 0.04, 'Pet Skills - Spirit Strike'),
(63900, 0, 0, 0.0245, 0, 'Pet Skills - Thunderstomp');

DELETE FROM `pet_levelstats` WHERE `creature_entry` = 1 AND `level` BETWEEN 1 AND 80;
INSERT INTO `pet_levelstats` (`creature_entry`, `level`, `hp`, `mana`, `armor`, `str`, `agi`, `sta`, `inte`, `spi`, `min_dmg`, `max_dmg`) VALUES
(1, 1, 42, 1, 8, 22, 7, 22, 20, 20, 0, 0),
(1, 2, 55, 1, 20, 23, 8, 23, 20, 20, 0, 0),
(1, 3, 71, 1, 33, 24, 8, 24, 20, 21, 1, 1),
(1, 4, 86, 1, 68, 25, 8, 25, 20, 21, 1, 2),
(1, 5, 102, 1, 111, 26, 8, 25, 20, 21, 1, 2),
(1, 6, 120, 1, 165, 27, 9, 26, 21, 21, 2, 3),
(1, 7, 137, 1, 230, 28, 9, 27, 21, 22, 3, 4),
(1, 8, 156, 1, 306, 29, 9, 28, 21, 22, 3, 5),
(1, 9, 176, 1, 387, 30, 9, 29, 21, 22, 4, 6),
(1, 10, 198, 1, 463, 31, 9, 30, 21, 23, 4, 7),
(1, 11, 222, 1, 528, 32, 10, 34, 21, 23, 5, 8),
(1, 12, 247, 1, 562, 33, 10, 38, 21, 24, 6, 9),
(1, 13, 273, 1, 596, 34, 11, 42, 21, 25, 6, 10),
(1, 14, 300, 1, 630, 35, 11, 46, 22, 26, 7, 11),
(1, 15, 328, 1, 665, 37, 12, 51, 22, 27, 8, 12),
(1, 16, 356, 1, 700, 38, 12, 55, 22, 28, 8, 12),
(1, 17, 386, 1, 734, 40, 12, 59, 22, 29, 9, 13),
(1, 18, 417, 1, 768, 42, 13, 63, 22, 29, 9, 14),
(1, 19, 449, 1, 802, 44, 13, 67, 22, 31, 10, 14),
(1, 20, 484, 1, 836, 45, 14, 72, 22, 32, 10, 16),
(1, 21, 521, 1, 872, 47, 14, 76, 23, 32, 11, 16),
(1, 22, 562, 1, 906, 49, 14, 80, 23, 34, 11, 17),
(1, 23, 605, 1, 940, 50, 15, 84, 23, 34, 12, 18),
(1, 24, 651, 1, 975, 52, 16, 88, 23, 36, 12, 18),
(1, 25, 699, 1, 1008, 53, 16, 94, 23, 37, 13, 19),
(1, 26, 750, 1, 1043, 55, 17, 98, 23, 37, 13, 20),
(1, 27, 800, 1, 1078, 56, 17, 102, 23, 39, 14, 20),
(1, 28, 853, 1, 1111, 58, 18, 106, 24, 39, 14, 21),
(1, 29, 905, 1, 1145, 60, 18, 110, 24, 41, 14, 22),
(1, 30, 955, 1, 1179, 61, 19, 115, 24, 42, 15, 23),
(1, 31, 1006, 1, 1213, 63, 19, 120, 24, 42, 15, 23),
(1, 32, 1057, 1, 1249, 64, 20, 124, 24, 44, 16, 24),
(1, 33, 1110, 1, 1281, 66, 20, 128, 24, 44, 16, 24),
(1, 34, 1163, 1, 1317, 67, 21, 132, 25, 46, 17, 25),
(1, 35, 1220, 1, 1349, 69, 21, 138, 25, 47, 17, 26),
(1, 36, 1277, 1, 1456, 70, 22, 142, 25, 48, 18, 26),
(1, 37, 1336, 1, 1568, 72, 22, 146, 25, 49, 18, 27),
(1, 38, 1395, 1, 1684, 74, 23, 151, 25, 49, 19, 28),
(1, 39, 1459, 1, 1808, 76, 23, 155, 26, 51, 19, 29),
(1, 40, 1524, 1, 1938, 78, 24, 160, 26, 52, 20, 30),
(1, 41, 1585, 1, 2074, 81, 25, 165, 26, 53, 21, 31),
(1, 42, 1651, 1, 2218, 86, 25, 169, 26, 54, 22, 33),
(1, 43, 1716, 1, 2369, 91, 26, 174, 26, 55, 23, 35),
(1, 44, 1782, 1, 2528, 97, 26, 178, 26, 56, 25, 38),
(1, 45, 1848, 1, 2695, 102, 27, 184, 27, 58, 27, 40),
(1, 46, 1919, 1, 2750, 104, 27, 188, 27, 58, 27, 41),
(1, 47, 1990, 1, 2804, 106, 28, 193, 27, 60, 28, 42),
(1, 48, 2062, 1, 2857, 108, 29, 197, 27, 60, 28, 42),
(1, 49, 2138, 1, 2912, 110, 29, 202, 28, 62, 29, 44),
(1, 50, 2215, 1, 2966, 113, 30, 207, 28, 63, 30, 45),
(1, 51, 2292, 1, 3018, 115, 30, 212, 28, 64, 30, 46),
(1, 52, 2371, 1, 3060, 117, 31, 216, 28, 65, 31, 47),
(1, 53, 2453, 1, 3128, 119, 32, 221, 28, 66, 32, 48),
(1, 54, 2533, 1, 3180, 122, 32, 226, 29, 68, 32, 49),
(1, 55, 2614, 1, 3234, 124, 33, 231, 29, 69, 33, 50),
(1, 56, 2699, 1, 3289, 127, 33, 236, 29, 70, 34, 51),
(1, 57, 2784, 1, 3342, 129, 34, 241, 29, 71, 35, 52),
(1, 58, 2871, 1, 3396, 131, 35, 245, 30, 72, 35, 53),
(1, 59, 2961, 1, 3449, 134, 35, 250, 30, 73, 36, 54),
(1, 60, 3052, 1, 3750, 136, 36, 256, 30, 75, 37, 55),
(1, 61, 3144, 1, 4047, 139, 38, 261, 30, 78, 37, 56),
(1, 62, 3237, 1, 4344, 141, 40, 266, 30, 80, 38, 57),
(1, 63, 3331, 1, 4641, 144, 42, 270, 31, 84, 39, 58),
(1, 64, 3425, 1, 4937, 146, 43, 275, 31, 86, 39, 59),
(1, 65, 3524, 1, 5234, 149, 45, 281, 31, 88, 40, 60),
(1, 66, 3624, 1, 5531, 151, 47, 286, 32, 91, 41, 61),
(1, 67, 3728, 1, 5829, 154, 49, 291, 32, 93, 42, 62),
(1, 68, 3834, 1, 6126, 156, 51, 296, 32, 95, 42, 64),
(1, 69, 3941, 1, 6423, 159, 53, 301, 32, 96, 43, 65),
(1, 70, 4051, 1, 6719, 162, 54, 307, 33, 99, 44, 66),
(1, 71, 4242, 1, 7018, 164, 58, 312, 33, 102, 45, 67),
(1, 72, 4429, 1, 7318, 167, 63, 317, 34, 105, 45, 68),
(1, 73, 4622, 1, 7618, 170, 68, 322, 34, 108, 46, 69),
(1, 74, 4819, 1, 7918, 187, 73, 328, 59, 99, 47, 71),
(1, 75, 5019, 1, 8219, 206, 78, 334, 61, 101, 48, 72),
(1, 76, 5220, 1, 8520, 226, 84, 339, 62, 102, 49, 73),
(1, 77, 5427, 1, 8822, 249, 91, 344, 62, 104, 49, 74),
(1, 78, 5635, 1, 9124, 274, 98, 349, 63, 105, 50, 75),
(1, 79, 5849, 1, 9426, 301, 105, 355, 63, 107, 51, 77),
(1, 80, 6069, 1, 9729, 331, 113, 361, 65, 109, 52, 78);
