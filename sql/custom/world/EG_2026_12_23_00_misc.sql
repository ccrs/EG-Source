--
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'EG_npc_loken_controller' WHERE `entry` = 30492;

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 28923 AND `summonerType` = 0 AND `groupId` = 1;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(28923, 0, 1, 30492, 1178.6339, 34.235676, 60.812683, 3.0019662, 8, 0, 'Loken - Group 1 - Loken Controller');

UPDATE `creature_template` SET `unit_flags` = 64 WHERE `entry` IN (26638, 31351);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (26638, 31351);

DELETE FROM `creature_movement_override` WHERE `SpawnId` IN (127445, 127446, 127447);
INSERT INTO `creature_movement_override` (`SpawnId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(127445, 0, 0, 1, 0, 0, 0, NULL),
(127446, 0, 0, 1, 0, 0, 0, NULL),
(127447, 0, 0, 1, 0, 0, 0, NULL);

UPDATE `creature` SET `wander_distance` = 0, `MovementType` = 2, `unit_flags` = 33554496 WHERE `guid` IN (127445, 127446, 127447);

UPDATE `creature_addon` SET `path_id` = 10195600 WHERE `guid` = 127445;
UPDATE `creature_addon` SET `path_id` = 10195680 WHERE `guid` = 127446;
UPDATE `creature_addon` SET `path_id` = 10195760 WHERE `guid` = 127447;

DELETE FROM `waypoint_data` WHERE `id` IN (10195600, 10195680, 10195760);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`) VALUES
(10195600, 1, -438.38684, -607.6096, 91.21667, NULL, 0, 1, 0, 100),
(10195600, 2, -423.83267, -612.3327, 90.67658, NULL, 0, 1, 0, 100),
(10195600, 3, -389.53287, -612.72864, 105.06541, NULL, 0, 1, 0, 100),
(10195600, 4, -363.89102, -609.38165, 99.78773, NULL, 0, 1, 0, 100),
(10195600, 5, -337.14856, -610.87775, 94.64784, NULL, 0, 1, 0, 100),
(10195600, 6, -312.50586, -614.72876, 93.03674, NULL, 0, 1, 0, 100),
(10195600, 7, -307.03262, -608.3059, 94.64784, NULL, 0, 1, 0, 100),
(10195600, 8, -302.7211, -591.74884, 90.953384, NULL, 0, 1, 0, 100),
(10195600, 9, -317.76096, -578.3563, 91.17562, NULL, 0, 1, 0, 100),
(10195600, 10, -342.09097, -576.9378, 82.89781, NULL, 0, 1, 0, 100),
(10195600, 11, -368.631, -570.0369, 91.23116, NULL, 0, 1, 0, 100),
(10195600, 12, -392.6887, -577.3012, 93.20344, NULL, 0, 1, 0, 100),
(10195600, 13, -418.5498, -576.0954, 93.67457, NULL, 0, 1, 0, 100),
(10195600, 14, -445.5535, -586.80255, 99.2024, NULL, 0, 1, 0, 100),
(10195600, 15, -439.7539, -606.2521, 91.48019, NULL, 0, 1, 0, 100),
(10195680, 1, -450.70963, -586.56696, 94.80554, NULL, 0, 1, 0, 100),
(10195680, 2, -412.12576, -585.35645, 102.80558, NULL, 0, 1, 0, 100),
(10195680, 3, -390.0012, -584.754, 93.05558, NULL, 0, 1, 0, 100),
(10195680, 4, -365.26694, -582.92786, 84.58336, NULL, 0, 1, 0, 100),
(10195680, 5, -341.20605, -584.8019, 90.555565, NULL, 0, 1, 0, 100),
(10195680, 6, -339.41684, -584.7126, 90.70774, NULL, 0, 1, 0, 100),
(10195680, 7, -313.6155, -588.91785, 99.12439, NULL, 0, 1, 0, 100),
(10195680, 8, -307.0344, -603.3442, 89.29108, NULL, 0, 1, 0, 100),
(10195680, 9, -308.59283, -615.233, 94.12437, NULL, 0, 1, 0, 100),
(10195680, 10, -336.55045, -613.4651, 103.02788, NULL, 0, 1, 0, 100),
(10195680, 11, -372.7876, -611.13324, 83.86108, NULL, 0, 1, 0, 100),
(10195680, 12, -411.4975, -609.3278, 94.52781, NULL, 0, 1, 0, 100),
(10195680, 13, -428.1801, -611.68665, 96.58336, NULL, 0, 1, 0, 100),
(10195680, 14, -455.64474, -611.6349, 89.30556, NULL, 0, 1, 0, 100),
(10195680, 15, -459.34528, -602.40704, 93.27781, NULL, 0, 1, 0, 100),
(10195760, 1, -430.9501, -615.73157, 87.18017, NULL, 0, 1, 0, 100),
(10195760, 2, -413.03494, -612.5042, 85.26349, NULL, 0, 1, 0, 100),
(10195760, 3, -397.371, -614.7179, 100.2635, NULL, 0, 1, 0, 100),
(10195760, 4, -381.21085, -615.52527, 108.40246, NULL, 0, 1, 0, 100),
(10195760, 5, -356.15402, -614.9754, 93.485695, NULL, 0, 1, 0, 100),
(10195760, 6, -334.0612, -616.4666, 95.18014, NULL, 0, 1, 0, 100),
(10195760, 7, -308.0574, -614.7996, 99.34679, NULL, 0, 1, 0, 100),
(10195760, 8, -302.90665, -609.9819, 97.430145, NULL, 0, 1, 0, 100),
(10195760, 9, -302.21875, -599.83966, 93.9024, NULL, 0, 1, 0, 100),
(10195760, 10, -314.42032, -593.4641, 94.56905, NULL, 0, 1, 0, 100),
(10195760, 11, -326.91336, -588.1448, 97.5691, NULL, 0, 1, 0, 100),
(10195760, 12, -338.75775, -593.48535, 99.68959, NULL, 0, 1, 0, 100),
(10195760, 13, -353.5814, -596.65906, 94.93961, NULL, 0, 1, 0, 100),
(10195760, 14, -359.62637, -604.0423, 96.10636, NULL, 0, 1, 0, 100),
(10195760, 15, -373.65164, -604.654, 102.35624, NULL, 0, 1, 0, 100),
(10195760, 16, -396.5841, -604.67896, 90.46737, NULL, 0, 1, 0, 100),
(10195760, 17, -409.11545, -598.3782, 90.13404, NULL, 0, 1, 0, 100),
(10195760, 18, -427.25943, -596.14636, 88.046074, NULL, 0, 1, 0, 100),
(10195760, 19, -429.63824, -596.3548, 88.06904, NULL, 0, 1, 0, 100),
(10195760, 20, -437.40192, -601.7437, 87.87458, NULL, 0, 1, 0, 100),
(10195760, 21, -444.68826, -607.2684, 91.04124, NULL, 0, 1, 0, 100),
(10195760, 22, -442.9845, -614.8213, 87.20793, NULL, 0, 1, 0, 100);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-127445, -127446, -127447) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-127445, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Risen Drakkari Bat Rider - On Respawn - Set Reactstate Passive'),
(-127446, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Risen Drakkari Bat Rider - On Respawn - Set Reactstate Passive'),
(-127447, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Risen Drakkari Bat Rider - On Respawn - Set Reactstate Passive');

UPDATE `creature_template` SET `unit_flags2` = 0 WHERE `entry` IN (30641, 31521, 30688, 31544);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (30882, 31539, 30641, 31521, 30494);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(30882, 1, 1, 0, 1, 0, 0, NULL),
(31539, 1, 1, 0, 1, 0, 0, NULL),
(30641, 1, 1, 0, 1, 0, 0, NULL),
(31521, 1, 1, 0, 1, 0, 0, NULL),
(30494, 1, 1, 0, 1, 0, 0, NULL);

DELETE FROM `creature_template_addon` WHERE `entry` IN (30688, 31544);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(30688, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, '41408'),
(31544, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, '41408');

DELETE FROM `spell_script_names` WHERE `spell_id` = 57795;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(57795, 'EG_spell_volazj_twisted_visage_devastate');

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 28465;

DELETE FROM `creature_movement_override` WHERE `SpawnId` IN (100536, 100540);
INSERT INTO `creature_movement_override` (`SpawnId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(100536, 1, 1, 1, 0, 0, 0, NULL),
(100540, 1, 1, 1, 0, 0, 0, NULL);

UPDATE `creature` SET `ScriptName` = 'EG_npc_heb_drakkar_striker_flying' WHERE `guid` IN (100536, 100540);

DELETE FROM `creature_text` WHERE `CreatureID` = 26793 AND `GroupID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(26793, 0, 0, '%s begins to emerge from its Seed Pod.', 16, 0, 100, 0, 0, 0, 30521, 0, 'Crystalline Frayer SAY_EMERGE');

UPDATE `creature` SET `wander_distance` = 7, `MovementType` = 1 WHERE `guid` IN (126619, 126620, 126621, 126622, 126623, 126624, 126625, 126626, 126627, 126628, 126629, 126630, 126631, 126632, 126633, 126634, 126635, 126636, 126637, 126638, 126639, 126640, 126641, 126642, 126643, 126644, 126645, 126646, 126647, 126648, 126649, 126650, 126651, 126652, 126653, 126654, 126655, 126656, 126657, 126658, 126659, 126660, 126661, 126662);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (52067, 57056);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 3, 52067, 0, 0, 32, 0, 16, 0, 0, '', 0, 0, 0, '', 'Aura of Regeneration - target players'),
(13, 7, 57056, 0, 0, 32, 0, 16, 0, 0, '', 0, 0, 0, '', 'Aura of Regeneration - target players');

DELETE FROM `creature` WHERE `guid` = 300766;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(300766, 28465, 571, 0, 0, 1, 1, 0, 1, 5945.9, -3694.9072, 400.3763, 4.0815, 300, 0, 0, 1, 0, 2, 0, 0, 0, 'EG_npc_heb_drakkar_striker_flying', NULL, 12340);

DELETE FROM `creature_addon` WHERE `guid` = 300766;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(300766, 24061280, 9074, 0, 0, 0, 0, 1, 0, 0, 0, '52065');

DELETE FROM `creature_movement_override` WHERE `SpawnId` = 300766;
INSERT INTO `creature_movement_override` (`SpawnId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(300766, 1, 1, 1, 0, 0, 0, NULL);

DELETE FROM `waypoint_data` WHERE `id` = 24061280;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`) VALUES
(24061280, 1, 5921.605, -3728.1663, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 2, 5884.7603, -3766.2527, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 3, 5829.903, -3816.3633, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 4, 5780.5127, -3826.9019, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 5, 5757.299, -3777.361, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 6, 5768.0356, -3712.4739, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 7, 5829.484, -3646.066, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 8, 5890.6465, -3624.8762, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 9, 5934.2026, -3649.1077, 400.3763, NULL, 0, 1, 0, 100),
(24061280, 10, 5945.9, -3694.9072, 400.3763, NULL, 0, 1, 0, 100);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 52064;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 52064, 0, 0, 31, 0, 3, 28387, 0, '', 0, 0, 0, '', 'Throw Bomb - target Zim''Torga Defender');
