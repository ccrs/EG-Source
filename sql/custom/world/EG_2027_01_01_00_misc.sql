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
