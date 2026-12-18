--
UPDATE `creature_template` SET `exp` = 2, `flags_extra` = 8384, `ScriptName` = 'EG_npc_twilight_realm_controller' WHERE `entry` = 30878;
UPDATE `creature_template` SET `flags_extra` = 8386, `ScriptName` = 'EG_npc_twilight_realm_controller' WHERE `entry` = 31138;
UPDATE `creature_template` SET `flags_extra` = 8386 WHERE `entry` = 31550;
UPDATE `creature_template` SET `ScriptName` = 'EG_npc_twilight_disciple' WHERE `entry` IN (30688, 30858, 31218, 31219);
UPDATE `creature_template` SET `RegenHealth` = 0 WHERE `entry` IN (30688, 31544, 30858, 31546, 31218, 31541, 31219, 31543);
UPDATE `creature_template` SET `flags_extra` = 576 WHERE `entry` IN (30890, 31540, 31214, 31548);
UPDATE `creature_template` SET `exp` = 0 WHERE `entry` = 30494;

UPDATE `creature` SET `MovementType` = 0, `wander_distance` = 0 WHERE `guid` = 126390;

DELETE FROM `creature` WHERE `guid` = 300764;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`) VALUES
(300764, 30878, 615, 0, 0, 3, 1, 0, 0, 3245.115, 525.84845, 59.016212, 4.5727625, 300, 0, 0, 1, 0, 0, 0, 0, 0, 12340);

DELETE FROM `creature_summon_groups` WHERE `summonerType` = 0 AND ((`summonerId` IN (31138, 30451, 30449) AND `groupId` = 0) OR (`summonerId` = 30878 AND `groupId` IN (0, 1, 2, 3, 4)));
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(31138, 0, 0, 30882, 3227.8801, 666.94025, 88.26888, 4.6775, 8, 0, 'Tenebron Egg Controller - Group 0 - Twilight Egg'),
(31138, 0, 0, 30882, 3243.2664, 678.9129, 89.86698, 5.5676, 8, 0, 'Tenebron Egg Controller - Group 0 - Twilight Egg'),
(31138, 0, 0, 30882, 3250.7961, 674.86414, 89.59711, 5.8992, 8, 0, 'Tenebron Egg Controller - Group 0 - Twilight Egg'),
(31138, 0, 0, 30882, 3237.3274, 670.1019, 88.98928, 1.3614, 8, 0, 'Tenebron Egg Controller - Group 0 - Twilight Egg'),
(31138, 0, 0, 30882, 3232.7922, 675.5032, 89.89551, 1.9373, 8, 0, 'Tenebron Egg Controller - Group 0 - Twilight Egg'),
(31138, 0, 0, 30882, 3249.544, 667.2155, 88.57628, 2.618, 8, 0, 'Tenebron Egg Controller - Group 0 - Twilight Egg'),
(30878, 0, 0, 31204, 3250.7266, 525.2811, 59.057095, 0.7156, 8, 0, 'Vesperon Controller - Group 0 - Sartharion Twilight Egg'),
(30878, 0, 0, 31204, 3252.452, 535.3203, 59.083168, 5.6025, 8, 0, 'Vesperon Controller - Group 0 - Sartharion Twilight Egg'),
(30878, 0, 0, 31204, 3243.0332, 520.33575, 58.9943, 2.7925, 8, 0, 'Vesperon Controller - Group 0 - Sartharion Twilight Egg'),
(30878, 0, 0, 31204, 3244.9927, 529.6523, 59.13406, 2.7925, 8, 0, 'Vesperon Controller - Group 0 - Sartharion Twilight Egg'),
(30878, 0, 0, 31204, 3236.5972, 533.98517, 58.96502, 0.9774, 8, 0, 'Vesperon Controller - Group 0 - Sartharion Twilight Egg'),
(30878, 0, 0, 31204, 3234.0435, 527.1838, 58.93533, 4.3284, 8, 0, 'Vesperon Controller - Group 0 - Sartharion Twilight Egg'),
(30878, 0, 1, 30688, 3363.812, 526.279, 98.28598, 4.7822022, 8, 0, 'Vesperon Controller - Group 1 - Disciple of Shadron'),
(30878, 0, 2, 30858, 3145.68, 520.71, 89.7, 0, 8, 0, 'Vesperon Controller - Group 2 - Disciple of Vesperon'),
(30878, 0, 3, 31218, 3246.57, 551.263, 58.6164, 0, 8, 0, 'Vesperon Controller - Group 3 - Acolyte of Shadron'),
(30878, 0, 4, 31219, 3246.57, 551.263, 58.6164, 0, 8, 0, 'Vesperon Controller - Group 4 - Acolyte of Vesperon'),
(30451, 0, 0, 30878, 3379.6763, 526.6589, 97.54852, 3.8222711, 8, 0, 'Shadron - Group 0 - Vesperon Controller'),
(30449, 0, 0, 30878, 3133.273, 516.41486, 89.03757, 4.5553093, 8, 0, 'Vesperon - Group 0 - Vesperon Controller');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (58542, 58685, 58793);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 58542, 0, 0, 31, 0, 3, 31138, 0, 0, 0, 0, '', 'Hatch Eggs - target Tenebron Egg Controller'),
(13, 1, 58685, 0, 0, 31, 0, 3, 30882, 0, 0, 0, 0, '', 'Hatch Eggs Effect - target Twilight Egg'),
(13, 1, 58793, 0, 0, 31, 0, 3, 31204, 0, 0, 0, 0, '', 'Hatch Eggs - target Sartharion Twilight Egg');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (61190, 58542, 57948, 58853, 57988, 57935, 58835);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(61190, 'EG_spell_obsidian_sanctum_twilight_shift_removal'),
(58542, 'EG_spell_obsidian_sanctum_hatch_eggs'),
(57948, 'EG_spell_obsidian_sanctum_twilight_torment'),
(58853, 'EG_spell_obsidian_sanctum_twilight_torment'),
(57935, 'EG_spell_obsidian_sanctum_twilight_torment_proc'),
(58835, 'EG_spell_obsidian_sanctum_twilight_torment_proc');

DELETE FROM `spawn_group` WHERE `spawnType` = 1 AND `spawnId` IN (6409, 6410, 6411, 6412);
DELETE FROM `gameobject_addon` WHERE `guid` IN (6409, 6410, 6411, 6412);
DELETE FROM `gameobject` WHERE `guid` IN (6409, 6410, 6411, 6412);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (61254, 61632);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(61254, 'EG_spell_sartharion_fetched_drakes'),
(61632, 'EG_spell_sartharion_fetched_drakes');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 57557;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 7, 57557, 0, 0, 26, 0, 1, 0, 0, 0, 0, 0, '', 'Pyrobuffet - target in the normal phase');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (57557, 57578, 57571, 57491, 60241);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(57557, 'EG_spell_sartharion_pyrobuffet'),
(57578, 'EG_spell_sartharion_lava_strike_selector'),
(57571, 'EG_spell_sartharion_lava_strike'),
(57491, 'EG_spell_sartharion_flame_tsunami'),
(60241, 'EG_spell_sartharion_flame_tsunami_leap');

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 28860 AND `summonerType` = 0 AND `groupId` IN (1, 2, 3, 4);
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(28860, 0, 1, 30616, 3211, 484, 57.083332, 0, 3, 14000, 'Sartharion - Group 1 - Flame Tsunami (west centre)'),
(28860, 0, 1, 30616, 3211, 532, 57.083332, 6.2308254, 3, 14000, 'Sartharion - Group 1 - Flame Tsunami (west centre)'),
(28860, 0, 1, 30616, 3211, 580, 57.083332, 0.08726646, 3, 14000, 'Sartharion - Group 1 - Flame Tsunami (west centre)'),
(28860, 0, 2, 30616, 3211, 476, 57.083332, 0.01745329, 3, 14000, 'Sartharion - Group 2 - Flame Tsunami (west side)'),
(28860, 0, 2, 30616, 3211, 492, 57.083332, 0.05235988, 3, 14000, 'Sartharion - Group 2 - Flame Tsunami (west side)'),
(28860, 0, 2, 30616, 3211, 524, 57.083332, 6.2308254, 3, 14000, 'Sartharion - Group 2 - Flame Tsunami (west side)'),
(28860, 0, 2, 30616, 3211, 540, 57.083332, 0, 3, 14000, 'Sartharion - Group 2 - Flame Tsunami (west side)'),
(28860, 0, 2, 30616, 3211, 572, 57.083332, 6.2482786, 3, 14000, 'Sartharion - Group 2 - Flame Tsunami (west side)'),
(28860, 0, 2, 30616, 3211, 588, 57.083332, 0.01745329, 3, 14000, 'Sartharion - Group 2 - Flame Tsunami (west side)'),
(28860, 0, 3, 30616, 3286, 508, 57.083332, 3.1066861, 3, 14000, 'Sartharion - Group 3 - Flame Tsunami (east centre)'),
(28860, 0, 3, 30616, 3286, 556, 57.083332, 3.1415927, 3, 14000, 'Sartharion - Group 3 - Flame Tsunami (east centre)'),
(28860, 0, 4, 30616, 3286, 500, 57.083332, 3.0717795, 3, 14000, 'Sartharion - Group 4 - Flame Tsunami (east side)'),
(28860, 0, 4, 30616, 3286, 516, 57.083332, 3.1590459, 3, 14000, 'Sartharion - Group 4 - Flame Tsunami (east side)'),
(28860, 0, 4, 30616, 3286, 548, 57.083332, 3.0892327, 3, 14000, 'Sartharion - Group 4 - Flame Tsunami (east side)'),
(28860, 0, 4, 30616, 3286, 564, 57.083332, 3.1939526, 3, 14000, 'Sartharion - Group 4 - Flame Tsunami (east side)');

DELETE FROM `creature_text` WHERE `CreatureID` = 28860 AND `GroupID` IN (7, 10);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28860, 7, 0, 'Such flammable little insects....', 14, 0, 100, 0, 0, 14099, 31363, 0, 'sartharion SAY_SARTHARION_CYCLONE'),
(28860, 7, 1, 'Your charred bones will litter the floor!', 14, 0, 100, 0, 0, 14100, 31904, 0, 'sartharion SAY_SARTHARION_CYCLONE'),
(28860, 7, 2, 'How much heat can you take?', 14, 0, 100, 0, 0, 14101, 31905, 0, 'sartharion SAY_SARTHARION_CYCLONE'),
(28860, 10, 0, 'All will be reduced to ash!', 14, 0, 100, 0, 0, 14102, 31906, 0, 'sartharion SAY_SARTHARION_TSUNAMI');

DELETE FROM `creature_text` WHERE `CreatureID` IN (30449, 30452) AND `GroupID` = 6;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(30449, 6, 0, '%s begins to open a Twilight Portal!', 41, 0, 100, 0, 0, 0, 32554, 0, 'Vesperon EMOTE_OPEN_PORTAL'),
(30452, 6, 0, '%s begins to open a Twilight Portal!', 41, 0, 100, 0, 0, 0, 32554, 0, 'Tenebron EMOTE_OPEN_PORTAL');

DELETE FROM `creature_text` WHERE `CreatureID` = 30452 AND `GroupID` IN (5, 8);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(30452, 5, 0, 'Arrogant little creatures, to challenge powers you do not yet understand.', 14, 0, 100, 0, 0, 14126, 31997, 0, 'tenebron SAY_TENEBRON_SPECIAL_1'),
(30452, 8, 0, 'I am no mere dragon. You will find that I am much, much more.', 14, 0, 100, 0, 0, 14127, 31998, 0, 'tenebron SAY_TENEBRON_SPECIAL_2');

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (30890, 31540, 31214, 31548, 30616, 30878, 31138, 31550);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(30890, 1, 1, 1, 0, 0, 0, NULL),
(31540, 1, 1, 1, 0, 0, 0, NULL),
(31214, 1, 1, 1, 0, 0, 0, NULL),
(31548, 1, 1, 1, 0, 0, 0, NULL),
(30616, 1, 1, 1, 0, 0, 0, NULL),
(30878, 1, 1, 0, 1, 0, 0, NULL),
(31138, 1, 1, 0, 1, 0, 0, NULL),
(31550, 1, 1, 0, 1, 0, 0, NULL);

UPDATE `creature_template` SET `mechanic_immune_mask` = 550189887 WHERE `entry` IN (30453, 30643, 30680, 30681, 30682, 30688, 30858, 30882, 30890, 30998, 30999, 31000, 31001, 31204, 31214, 31218, 31219, 31317, 31539, 31540, 31541, 31543, 31544, 31546, 31547, 31548);
UPDATE `creature_template` SET `exp` = 2, `minlevel` = 80, `maxlevel` = 80 WHERE `entry` IN (30641, 31521);

UPDATE `creature_loot_template` SET `MinCount` = 1, `MaxCount` = 1 WHERE `Entry` = 28860 AND `Item` = 45624;
DELETE FROM `creature_loot_template` WHERE `Entry` = 28860 AND `Item` IN (6, 7, 8) AND `Reference` = 34349;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(28860, 6, 34349, 100, 0, 2, 0, 1, 1, 'Sartharion - Emblem (one drake)'),
(28860, 7, 34349, 100, 0, 4, 0, 1, 1, 'Sartharion - Emblem (two drakes)'),
(28860, 8, 34349, 100, 0, 8, 0, 1, 1, 'Sartharion - Emblem (three drakes)');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 30643;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(30643, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 38, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'On just summoned - Self: Set in combat with current zone'),
(30643, 0, 1, 0, 54, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'On just summoned - Self: Despawn instantly'),
(30643, 0, 2, 0, 54, 0, 100, 0, 0, 0, 0, 0, 11, 47067, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'On just summoned - Self: Cast Stun Self');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 61254;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 61254, 0, 0, 31, 0, 3, 30449, 0, 0, 0, 0, '', 'Will of Sartharion - target Vesperon'),
(13, 1, 61254, 0, 1, 31, 0, 3, 30451, 0, 0, 0, 0, '', 'Will of Sartharion - target Shadron'),
(13, 1, 61254, 0, 2, 31, 0, 3, 30452, 0, 0, 0, 0, '', 'Will of Sartharion - target Tenebron');
