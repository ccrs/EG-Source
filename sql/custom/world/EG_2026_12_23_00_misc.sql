--
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'EG_npc_loken_controller' WHERE `entry` = 30492;

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 28923 AND `summonerType` = 0 AND `groupId` = 1;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(28923, 0, 1, 30492, 1178.6339, 34.235676, 60.812683, 3.0019662, 8, 0, 'Loken - Group 1 - Loken Controller');
