--
DELETE FROM `creature_summon_groups` WHERE `summonerType` = 0 AND ((`summonerId` IN (30451, 30449) AND `groupId` = 1) OR (`summonerId` = 30878 AND `groupId` = 4));
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(30878, 0, 4, 31219, 3235, 546, 58.63766, 0, 8, 0, 'Vesperon Controller - Group 4 - Acolyte of Vesperon'),
(30451, 0, 1, 30878, 3245.115, 525.84845, 59.016212, 4.5727625, 8, 0, 'Shadron - Group 1 - Vesperon Controller'),
(30449, 0, 1, 30878, 3245.115, 525.84845, 59.016212, 4.5727625, 8, 0, 'Vesperon - Group 1 - Vesperon Controller');
