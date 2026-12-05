--
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 36561;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(36561, 0, 0, 0, 0, 0, 75, 6, 15000, 15000, 30000, 30000, 11, 68958, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Blast Nova\' (Dungeon)'),
(36561, 0, 1, 0, 0, 0, 90, 6, 5000, 5000, 20000, 20000, 11, 68959, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Ignite Weapon\' (Dungeon)'),
(36561, 0, 2, 0, 0, 0, 80, 6, 7000, 7000, 9000, 11000, 11, 15284, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Cleave\' (Dungeon)');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 11262;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(11262, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 38, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Whelp - On Just Summoned - Set In Combat With Zone'),
(11262, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 11, 15750, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Whelp - On Link - Cast \'Rookery Whelp Spawn-in Spell\'');

UPDATE `creature_template` SET `unit_flags` = 2 WHERE `entry` IN (11262, 36566);

DELETE FROM `spell_script_names` WHERE `spell_id` = 15750 AND `ScriptName` = 'EG_spell_rookery_whelp_spawn_in';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(15750, 'EG_spell_rookery_whelp_spawn_in');
