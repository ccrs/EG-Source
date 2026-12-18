--
DELETE FROM `spell_script_names` WHERE `spell_id` = 58842;

DELETE FROM `spell_script_names` WHERE `spell_id` = 55873;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (55853, 56263, 56264, 56265, 56266, 61071, 61072, 61073, 61074, 61075);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 55853, 0, 0, 31, 0, 3, 30090, 132306, 0, 0, 0, '', 'Vortex - target Vortex 132306'),
(13, 1, 56263, 0, 0, 31, 0, 3, 30090, 132304, 0, 0, 0, '', 'Vortex - target Vortex 132304'),
(13, 1, 56264, 0, 0, 31, 0, 3, 30090, 132307, 0, 0, 0, '', 'Vortex - target Vortex 132307'),
(13, 1, 56265, 0, 0, 31, 0, 3, 30090, 132305, 0, 0, 0, '', 'Vortex - target Vortex 132305'),
(13, 1, 56266, 0, 0, 31, 0, 3, 30090, 132308, 0, 0, 0, '', 'Vortex - target Vortex 132308'),
(13, 1, 61071, 0, 0, 31, 0, 3, 30090, 132306, 0, 0, 0, '', 'Vortex - target Vortex 132306'),
(13, 1, 61072, 0, 0, 31, 0, 3, 30090, 132304, 0, 0, 0, '', 'Vortex - target Vortex 132304'),
(13, 1, 61073, 0, 0, 31, 0, 3, 30090, 132307, 0, 0, 0, '', 'Vortex - target Vortex 132307'),
(13, 1, 61074, 0, 0, 31, 0, 3, 30090, 132305, 0, 0, 0, '', 'Vortex - target Vortex 132305'),
(13, 1, 61075, 0, 0, 31, 0, 3, 30090, 132308, 0, 0, 0, '', 'Vortex - target Vortex 132308');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (55853, 56263, 56264, 56265, 56266, 61071, 61072, 61073, 61074, 61075);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(55853, 'EG_spell_malygos_vortex_seat'),
(56263, 'EG_spell_malygos_vortex_seat'),
(56264, 'EG_spell_malygos_vortex_seat'),
(56265, 'EG_spell_malygos_vortex_seat'),
(56266, 'EG_spell_malygos_vortex_seat'),
(61071, 'EG_spell_malygos_vortex_seat'),
(61072, 'EG_spell_malygos_vortex_seat'),
(61073, 'EG_spell_malygos_vortex_seat'),
(61074, 'EG_spell_malygos_vortex_seat'),
(61075, 'EG_spell_malygos_vortex_seat');

DELETE FROM `spell_target_position` WHERE `ID` = 73040 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(73040, 0, 616, 755, 1301, 280, 0, 0);

UPDATE `creature` SET `position_x` = 754.9028, `position_y` = 1301.2274, `position_z` = 319.88562, `orientation` = 5.67232, `MovementType` = 0 WHERE `guid` = 132313;
UPDATE `creature_addon` SET `path_id` = 0 WHERE `guid` = 132313;

UPDATE `creature_template` SET `mechanic_immune_mask` = 650854271 WHERE `entry` IN (28859, 31734);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 56140;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 3, 56140, 0, 0, 31, 0, 3, 30118, 0, 0, 0, 0, '', 'Summon Power Spark - target Portal (Malygos)');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (61236, 56152);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(61236, 'EG_spell_malygos_portal_opened_visual'),
(56152, 'EG_spell_malygos_power_spark_sacrifice');

UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 30118;

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 28859 AND `summonerType` = 0 AND `groupId` IN (1, 2, 3);
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(28859, 0, 1, 30248, 782.59595, 1301.6256, 285.05225, 5.3756, 8, 0, 'Malygos - Hover Disk (caster)'),
(28859, 0, 1, 30248, 754.2831, 1329.6288, 285.05225, 1.0647, 8, 0, 'Malygos - Hover Disk (caster)'),
(28859, 0, 1, 30248, 726.158, 1301.7599, 285.05225, 1.0821, 8, 0, 'Malygos - Hover Disk (caster)'),
(28859, 0, 1, 30248, 754.3865, 1273.4402, 285.05225, 1.0472, 8, 0, 'Malygos - Hover Disk (caster)'),
(28859, 0, 1, 30234, 754.46173, 1283.8591, 285.05225, 2.8623, 8, 0, 'Malygos - Hover Disk (melee)'),
(28859, 0, 1, 30234, 753.9635, 1319.0034, 285.05225, 1.7104, 8, 0, 'Malygos - Hover Disk (melee)'),
(28859, 0, 2, 30248, 764.3936, 1274.371, 285.05225, 0, 8, 0, 'Malygos - Hover Disk (caster, 25)'),
(28859, 0, 3, 30248, 779.3761, 1316.166, 285.05225, 0, 8, 0, 'Malygos - Hover Disk (caster, 25 delayed)'),
(28859, 0, 3, 30248, 744.4915, 1328.901, 285.05225, 0, 8, 0, 'Malygos - Hover Disk (caster, 25 delayed)'),
(28859, 0, 3, 30248, 729.2364, 1287.328, 285.05225, 0, 8, 0, 'Malygos - Hover Disk (caster, 25 delayed)'),
(28859, 0, 3, 30234, 771.7864, 1301.853, 285.05225, 0, 8, 0, 'Malygos - Hover Disk (melee, 25 delayed)'),
(28859, 0, 3, 30234, 736.4914, 1301.683, 285.05225, 0, 8, 0, 'Malygos - Hover Disk (melee, 25 delayed)');

