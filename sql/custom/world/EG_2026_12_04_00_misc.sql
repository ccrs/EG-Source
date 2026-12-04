--
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((18431, 'EG_spell_onyxia_disturb_lava_fissure'), (17731, 'EG_spell_onyxia_disturb_lava_fissure'), (69294, 'EG_spell_onyxia_disturb_lava_fissure'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(18431, 'EG_spell_onyxia_disturb_lava_fissure'),
(17731, 'EG_spell_onyxia_disturb_lava_fissure'),
(69294, 'EG_spell_onyxia_disturb_lava_fissure');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 36561;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(36561, 0, 0, 0, 0, 0, 75, 6, 15000, 15000, 30000, 30000, 11, 68958, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Blast Nova\' (No Repeat) (Dungeon)'),
(36561, 0, 1, 0, 0, 0, 90, 6, 5000, 5000, 20000, 20000, 11, 68959, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Ignite Weapon\' (No Repeat) (Dungeon)'),
(36561, 0, 2, 0, 0, 0, 80, 6, 7000, 7000, 9000, 11000, 11, 15284, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Onyxian Lair Guard - In Combat - Cast \'Cleave\' (No Repeat) (Dungeon)');
