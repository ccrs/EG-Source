--
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((18431, 'EG_spell_onyxia_bellowing_roar'), (17731, 'EG_spell_onyxia_eruption'), (69294, 'EG_spell_onyxia_eruption'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(18431, 'EG_spell_onyxia_bellowing_roar'),
(17731, 'EG_spell_onyxia_eruption'),
(69294, 'EG_spell_onyxia_eruption');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 36561;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(36561, 0, 0, 0, 0, 0, 75, 6, 15000, 15000, 30000, 30000, 11, 68958, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Blast Nova\' (No Repeat) (Dungeon)'),
(36561, 0, 1, 0, 0, 0, 90, 6, 5000, 5000, 20000, 20000, 11, 68959, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Ignite Weapon\' (No Repeat) (Dungeon)'),
(36561, 0, 2, 0, 0, 0, 80, 6, 7000, 7000, 9000, 11000, 11, 15284, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Cleave\' (No Repeat) (Dungeon)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 18431;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 2, 18431, 0, 0, 31, 0, 5, 176513, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 1, 31, 0, 5, 176514, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 2, 31, 0, 5, 176515, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 3, 31, 0, 5, 176809, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 4, 31, 0, 5, 176810, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 5, 31, 0, 5, 176811, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 6, 31, 0, 5, 176812, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 7, 31, 0, 5, 176813, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 8, 31, 0, 5, 176814, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 9, 31, 0, 5, 176815, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 10, 31, 0, 5, 176816, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 11, 31, 0, 5, 176817, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 12, 31, 0, 5, 176818, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 13, 31, 0, 5, 176819, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 14, 31, 0, 5, 176820, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 15, 31, 0, 5, 176821, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 16, 31, 0, 5, 176822, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 17, 31, 0, 5, 176823, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 18, 31, 0, 5, 176824, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 19, 31, 0, 5, 176825, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 20, 31, 0, 5, 176826, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 21, 31, 0, 5, 176827, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 22, 31, 0, 5, 176828, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 23, 31, 0, 5, 176829, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 24, 31, 0, 5, 176830, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 25, 31, 0, 5, 176831, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 26, 31, 0, 5, 176832, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 27, 31, 0, 5, 176833, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 28, 31, 0, 5, 176834, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 29, 31, 0, 5, 176835, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 30, 31, 0, 5, 176836, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 31, 31, 0, 5, 176837, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 32, 31, 0, 5, 176838, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 33, 31, 0, 5, 176839, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 34, 31, 0, 5, 176840, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 35, 31, 0, 5, 176841, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 36, 31, 0, 5, 176842, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 37, 31, 0, 5, 176908, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 38, 31, 0, 5, 176909, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 39, 31, 0, 5, 176910, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 40, 31, 0, 5, 176911, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 41, 31, 0, 5, 176912, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 42, 31, 0, 5, 176913, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 43, 31, 0, 5, 176914, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 44, 31, 0, 5, 176915, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 45, 31, 0, 5, 176916, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 46, 31, 0, 5, 176917, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 47, 31, 0, 5, 176918, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 48, 31, 0, 5, 176919, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 49, 31, 0, 5, 176920, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 50, 31, 0, 5, 176921, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure'),
(13, 2, 18431, 0, 51, 31, 0, 5, 176922, 0, 0, 0, 0, '', 'Bellowing Roar - Lava Fissure');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 22904;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 22904, 0, 0, 31, 0, 5, 179561, 0, 0, 0, 0, '', 'Heated Blade DND - Onyxia\'s Flame Breath'),
(13, 2, 22904, 0, 0, 31, 0, 5, 179561, 0, 0, 0, 0, '', 'Heated Blade DND - Onyxia\'s Flame Breath');

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299839 WHERE `entry` IN (36561, 36571, 12129, 36572);

DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((17086, 'EG_spell_onyxia_deep_breath'), (18351, 'EG_spell_onyxia_deep_breath'), (18564, 'EG_spell_onyxia_deep_breath'), (18576, 'EG_spell_onyxia_deep_breath'), (18584, 'EG_spell_onyxia_deep_breath'), (18596, 'EG_spell_onyxia_deep_breath'), (18609, 'EG_spell_onyxia_deep_breath'), (18617, 'EG_spell_onyxia_deep_breath'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(17086, 'EG_spell_onyxia_deep_breath'),
(18351, 'EG_spell_onyxia_deep_breath'),
(18564, 'EG_spell_onyxia_deep_breath'),
(18576, 'EG_spell_onyxia_deep_breath'),
(18584, 'EG_spell_onyxia_deep_breath'),
(18596, 'EG_spell_onyxia_deep_breath'),
(18609, 'EG_spell_onyxia_deep_breath'),
(18617, 'EG_spell_onyxia_deep_breath');

UPDATE `creature_template` SET `mechanic_immune_mask` = 550189887 WHERE `entry` IN (11262, 36566);

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 11262;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 11262;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(11262, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 11, 15750, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Whelp - On Just Summoned - Cast \'Rookery Whelp Spawn-in Spell\'');

DELETE FROM `creature_loot_template` WHERE `Entry` = 36538 AND `Item` = 21108;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(36538, 21108, 0, 100, 0, 1, 0, 1, 1, NULL);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 36538 AND `SourceEntry` = 21108;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(1, 36538, 21108, 0, 0, 9, 0, 8620, 0, 0, 0, 0, 0, '', 'Draconic for Dummies Chapter VI will drop only when a player have The Only Prescription (8620) in their quest log');

DELETE FROM `creature_text` WHERE `CreatureID` = 10184 AND `GroupID` = 5;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(10184, 5, 0, 'You seek to lure me from my clutch? You shall pay for your insolence!', 14, 0, 100, 0, 0, 0, 8570, 0, 'Onyxia - Boundary Evade');

DELETE FROM `disables` WHERE `sourceType` = 4 AND `entry` IN (4268, 4270);
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(4, 4268, 0, '', '', 'Onyxia\'s Lair (Level 60) - A Proper String'),
(4, 4270, 0, '', '', 'Onyxia\'s Lair (Level 60) - The Forging of Quel\'Serrar');

DELETE FROM `spell_target_position` WHERE `ID` IN (17086, 17087, 17088, 17089, 17090, 17091, 17092, 17093, 17094, 17095, 17097, 18351, 18352, 18353, 18354, 18355, 18356, 18357, 18358, 18359, 18360, 18361, 18564, 18565, 18566, 18567, 18568, 18569, 18570, 18571, 18572, 18573, 18574, 18575, 18576, 18578, 18579, 18580, 18581, 18582, 18583, 18584, 18585, 18586, 18587, 18588, 18589, 18590, 18591, 18592, 18593, 18594, 18595, 18596, 18597, 18598, 18599, 18600, 18601, 18602, 18603, 18604, 18605, 18606, 18607, 18609, 18611, 18612, 18613, 18614, 18615, 18616, 18617, 18618, 18619, 18620, 18621, 18622, 18623, 18624, 18625, 18626, 18627, 18628, 21132, 21133, 21135, 21136, 21137, 21138, 21139, 22267, 22268) AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(17086, 0, 249, 25, -216.025, -84.874, 3.142, 0),
(17087, 0, 249, 15, -216.025, -85.8052, 3.142, 0),
(17088, 0, 249, 5, -216.025, -86.0683, 3.142, 0),
(17089, 0, 249, -5, -216.025, -86.9675, 3.142, 0),
(17090, 0, 249, -15, -216.025, -88.3522, 3.142, 0),
(17091, 0, 249, -25, -216.025, -89.2463, 3.142, 0),
(17092, 0, 249, -35, -216.025, -87.4351, 3.142, 0),
(17093, 0, 249, -45, -216.025, -86.4653, 3.142, 0),
(17094, 0, 249, -55, -216.025, -85.3717, 3.142, 0),
(17095, 0, 249, -65, -216.025, -84.3052, 3.142, 0),
(17097, 0, 249, -75, -216.025, -83.395, 3.142, 0),
(18351, 0, 249, -75, -216.025, -83.395, 0.0, 0),
(18352, 0, 249, -65, -216.025, -84.3052, 0.0, 0),
(18353, 0, 249, -55, -216.025, -85.3717, 0.0, 0),
(18354, 0, 249, -45, -216.025, -86.4653, 0.0, 0),
(18355, 0, 249, -35, -216.025, -87.4351, 0.0, 0),
(18356, 0, 249, -25, -216.025, -89.2463, 0.0, 0),
(18357, 0, 249, -15, -216.025, -88.3522, 0.0, 0),
(18358, 0, 249, -5, -216.025, -86.9675, 0.0, 0),
(18359, 0, 249, 5, -216.025, -86.0683, 0.0, 0),
(18360, 0, 249, 15, -216.025, -85.8052, 0.0, 0),
(18361, 0, 249, 25, -216.025, -84.874, 0.0, 0),
(18564, 0, 249, 12, -243, -85.8115, 2.509, 0),
(18565, 0, 249, 5, -238, -83.5463, 2.509, 0),
(18566, 0, 249, -2, -233, -87.0423, 2.509, 0),
(18567, 0, 249, -9, -228, -87.2249, 2.509, 0),
(18568, 0, 249, -16, -223, -88.4193, 2.509, 0),
(18569, 0, 249, -23, -218, -89.118, 2.509, 0),
(18570, 0, 249, -30, -213, -88.7968, 2.509, 0),
(18571, 0, 249, -37, -208, -85.7672, 2.509, 0),
(18572, 0, 249, -42, -203, -85.7496, 2.509, 0),
(18573, 0, 249, -49, -198, -86.0707, 2.509, 0),
(18574, 0, 249, -56, -193, -95.3709, 2.509, 0),
(18575, 0, 249, -63, -188, -84.9507, 2.509, 0),
(18576, 0, 249, -15, -245, -87.5753, 1.571, 0),
(18578, 0, 249, -15, -235, -88.0806, 1.571, 0),
(18579, 0, 249, -15, -225, -88.2034, 1.571, 0),
(18580, 0, 249, -15, -215, -88.3604, 1.571, 0),
(18581, 0, 249, -15, -205, -88.2501, 1.571, 0),
(18582, 0, 249, -15, -195, -87.9789, 1.571, 0),
(18583, 0, 249, -15, -185, -87.619, 1.571, 0),
(18584, 0, 249, -63, -235, -84.7973, 0.633, 0),
(18585, 0, 249, -56, -230, -85.3849, 0.633, 0),
(18586, 0, 249, -49, -225, -85.9159, 0.633, 0),
(18587, 0, 249, -42, -220, -86.5724, 0.633, 0),
(18588, 0, 249, -37, -215, -86.8173, 0.633, 0),
(18589, 0, 249, -30, -210, -88.7968, 0.633, 0),
(18590, 0, 249, -23, -205, -89.0804, 0.633, 0),
(18591, 0, 249, -16, -200, -88.152, 0.633, 0),
(18592, 0, 249, -9, -195, -87.5513, 0.633, 0),
(18593, 0, 249, -2, -190, -87.1019, 0.633, 0),
(18594, 0, 249, 5, -185, -86.8609, 0.633, 0),
(18595, 0, 249, 12, -180, -85.7109, 0.633, 0),
(18596, 0, 249, -63, -188, -84.9507, 5.65, 0),
(18597, 0, 249, -56, -193, -95.3709, 5.65, 0),
(18598, 0, 249, -49, -198, -86.0707, 5.65, 0),
(18599, 0, 249, -42, -203, -85.7496, 5.65, 0),
(18600, 0, 249, -37, -208, -85.7672, 5.65, 0),
(18601, 0, 249, -30, -213, -88.7968, 5.65, 0),
(18602, 0, 249, -23, -218, -89.118, 5.65, 0),
(18603, 0, 249, -16, -223, -88.4193, 5.65, 0),
(18604, 0, 249, -9, -228, -87.2249, 5.65, 0),
(18605, 0, 249, -2, -233, -87.0423, 5.65, 0),
(18606, 0, 249, 5, -238, -83.5463, 5.65, 0),
(18607, 0, 249, 12, -243, -85.8115, 5.65, 0),
(18609, 0, 249, -15, -185, -87.619, 4.712, 0),
(18611, 0, 249, -15, -195, -87.9789, 4.712, 0),
(18612, 0, 249, -15, -205, -88.2501, 4.712, 0),
(18613, 0, 249, -15, -215, -88.3604, 4.712, 0),
(18614, 0, 249, -15, -225, -88.2034, 4.712, 0),
(18615, 0, 249, -15, -235, -88.0806, 4.712, 0),
(18616, 0, 249, -15, -245, -87.5753, 4.712, 0),
(18617, 0, 249, 12, -180, -85.7109, 3.774, 0),
(18618, 0, 249, -63, -235, -84.7873, 3.774, 0),
(18619, 0, 249, 5, -185, -86.8609, 3.774, 0),
(18620, 0, 249, -2, -190, -87.1019, 3.774, 0),
(18621, 0, 249, -9, -195, -87.5513, 3.774, 0),
(18622, 0, 249, -16, -200, -88.152, 3.774, 0),
(18623, 0, 249, -23, -205, -89.0804, 3.774, 0),
(18624, 0, 249, -30, -210, -88.7968, 3.774, 0),
(18625, 0, 249, -37, -215, -86.8173, 3.774, 0),
(18626, 0, 249, -42, -220, -86.5724, 3.774, 0),
(18627, 0, 249, -49, -225, -85.9159, 3.774, 0),
(18628, 0, 249, -56, -230, -85.3849, 3.774, 0),
(21132, 0, 249, -120.471, -214.335, -71.9481, 3.142, 0),
(21133, 0, 249, -142.719, -213.206, -68.8335, 3.142, 0),
(21135, 0, 249, -162.585, -205.683, -68.7282, 3.142, 0),
(21136, 0, 249, -194.92, -206.546, -68.7282, 3.142, 0),
(21137, 0, 249, -173.573, -186.406, -66.1293, 3.142, 0),
(21138, 0, 249, -164.067, -164.104, -59.5405, 3.142, 0),
(21139, 0, 249, -144.485, -149.742, -53.8462, 3.142, 0),
(22267, 0, 249, -85, -216.025, -82.5516, 3.142, 0),
(22268, 0, 249, -96.8227, -214.425, -82.2065, 3.142, 0);

DELETE FROM `spell_target_position` WHERE `ID` IN (22191, 22192, 22193, 22194, 22195, 22196, 22197, 22198, 22199, 22200, 22201, 22202) AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(22191, 0, 249, -42.4794, -270.487, -92.11, 0, 0),
(22192, 0, 249, -59.0983, -269.976, -94.3079, 0, 0),
(22193, 0, 249, -72.5971, -264.395, -94.267, 0, 0),
(22194, 0, 249, -88.7517, -259.617, -93.7426, 0, 0),
(22195, 0, 249, -104.072, -244.79, -94.0876, 0, 0),
(22196, 0, 249, -106.875, -223.247, -94.6765, 0, 0),
(22197, 0, 249, -107.076, -197.489, -94.1113, 0, 0),
(22198, 0, 249, -102.751, -181.577, -94.06, 0, 0),
(22199, 0, 249, -89.9793, -171.261, -93.8249, 0, 0),
(22200, 0, 249, -72.6705, -164.756, -94.2678, 0, 0),
(22201, 0, 249, -50.8834, -159.992, -93.6519, 0, 0),
(22202, 0, 249, -40.259, -158.961, -91.75, 0, 0);

UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `guid` BETWEEN 150444 AND 150562 AND `id` = 176511;
