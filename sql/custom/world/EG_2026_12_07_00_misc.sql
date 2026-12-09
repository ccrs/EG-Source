--
DELETE FROM `creature_movement_override` WHERE `SpawnId` = 112613;
INSERT INTO `creature_movement_override` (`SpawnId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(112613, NULL, NULL, 2, NULL, NULL, NULL, NULL);
