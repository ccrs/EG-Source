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
