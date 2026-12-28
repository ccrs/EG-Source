--
DELETE FROM `spell_proc` WHERE `SpellId` = 57934;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(57934, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0); -- Tricks of the Trade

UPDATE `creature_template` SET `ScriptName` = 'EG_npc_pet_dk_army_of_the_dead' WHERE `entry` = 24207;

DELETE FROM `creature_template_addon` WHERE `entry` = 24207;
INSERT INTO `creature_template_addon` (`entry`, `auras`) VALUES
(24207, '62137 61697 51996');

DELETE FROM `spell_script_names` WHERE `spell_id` = 43263;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(43263, 'EG_spell_dk_ghoul_taunt');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (-20243, 7386, 58387);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-20243, 'EG_spell_warr_glyph_of_sunder_armor'),
(7386, 'EG_spell_warr_glyph_of_sunder_armor');

DELETE FROM `spell_proc` WHERE `SpellId` = 60519;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(60519, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 50000, 0); -- Spark of Life

DELETE FROM `spell_proc` WHERE `SpellId` = 33953;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(33953, 0, 0, 0, 0, 0, 279552, 0, 1, 0, 0, 0, 0, 0, 45000, 0); -- Essence of Life

DELETE FROM `spell_script_names` WHERE `spell_id` = 33953;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(33953, 'EG_spell_item_essence_of_life');

DELETE FROM `spell_proc` WHERE `SpellId` IN (-34497, -29074);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-34497, 0, 9, 399360, 8388609, 513, 0, 1, 2, 2, 0, 0, 0, 0, 0, 0), -- Thrill of the Hunt
(-29074, 0, 3, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 8, 0); -- Master of Elements

DELETE FROM `spell_proc` WHERE `SpellId` = 32216;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (32216, 34428);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(34428, 'EG_spell_warr_victory_rush');

DELETE FROM `spell_proc` WHERE `SpellId` = -14143;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-14143, 0, 8, 100663814, 4, 0, 0, 1, 2, 1091, 0, 0, 0, 0, 0, 0); -- Remorseless

DELETE FROM `spell_script_names` WHERE `spell_id` = -14143;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-14143, 'EG_spell_rog_remorseless');

DELETE FROM `spell_proc` WHERE `SpellId` = -51682;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-51682, 0, 8, 0, 524288, 0, 0, 5, 2, 0, 2, 0, 0, 0, 0, 0); -- Savage Combat

DELETE FROM `spell_script_names` WHERE `spell_id` IN (-2818, 3409, 5760, -13218) AND `ScriptName` = 'EG_spell_rog_savage_combat';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-2818, 'EG_spell_rog_savage_combat'),
(3409, 'EG_spell_rog_savage_combat'),
(5760, 'EG_spell_rog_savage_combat'),
(-13218, 'EG_spell_rog_savage_combat');

DELETE FROM `spell_custom_attr` WHERE `entry` IN (58683, 58684);
INSERT INTO `spell_custom_attr` (`entry`, `attributes`) VALUES
(58683, 16777216), -- Savage Combat
(58684, 16777216); -- Savage Combat

DELETE FROM `spell_proc` WHERE `SpellId` IN (-51459, -49219);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-51459, 0, 15, 0, 536870912, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0), -- Necrosis
(-49219, 0, 15, 0, 536870912, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0); -- Blood-Caked Blade

DELETE FROM `spell_script_names` WHERE `spell_id` = 60519;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(60519, 'EG_spell_item_spark_of_life');

DELETE FROM `spell_script_names` WHERE `spell_id` = -1510;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-1510, 'EG_spell_hun_volley');

DELETE FROM `spell_proc` WHERE `SpellId` = 11129;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(11129, 4, 3, 146800663, 200768, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0); -- Combustion

DELETE FROM `spell_bonus_data` WHERE `entry` IN (2818, 8680, 13218);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(2818, 0, 0, 0, 0.027, 'Rogue - Deadly Poison All Ranks($AP*0.108 / number of ticks)'),
(8680, 0, 0, 0.09, 0, 'Rogue - Instant Poison'),
(13218, 0, 0, 0.036, 0, 'Rogue - Wound Poison');

DELETE FROM `spell_proc` WHERE `SpellId` = -48389;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-48389, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0); -- Owlkin Frenzy

DELETE FROM `spell_script_names` WHERE `spell_id` IN (50401, 56903) AND `ScriptName` = 'EG_spell_dk_rune_damage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(50401, 'EG_spell_dk_rune_damage'),
(56903, 'EG_spell_dk_rune_damage');

DELETE FROM `spell_proc` WHERE `SpellId` = -16511;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-16511, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); -- Hemorrhage

DELETE FROM `spell_script_names` WHERE `spell_id` = -49020 AND `ScriptName` = 'EG_spell_dk_obliterate';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-49020, 'EG_spell_dk_obliterate');
