--
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 28234;
UPDATE `creature` SET `ScriptName` = 'npc_tribuna_controller' WHERE `guid` = 126791;

UPDATE `creature` SET `MovementType` = 0, `wander_distance` = 0 WHERE `guid` IN (126806, 126807);

DELETE FROM `creature_movement_override` WHERE `SpawnId` = 126801;
INSERT INTO `creature_movement_override` (`SpawnId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(126801, NULL, NULL, NULL, NULL, NULL, NULL, 0);

DELETE FROM `creature_template_addon` WHERE `entry` = 31366;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(31366, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, '');

UPDATE `creature` SET `StringId` = 'HoSTribunalKaddrak' WHERE `guid` = 126805;
UPDATE `creature` SET `StringId` = 'HoSTribunalKaddrakEye' WHERE `guid` = 126804;
UPDATE `creature` SET `StringId` = 'HoSTribunalKaddrakTribunalEye' WHERE `guid` = 126793;
UPDATE `creature` SET `StringId` = 'HoSTribunalMarnak' WHERE `guid` = 126802;
UPDATE `creature` SET `StringId` = 'HoSTribunalMarnakEye' WHERE `guid` = 126803;
UPDATE `creature` SET `StringId` = 'HoSTribunalMarnakTriggerEye' WHERE `guid` = 126811;
UPDATE `creature` SET `StringId` = 'HoSTribunalAbedneum' WHERE `guid` = 126807;
UPDATE `creature` SET `StringId` = 'HoSTribunalAbedneumEye' WHERE `guid` = 126806;
UPDATE `creature` SET `StringId` = 'HoSTribunalAbedneumTriggerEye' WHERE `guid` = 126814;
UPDATE `creature` SET `StringId` = 'HoSTribunalController' WHERE `guid` = 126791;
UPDATE `creature` SET `StringId` = 'HoSTribunalProtectorStalker' WHERE `guid` = 126808;
UPDATE `creature` SET `StringId` = 'HoSTribunalStormcallerStalker' WHERE `guid` = 126809;
UPDATE `creature` SET `StringId` = 'HoSTribunalCustodianStalker' WHERE `guid` = 126810;
UPDATE `creature` SET `StringId` = 'HoSTribunalBrann' WHERE `guid` = 126801;
UPDATE `creature` SET `StringId` = 'HoSTribunalLightningConstruct1' WHERE `guid` = 126746;
UPDATE `creature` SET `StringId` = 'HoSTribunalLightningConstruct2' WHERE `guid` = 126749;
UPDATE `creature` SET `StringId` = 'HoSTribunalLightningConstruct3' WHERE `guid` = 126750;

DELETE FROM `spawn_group_template` WHERE `groupId` = 1044;
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(1044, 'Halls of Stone - Sjonnir Brann', 4);

DELETE FROM `creature` WHERE `guid` = 300765;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(300765, 28070, 599, 0, 0, 3, 1, 0, 0, 1199.685, 667.15497, 196.32364, 3.124139, 30, 0, 0, 75600, 0, 0, 0, 0, 0, 'EG_npc_brann_hos_sjonnir', 'HoSSjonnirBrann', 12340);

DELETE FROM `creature_addon` WHERE `guid` = 300765;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(300765, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, '');

DELETE FROM `spawn_group` WHERE `spawnType` = 0 AND `spawnId` = 300765;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(1044, 0, 300765);

DELETE FROM `instance_spawn_groups` WHERE `instanceMapId` = 599 AND `bossStateId` = 2 AND `bossStates` = 8 AND `spawnGroupId` = 1044;
INSERT INTO `instance_spawn_groups` (`instanceMapId`, `bossStateId`, `bossStates`, `spawnGroupId`, `flags`) VALUES
(599, 2, 8, 1044, 1);

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'EG_npc_tribunal_dark_matter' WHERE `entry` = 28235;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 28235 AND `source_type` = 0;

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 28237;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 28237 AND `source_type` = 0;

UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` IN (27983, 27984, 27985);
UPDATE `creature_template` SET `speed_run` = 0.992063 WHERE `entry` IN (27983, 27984, 31876, 31877);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 27983 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(27983, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 11, 51774, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Rune Protector - On Just Summoned - Cast Taunt'),
(27983, 0, 1, 0, 7, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Rune Protector - On Evade - Despawn'),
(27983, 0, 2, 0, 0, 0, 100, 0, 0, 3000, 25000, 25000, 11, 22120, 0, 0, 1, 0, 0, 17, 0, 30, 0, 0, 0, 0, 0, 'Dark Rune Protector - In Combat - Cast Charge on a random player within 30 yd'),
(27983, 0, 3, 0, 0, 0, 100, 0, 12000, 18000, 14000, 30000, 11, 42724, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dark Rune Protector - In Combat - Cast Cleave');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 27984 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(27984, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 11, 51774, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Rune Stormcaller - On Just Summoned - Cast Taunt'),
(27984, 0, 1, 0, 7, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Rune Stormcaller - On Evade - Despawn'),
(27984, 0, 2, 0, 0, 0, 100, 2, 5000, 11000, 3000, 5000, 11, 12167, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dark Rune Stormcaller - In Combat - Cast Lightning Bolt (Normal)'),
(27984, 0, 3, 0, 0, 0, 100, 4, 5000, 11000, 3000, 5000, 11, 59863, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dark Rune Stormcaller - In Combat - Cast Lightning Bolt (Heroic)'),
(27984, 0, 4, 0, 0, 0, 100, 3, 11000, 16000, 0, 0, 11, 15654, 0, 0, 0, 0, 0, 5, 30, 1, 0, 0, 0, 0, 0, 'Dark Rune Stormcaller - In Combat - Cast Shadow Word: Pain on a random player (Normal)'),
(27984, 0, 5, 0, 0, 0, 100, 5, 11000, 16000, 0, 0, 11, 59864, 0, 0, 0, 0, 0, 5, 30, 1, 0, 0, 0, 0, 0, 'Dark Rune Stormcaller - In Combat - Cast Shadow Word: Pain on a random player (Heroic)');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 27985 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(27985, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 11, 51774, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Iron Golem Custodian - On Just Summoned - Cast Taunt'),
(27985, 0, 1, 0, 7, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Iron Golem Custodian - On Evade - Despawn'),
(27985, 0, 2, 0, 0, 0, 100, 0, 11000, 17000, 13000, 20000, 11, 33661, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Iron Golem Custodian - In Combat - Cast Crush Armor'),
(27985, 0, 3, 0, 0, 0, 100, 2, 23000, 34000, 27000, 27000, 11, 12734, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Iron Golem Custodian - In Combat - Cast Ground Smash (Normal)'),
(27985, 0, 4, 0, 0, 0, 100, 4, 23000, 34000, 27000, 27000, 11, 59865, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Iron Golem Custodian - In Combat - Cast Ground Smash (Heroic)');

DELETE FROM `creature_text` WHERE `CreatureID` = 28070 AND `GroupID` IN (9, 10, 11, 30, 31, 33);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28070, 9, 0, 'Take a moment and relish this with me. Soon... all will be revealed. Okay then, let''s do this!', 14, 0, 100, 4, 0, 14247, 30523, 0, 'brann SAY_EVENT_INTRO_1'),
(28070, 10, 0, 'Now keep an eye out! I''ll have this licked in two shakes of a--', 14, 0, 100, 432, 0, 14248, 30552, 0, 'brann SAY_EVENT_INTRO_2'),
(28070, 11, 0, 'Oh, that doesn''t sound good. We might have a complication or two...', 14, 0, 100, 1, 0, 14249, 30553, 0, 'brann SAY_EVENT_A_1'),
(28070, 30, 0, 'Loken?! That''s downright bothersome... We might''ve neutralized the iron dwarves, but I''d lay odds there''s another machine somewhere else churnin'' out a whole mess o'' these iron vrykul!', 14, 0, 100, 1, 0, 14278, 28591, 0, 'brann SAY_VICTORY_SJONNIR_1'),
(28070, 31, 0, 'I''ll use the forge to make batches o'' earthen to stand guard... But our greatest challenge still remains: find and stop Loken!', 14, 0, 100, 1, 0, 14279, 30584, 0, 'brann SAY_VICTORY_SJONNIR_2'),
(28070, 33, 0, 'You''re right, I can come back to this later. I think it''s time to see what''s behind the door near the entrance. I''m going to sneak over there, nice and quiet. Meet me at the door and I''ll get us in.', 14, 0, 100, 0, 0, 0, 33003, 0, 'brann SAY_ENTRANCE_MEET_SESSION_ENDED');

DELETE FROM `creature_text` WHERE `CreatureID` = 30899 AND `GroupID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(30899, 0, 0, 'Warning: life form pattern not recognized. Archival processing terminated.  Continued interference will result in targeted response.', 14, 0, 100, 0, 0, 13765, 29561, 0, 'brann SAY_EVENT_INTRO_3_ABED');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (51001, 51136, 59867, 51288, 51774, 50626, 50639, 50640, 50627, 50645, 50646);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 51001, 0, 0, 31, 0, 3, 28235, 0, '', 0, 0, 0, '', 'Dark Matter - target Dark Matter'),
(13, 1, 51001, 0, 1, 31, 0, 3, 30897, 0, '', 0, 0, 0, '', 'Dark Matter - target Marnak'),
(13, 1, 51001, 0, 2, 31, 0, 3, 22515, 0, '', 0, 0, 0, '', 'Dark Matter - target World Trigger'),
(13, 1, 51136, 0, 0, 31, 0, 3, 28265, 0, '', 0, 0, 0, '', 'Searing Gaze - target Searing Gaze'),
(13, 1, 51136, 0, 1, 31, 0, 3, 30899, 0, '', 0, 0, 0, '', 'Searing Gaze - target Abedneum'),
(13, 1, 51136, 0, 2, 31, 0, 3, 22515, 0, '', 0, 0, 0, '', 'Searing Gaze - target World Trigger'),
(13, 1, 59867, 0, 0, 31, 0, 3, 28265, 0, '', 0, 0, 0, '', 'Searing Gaze - target Searing Gaze'),
(13, 1, 59867, 0, 1, 31, 0, 3, 30899, 0, '', 0, 0, 0, '', 'Searing Gaze - target Abedneum'),
(13, 1, 59867, 0, 2, 31, 0, 3, 22515, 0, '', 0, 0, 0, '', 'Searing Gaze - target World Trigger'),
(13, 1, 51288, 0, 0, 31, 0, 3, 27983, 0, '', 0, 0, 0, '', 'Kill Tribunal Add - target Dark Rune Protector'),
(13, 1, 51288, 0, 1, 31, 0, 3, 27984, 0, '', 0, 0, 0, '', 'Kill Tribunal Add - target Dark Rune Stormcaller'),
(13, 1, 51288, 0, 2, 31, 0, 3, 27985, 0, '', 0, 0, 0, '', 'Kill Tribunal Add - target Iron Golem Custodian'),
(13, 1, 51774, 0, 0, 31, 0, 3, 28070, 0, '', 0, 0, 0, '', 'Taunt - target Brann Bronzebeard'),
(13, 3, 50626, 0, 0, 58, 0, 0, 0, 0, 'HoSTribunalLightningConstruct1', 0, 0, 0, '', 'Lightning Channel - target Lightning Construct 1'),
(13, 3, 50639, 0, 0, 58, 0, 0, 0, 0, 'HoSTribunalLightningConstruct2', 0, 0, 0, '', 'Lightning Channel - target Lightning Construct 2'),
(13, 3, 50640, 0, 0, 58, 0, 0, 0, 0, 'HoSTribunalLightningConstruct3', 0, 0, 0, '', 'Lightning Channel - target Lightning Construct 3'),
(13, 7, 50627, 0, 0, 58, 0, 0, 0, 0, 'HoSTribunalLightningConstruct1', 0, 0, 0, '', 'Overload - target Lightning Construct 1'),
(13, 7, 50645, 0, 0, 58, 0, 0, 0, 0, 'HoSTribunalLightningConstruct2', 0, 0, 0, '', 'Overload - target Lightning Construct 2'),
(13, 7, 50646, 0, 0, 58, 0, 0, 0, 0, 'HoSTribunalLightningConstruct3', 0, 0, 0, '', 'Overload - target Lightning Construct 3');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (51774, 51001, 51136, 59867);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(51774, 'EG_spell_hos_taunt'),
(51001, 'EG_spell_hos_dark_matter_beam'),
(51136, 'EG_spell_hos_searing_gaze_beam'),
(59867, 'EG_spell_hos_searing_gaze_beam');