DELETE FROM `script_spline_chain_meta` WHERE `entry` = 30234 AND `chainId` IN (0, 1, 2, 3);
INSERT INTO `script_spline_chain_meta` (`entry`, `chainId`, `splineId`, `expectedDuration`, `msUntilNext`, `velocity`) VALUES
(30234, 0, 0, 10652, 0, 0),
(30234, 1, 0, 10457, 0, 0),
(30234, 2, 0, 10515, 0, 0),
(30234, 3, 0, 10453, 0, 0);

DELETE FROM `script_spline_chain_waypoints` WHERE `entry` = 30234 AND `chainId` IN (0, 1, 2, 3);
INSERT INTO `script_spline_chain_waypoints` (`entry`, `chainId`, `splineId`, `wpId`, `x`, `y`, `z`) VALUES
(30234, 0, 0, 0, 754.4617, 1283.859, 285.0522),
(30234, 0, 0, 1, 766.2931, 1312.904, 277.0551),
(30234, 0, 0, 2, 754.3397, 1319.759, 274.0536),
(30234, 0, 0, 3, 742.1018, 1312.714, 270.1367),
(30234, 0, 0, 4, 735.6851, 1301.422, 266.7208),
(30234, 1, 0, 0, 771.7864, 1301.853, 285.0522),
(30234, 1, 0, 1, 742.6257, 1313.471, 275.9713),
(30234, 1, 0, 2, 736.8845, 1301.921, 274.0264),
(30234, 1, 0, 3, 742.6632, 1289.951, 269.8603),
(30234, 1, 0, 4, 754.3682, 1283.942, 266.6098),
(30234, 2, 0, 0, 753.9635, 1319.003, 285.0522),
(30234, 2, 0, 1, 742.2078, 1290.518, 276.2484),
(30234, 2, 0, 2, 754.5398, 1284.311, 273.5815),
(30234, 2, 0, 3, 766.5588, 1290.345, 269.6655),
(30234, 2, 0, 4, 773.4768, 1301.474, 266.5821),
(30234, 3, 0, 0, 736.4914, 1301.683, 285.0522),
(30234, 3, 0, 1, 766.1189, 1290.197, 276.9436),
(30234, 3, 0, 2, 771.9507, 1301.602, 273.9712),
(30234, 3, 0, 3, 766.1253, 1313.451, 270.4991),
(30234, 3, 0, 4, 754.5378, 1319.399, 266.6653);

UPDATE `vehicle_template_accessory` SET `summontimer` = 5000 WHERE `entry` IN (30234, 30248) AND `seat_id` = 0;

UPDATE `creature_template` SET `mechanic_immune_mask` = 617291903 WHERE `entry` IN (30245, 31750, 30249, 31751);

UPDATE `creature_template` SET `AIName` = 'NullCreatureAI', `ScriptName` = '' WHERE `entry` = 30282;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (56548, 56431);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 56548, 0, 0, 31, 0, 3, 30234, 0, 1, 0, 0, '', 'Surge of Power triggered damage spell (phase II) can''t hit melee Hover Disk'),
(13, 1, 56548, 0, 0, 31, 0, 3, 30248, 0, 1, 0, 0, '', 'Surge of Power triggered damage spell (phase II) can''t hit caster Hover Disk'),
(13, 3, 56431, 0, 0, 31, 0, 3, 30234, 0, 1, 0, 0, '', 'Arcane Overload damage and knockback spell can''t hit melee Hover Disk'),
(13, 3, 56431, 0, 0, 31, 0, 3, 30248, 0, 1, 0, 0, '', 'Arcane Overload damage and knockback spell can''t hit caster Hover Disk');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (56505, 56548);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(56505, 'EG_spell_malygos_surge_of_power_p_two'),
(56548, 'EG_spell_malygos_surge_of_power_p_two_damage');

UPDATE `creature_text` SET `BroadcastTextId` = 24548, `Text` = '%s takes a deep breath.' WHERE `CreatureID` = 28859 AND `GroupID` = 12 AND `ID` = 0;

DELETE FROM `spell_script_names` WHERE `spell_id` = 56430;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(56430, 'EG_spell_malygos_arcane_bomb');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 57432;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 64183;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 64183, 0, 0, 31, 0, 3, 30161, 0, 0, 0, 0, '', 'Despawn Drakes - target Wyrmrest Skytalon');

DELETE FROM `spell_script_names` WHERE `spell_id` = 64183;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(64183, 'EG_spell_malygos_despawn_drakes');

UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 30592;

DELETE FROM `spell_target_position` WHERE `ID` = 60474 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(60474, 0, 571, 3877.14, 6980.83, 152.04, 4.335398, 0);

DELETE FROM `achievement_criteria_data` WHERE (`criteria_id` = 7174 AND `type` IN (13, 18)) OR (`criteria_id` = 7175 AND `type` IN (13, 18));
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(7174, 18, 0, 0, ''),
(7175, 18, 0, 0, '');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 31748 AND `spell_id` = 56378;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(31748, 56378, 1, 0);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (30248, 31749);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`) VALUES
(30248, 1, 0, 1, 0, 0, 0),
(31749, 1, 0, 1, 0, 0, 0);

UPDATE `smart_scripts` SET `event_type` = 38, `event_param1` = 1, `event_param2` = 1, `comment` = 'Alexstrasza the Life-Binder - On Data Set 1 1 - Move To Position' WHERE `entryorguid` = 32295 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;
