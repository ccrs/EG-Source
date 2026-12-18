--
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 44270;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 44270, 0, 0, 31, 0, 3, 24707, 0, 0, 0, 0, '', 'Breathing Tube - target Buoy');

DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((50002, 'EG_spell_item_breathing_tube'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(50002, 'EG_spell_item_breathing_tube');
