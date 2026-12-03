--
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` IN (34781, 34990, 34995, 34996);

UPDATE `creature_template` SET `unit_flags` = 768 WHERE `entry` = 35909;

UPDATE `creature_template_addon` SET `auras` = '57545 57550' WHERE `entry` = 36095;

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 34996 AND `summonerType` = 0 AND `groupId` = 1;

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 649 AND `summonerType` = 2 AND `groupId` IN (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18);
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(649, 2, 1, 34796, 563.9358, 229.8299, 394.8061, 4.694936, 7, 0, 'Trial of the Crusader - Group 1 - Gormok the Impaler'),
(649, 2, 1, 36549, 563.8941, 137.3333, 405.8467, 0, 7, 0, 'Trial of the Crusader - Group 1 - Beasts Combat Stalker'),
(649, 2, 1, 35820, 563.5191, 139.7361, 393.9861, 0, 7, 0, 'Trial of the Crusader - Group 1 - Beasts Taplist'),
(649, 2, 2, 34799, 564.36, 231.48, 394.84, 1.621917, 7, 0, 'Trial of the Crusader - Group 2 - Dreadscale'),
(649, 2, 3, 35144, 549.5139, 170.1389, 394.7965, 5.009095, 7, 0, 'Trial of the Crusader - Group 3 - Acidmaw'),
(649, 2, 4, 34797, 563.72, 230.4, 394.81, 4.664, 7, 0, 'Trial of the Crusader - Group 4 - Icehowl'),
(649, 2, 5, 35458, 563.6007, 208.5278, 395.2696, 4.729842, 7, 0, 'Trial of the Crusader - Group 5 - Wilfred Fizzlebang'),
(649, 2, 6, 17965, 563.6597, 139.7569, 399.2507, 4.712389, 7, 0, 'Trial of the Crusader - Group 6 - Open Portal Target'),
(649, 2, 6, 35651, 563.6858, 139.4323, 393.9862, 4.694936, 3, 16000, 'Trial of the Crusader - Group 6 - Purple Ground Rune Argent Raid'),
(649, 2, 7, 34780, 563.8264, 140.6563, 393.9861, 4.694936, 7, 0, 'Trial of the Crusader - Group 7 - Lord Jaraxxus'),
(649, 2, 8, 35376, 598.0, 130.12, 394.73, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 596.19, 123.86, 394.71, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 594.37, 118.03, 394.68, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 605.42, 128.23, 395.29, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 603.84, 122.1, 394.83, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 601.72, 115.58, 395.29, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 599.92, 135.93, 394.74, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 592.41, 112.48, 394.68, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 607.02, 134.54, 394.84, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 8, 35376, 599.46, 109.59, 395.29, 0, 7, 0, 'Trial of the Crusader - Group 8 - Jump Target (Alliance champions)'),
(649, 2, 9, 35376, 521.9, 128.49, 394.83, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 524.24, 122.41, 394.82, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 526.31, 116.67, 394.83, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 528.96, 131.47, 394.73, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 531.4, 125.63, 394.71, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 533.65, 119.15, 394.65, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 519.92, 134.28, 395.29, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 528.11, 111.06, 395.29, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 526.42, 137.47, 394.75, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 9, 35376, 535.47, 113.01, 394.66, 0, 7, 0, 'Trial of the Crusader - Group 9 - Jump Target (Horde champions)'),
(649, 2, 10, 34497, 571.684, 204.903, 399.263, 4.59022, 7, 0, 'Trial of the Crusader - Group 10 - Fjola Lightbane'),
(649, 2, 10, 34496, 555.451, 205.889, 399.263, 4.88692, 7, 0, 'Trial of the Crusader - Group 10 - Eydis Darkbane'),
(649, 2, 10, 34567, 536.55, 164.55, 394.786, 0, 7, 0, 'Trial of the Crusader - Group 10 - Dark Essence'),
(649, 2, 10, 34567, 588.208, 115.667, 394.531, 0, 7, 0, 'Trial of the Crusader - Group 10 - Dark Essence'),
(649, 2, 10, 34568, 542.644, 117.319, 394.785, 0, 7, 0, 'Trial of the Crusader - Group 10 - Light Essence'),
(649, 2, 10, 34568, 589.743, 163.096, 394.775, 0, 7, 0, 'Trial of the Crusader - Group 10 - Light Essence'),
(649, 2, 11, 22517, 563.6996, 175.9826, 394.5042, 4.694936, 7, 0, 'Trial of the Crusader - Group 11 - World Trigger (Large AOI)'),
(649, 2, 12, 35877, 563.5712, 174.8351, 394.4954, 4.712389, 7, 0, 'Trial of the Crusader - Group 12 - The Lich King'),
(649, 2, 13, 34816, 559.14, 90.27, 395.27, 5.1138, 7, 0, 'Trial of the Crusader - Group 13 - Barrett Ramsey (Northrend Beasts)'),
(649, 2, 14, 35909, 559.14, 90.27, 395.27, 5.1138, 7, 0, 'Trial of the Crusader - Group 14 - Barrett Ramsey (Northrend Beasts heroic)'),
(649, 2, 15, 35035, 559.1528, 90.55729, 395.2734, 5.078908, 7, 0, 'Trial of the Crusader - Group 15 - Barrett Ramsey (Lord Jaraxxus)'),
(649, 2, 16, 35766, 559.1528, 90.55729, 395.2734, 5.0614, 7, 0, 'Trial of the Crusader - Group 16 - Barrett Ramsey (Faction Champions)'),
(649, 2, 17, 35770, 559.1528, 90.55729, 395.2734, 5.078908, 7, 0, 'Trial of the Crusader - Group 17 - Barrett Ramsey (Twin Val''kyr)'),
(649, 2, 18, 35771, 559.1528, 90.55729, 395.2734, 5.078908, 7, 0, 'Trial of the Crusader - Group 18 - Barrett Ramsey (The Lich King)');

DELETE FROM `script_spline_chain_waypoints` WHERE `entry` IN (34496, 34497, 34797, 34799, 35458) AND `chainId` = 1;
INSERT INTO `script_spline_chain_waypoints` (`entry`, `chainId`, `splineId`, `wpId`, `x`, `y`, `z`) VALUES
(34496, 1, 0, 0, 555.451, 205.889, 399.263),
(34496, 1, 0, 1, 555.513, 205.858, 401.2),
(34496, 1, 0, 2, 555.513, 203.608, 401.2),
(34496, 1, 0, 3, 555.263, 198.608, 401.2),
(34496, 1, 0, 4, 555.075, 179.826, 401.2),
(34496, 1, 1, 0, 555.144, 184.598, 401.2),
(34496, 1, 1, 1, 554.95, 180.117, 401.2),
(34496, 1, 1, 2, 547.7, 178.117, 401.2),
(34496, 1, 1, 3, 542.45, 176.367, 401.2),
(34496, 1, 1, 4, 540.257, 175.635, 400.775),
(34496, 1, 2, 0, 546.125, 177.295, 401.199),
(34496, 1, 2, 1, 542.296, 176.198, 401.2),
(34496, 1, 2, 2, 540.546, 175.698, 400.979),
(34496, 1, 2, 3, 540.467, 170.601, 400.759),
(34497, 1, 0, 0, 571.684, 204.903, 399.263),
(34497, 1, 0, 1, 571.738, 204.945, 401.2),
(34497, 1, 0, 2, 571.738, 203.695, 401.2),
(34497, 1, 0, 3, 571.738, 190.695, 401.2),
(34497, 1, 0, 4, 571.792, 184.486, 401.2),
(34497, 1, 1, 0, 571.75, 192.302, 401.2),
(34497, 1, 1, 1, 572.041, 190.262, 401.2),
(34497, 1, 1, 2, 572.041, 184.762, 401.2),
(34497, 1, 1, 3, 579.291, 181.012, 401.2),
(34497, 1, 1, 4, 583.332, 178.722, 401.2),
(34497, 1, 2, 0, 576.002, 182.383, 401.2),
(34497, 1, 2, 1, 579.491, 180.615, 401.2),
(34497, 1, 2, 2, 583.241, 178.615, 401.2),
(34497, 1, 2, 3, 583.491, 176.365, 401.2),
(34497, 1, 2, 4, 584.479, 167.847, 400.718),
(34797, 1, 0, 0, 563.717, 230.399, 394.813),
(34797, 1, 0, 1, 563.602, 228.031, 394.7),
(34797, 1, 0, 2, 563.714, 192.868, 394.63),
(34797, 1, 0, 3, 563.858, 176.589, 394.442),
(34797, 1, 0, 4, 563.858, 176.589, 394.442),
(34799, 1, 0, 0, 564.365, 231.483, 394.839),
(34799, 1, 0, 1, 564.127, 236.13, 394.7),
(34799, 1, 0, 2, 564.493, 221.618, 394.643),
(34799, 1, 0, 3, 563.884, 194.521, 395.245),
(34799, 1, 0, 4, 567.826, 182.769, 395.208),
(34799, 1, 0, 5, 576.535, 168.951, 394.706),
(34799, 1, 0, 6, 576.535, 168.951, 394.706),
(35458, 1, 0, 0, 563.601, 208.528, 395.27),
(35458, 1, 0, 1, 563.628, 203.768, 395.214),
(35458, 1, 0, 2, 563.726, 186.492, 394.569),
(35458, 1, 0, 3, 563.752, 181.981, 394.515),
(35458, 1, 0, 4, 563.752, 181.981, 394.515),
(35458, 1, 1, 0, 563.742, 183.675, 394.536),
(35458, 1, 1, 1, 563.694, 182.077, 394.713),
(35458, 1, 1, 2, 563.646, 172.979, 394.39),
(35458, 1, 2, 0, 563.676, 175.553, 394.426),
(35458, 1, 2, 1, 563.681, 173.016, 394.658),
(35458, 1, 2, 2, 563.681, 168.016, 394.658),
(35458, 1, 2, 3, 563.686, 161.479, 394.39),
(35458, 1, 3, 0, 563.683, 162.414, 394.388),
(35458, 1, 3, 1, 563.663, 161.522, 394.439),
(35458, 1, 3, 2, 563.663, 152.772, 394.439),
(35458, 1, 3, 3, 563.644, 149.13, 393.99);

DELETE FROM `spawn_group_template` WHERE `groupId` = 1043;
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(1043, 'Trial of the Crusader - Ending', 4);

DELETE FROM `creature` WHERE `guid` IN (300760, 300761, 300762, 300763);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`) VALUES
(300760, 36095, 649, 0, 0, 15, 1, 0, 1, 648.9167, 131.0208, 141.6161, 0, 120, 0, 0, 1, 0, 0, 0, 0, 0, 12340),
(300761, 36097, 649, 0, 0, 15, 1, 0, 0, 649.1614, 142.0399, 141.3057, 0, 120, 0, 0, 1, 0, 0, 0, 0, 0, 12340),
(300762, 35014, 649, 0, 0, 15, 1, 0, 0, 563.6094, 139.9896, 394.7843, 0, 120, 0, 0, 1, 0, 0, 0, 0, 0, 12340),
(300763, 34781, 649, 0, 0, 15, 1, 0, 0, 563.36804, 139.53125, 394.7847, 0, 120, 0, 0, 1, 0, 0, 0, 0, 0, 12340);

DELETE FROM `gameobject` WHERE `guid` = 200393;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(200393, 195682, 649, 0, 0, 15, 1, 644.625, 149.2743, 140.6015, 0, 0, 0, 0, 1, 120, 255, 1, 12340);

DELETE FROM `spawn_group` WHERE (`spawnType` = 0 AND `spawnId` IN (300760, 300761)) OR (`spawnType` = 1 AND `spawnId` = 200393);
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(1043, 0, 300760),
(1043, 0, 300761),
(1043, 1, 200393);

DELETE FROM `instance_spawn_groups` WHERE `instanceMapId` = 649 AND `bossStateId` = 5 AND `bossStates` = 8 AND `spawnGroupId` = 1043;
INSERT INTO `instance_spawn_groups` (`instanceMapId`, `bossStateId`, `bossStates`, `spawnGroupId`, `flags`) VALUES
(649, 5, 8, 1043, 1);

DELETE FROM `areatrigger_scripts` WHERE `entry` = 5562;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5562, 'at_trial_of_the_crusader_entrance');

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (12228,12229,12230,12231,12232,12233,12234,12235,12236,12237,12238,12239,12240,12241,12242,12243,12244,12245,12246,12247) AND `type` IN (0, 12, 18);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(12228, 18, 0, 0, ''),
(12229, 18, 0, 0, ''),
(12230, 18, 0, 0, ''),
(12231, 18, 0, 0, ''),
(12232, 18, 0, 0, ''),
(12233, 18, 0, 0, ''),
(12234, 18, 0, 0, ''),
(12235, 18, 0, 0, ''),
(12236, 18, 0, 0, ''),
(12237, 18, 0, 0, ''),
(12238, 18, 0, 0, ''),
(12239, 18, 0, 0, ''),
(12240, 18, 0, 0, ''),
(12241, 18, 0, 0, ''),
(12242, 18, 0, 0, ''),
(12243, 18, 0, 0, ''),
(12244, 18, 0, 0, ''),
(12245, 18, 0, 0, ''),
(12246, 18, 0, 0, ''),
(12247, 18, 0, 0, '');

UPDATE `creature_template` SET `unit_flags` = 0, `mechanic_immune_mask` = 650854271 WHERE `entry` IN (34800, 35441, 35442, 35443);
UPDATE `creature_template` SET `mechanic_immune_mask` = 650854271 WHERE `entry` IN (34796, 34799, 35144, 35438, 35439, 35440, 35511, 35512, 35513, 35514, 35515, 35516);

UPDATE `vehicle_template_accessory` SET `summontype` = 6, `summontimer` = 8000 WHERE `entry` = 34796 AND `accessory_entry` = 34800 AND `seat_id` IN (0, 1, 2, 3);

DELETE FROM `vehicle_seat_addon` WHERE `SeatEntry` = 4848;
INSERT INTO `vehicle_seat_addon` (`SeatEntry`, `SeatOrientation`, `ExitParamX`, `ExitParamY`, `ExitParamZ`, `ExitParamO`, `ExitParamValue`) VALUES
(4848, 0, 23.1, 2.7, 6.5, 0, 1);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 34796 AND `SourceEntry` = 46598;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 34796, 46598, 0, 0, 32, 0, 16, 0, 0, 1, 0, 0, '', 'Gormok the Impaler - Ride Vehicle Hardcoded - clicker is not a player');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 66341;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 66341, 0, 0, 31, 0, 3, 34800, 0, 0, 0, 0, '', 'Grab Snobold - Effect_0 hits Snobold Vassal');

UPDATE `spell_dbc` SET `Effect1` = 77, `EffectImplicitTargetA1` = 22, `EffectImplicitTargetB1` = 7, `EffectRadiusIndex1` = 9 WHERE `Id` = 66341;
UPDATE `spell_dbc` SET `Effect1` = 77, `EffectImplicitTargetA1` = 22, `EffectImplicitTargetB1` = 15, `EffectRadiusIndex1` = 28 WHERE `Id` IN (66337, 66343);
UPDATE `spell_dbc` SET `Effect1` = 77, `EffectImplicitTargetA1` = 25 WHERE `Id` = 66344;
UPDATE `spell_dbc` SET `EffectImplicitTargetA1` = 87, `EffectImplicitTargetB1` = 0 WHERE `Id` = 66319;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 6, `EffectApplyAuraName1` = 4 WHERE `Id` = 66414;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 1, `EffectApplyAuraName1` = 42, `EffectTriggerSpell1` = 66414, `ProcFlags` = 4, `ProcChance` = 100, `DurationIndex` = 21 WHERE `Id` = 66415;
UPDATE `spell_dbc` SET `Effect1` = 77, `EffectImplicitTargetA1` = 22, `EffectImplicitTargetB1` = 7, `EffectRadiusIndex1` = 28 WHERE `Id` = 66422;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 1, `EffectApplyAuraName1` = 23, `EffectAmplitude1` = 20000, `EffectTriggerSpell1` = 66422 WHERE `Id` = 66643;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 25, `EffectApplyAuraName1` = 296, `EffectMiscValue1` = 443 WHERE `Id` = 66270;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 25, `EffectApplyAuraName1` = 296, `EffectMiscValue1` = 444 WHERE `Id` = 66273;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 25, `EffectApplyAuraName1` = 296, `EffectMiscValue1` = 445 WHERE `Id` = 66274;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 25, `EffectApplyAuraName1` = 296, `EffectMiscValue1` = 496 WHERE `Id` = 68260;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 25, `EffectApplyAuraName1` = 296, `EffectMiscValue1` = 497 WHERE `Id` = 68273;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 25, `EffectApplyAuraName1` = 296, `EffectMiscValue1` = 498 WHERE `Id` = 68275;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 25, `EffectApplyAuraName1` = 296, `EffectMiscValue1` = 499 WHERE `Id` = 68276;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 1, `EffectApplyAuraName1` = 56, `EffectMiscValue1` = 34798 WHERE `Id` = 66970;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 1, `EffectApplyAuraName1` = 56, `EffectMiscValue1` = 35145 WHERE `Id` = 66971;
UPDATE `spell_dbc` SET `Effect1` = 28, `EffectImplicitTargetA1` = 73, `EffectRadiusIndex1` = 21, `EffectMiscValue1` = 35226, `EffectMiscValueB1` = 64 WHERE `Id` = 66980;
UPDATE `spell_dbc` SET `Effect1` = 28, `EffectImplicitTargetA1` = 72, `EffectRadiusIndex1` = 9, `EffectMiscValue1` = 35227, `EffectMiscValueB1` = 64 WHERE `Id` = 66981;

DELETE FROM `spell_script_names` WHERE `spell_id` = 66245 AND `ScriptName` = 'spell_gormok_ride_player';
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((66337, 'EG_spell_gormok_fire_bomb_targeting'), (66341, 'EG_spell_gormok_grab_snobold'), (66343, 'EG_spell_gormok_snobold_targeting'), (66344, 'EG_spell_gormok_snobold_launch_trigger'), (66422, 'EG_spell_gormok_assign_vehicle_record'), (66270, 'EG_spell_gormok_snobold_carrier'), (66273, 'EG_spell_gormok_snobold_carrier'), (66274, 'EG_spell_gormok_snobold_carrier'), (68260, 'EG_spell_gormok_snobold_carrier'), (68273, 'EG_spell_gormok_snobold_carrier'), (68275, 'EG_spell_gormok_snobold_carrier'), (68276, 'EG_spell_gormok_snobold_carrier'), (66732, 'EG_spell_icehowl_furious_charge_trigger'), (66733, 'EG_spell_icehowl_jump_back'), (67580, 'EG_spell_gormok_jump_to_player'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(66337, 'EG_spell_gormok_fire_bomb_targeting'),
(66341, 'EG_spell_gormok_grab_snobold'),
(66343, 'EG_spell_gormok_snobold_targeting'),
(66344, 'EG_spell_gormok_snobold_launch_trigger'),
(66422, 'EG_spell_gormok_assign_vehicle_record'),
(66270, 'EG_spell_gormok_snobold_carrier'),
(66273, 'EG_spell_gormok_snobold_carrier'),
(66274, 'EG_spell_gormok_snobold_carrier'),
(68260, 'EG_spell_gormok_snobold_carrier'),
(68273, 'EG_spell_gormok_snobold_carrier'),
(68275, 'EG_spell_gormok_snobold_carrier'),
(68276, 'EG_spell_gormok_snobold_carrier'),
(66732, 'EG_spell_icehowl_furious_charge_trigger'),
(66733, 'EG_spell_icehowl_jump_back'),
(67580, 'EG_spell_gormok_jump_to_player');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 66287;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 66287, 0, 0, 31, 0, 3, 34826, 0, 0, 0, 0, '', 'Mistress of Pain Ride Vehicle - Effect_0 hits Mistress of Pain');

DELETE FROM `spell_proc` WHERE `SpellId` = 66327;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(66327, 0, 0, 0, 0, 0, 4, 0, 0, 9335, 0, 0, 0, 100, 0, 0);

DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((67009, 'EG_spell_jaraxxus_nether_power'), (68727, 'EG_spell_mistress_spinning_pain_spike_eject'), (70110, 'EG_spell_mistress_kiss_script_effect'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(67009, 'EG_spell_jaraxxus_nether_power'),
(68727, 'EG_spell_mistress_spinning_pain_spike_eject'),
(70110, 'EG_spell_mistress_kiss_script_effect');

UPDATE `creature_template` SET `BaseAttackTime` = 1500, `flags_extra` = `flags_extra` | 2048, `mechanic_immune_mask` = 33557824 WHERE `entry` IN (34826, 35270, 35271, 35272);
UPDATE `creature_template` SET `mechanic_immune_mask` = 33555776 WHERE `entry` IN (34815, 35262);
UPDATE `creature_template` SET `mechanic_immune_mask` = 650854271 WHERE `entry` IN (35263, 35264);

UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (34815, 35262, 35263, 35264);

UPDATE `creature_model_info` SET `BoundingRadius` = 2, `CombatReach` = 4 WHERE `DisplayID` = 30039;
UPDATE `creature_model_info` SET `BoundingRadius` = 0.45, `CombatReach` = 1.5 WHERE `DisplayID` = 29442;

UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `unit_flags` = 320 WHERE `entry` IN (34441, 34442, 34443, 34444, 34445, 34447, 34448, 34449, 34450, 34451, 34453, 34454, 34455, 34456, 34458, 34459, 34460, 34461, 34463, 34465, 34466, 34467, 34468, 34469, 34470, 34471, 34472, 34473, 34474, 34475, 35662, 35663, 35664, 35665, 35666, 35667, 35668, 35669, 35670, 35671, 35672, 35673, 35674, 35675, 35676, 35680, 35681, 35682, 35683, 35684, 35685, 35686, 35687, 35688, 35689, 35690, 35691, 35692, 35693, 35694, 35695, 35696, 35697, 35699, 35700, 35701, 35702, 35703, 35704, 35705, 35706, 35707, 35708, 35709, 35710, 35711, 35712, 35713, 35714, 35715, 35716, 35718, 35719, 35720, 35721, 35722, 35723, 35724, 35725, 35726, 35728, 35729, 35730, 35731, 35732, 35733, 35734, 35735, 35736, 35737, 35738, 35739, 35740, 35741, 35742, 35743, 35744, 35745, 35746, 35747, 35748, 35749);
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` IN (34441, 34444, 34445, 34447, 34448, 34449, 34450, 34451, 34453, 34454, 34455, 34456, 34458, 34459, 34460, 34461, 34463, 34465, 34466, 34467, 34468, 34469, 34470, 34471, 34472, 34473, 34474, 34475);
UPDATE `creature_template` SET `DamageModifier` = 7.5 WHERE `entry` IN (34442, 34443, 35662, 35663, 35665, 35666, 35668, 35669, 35671, 35672, 35674, 35675, 35680, 35681, 35683, 35684, 35686, 35687, 35689, 35690, 35692, 35693, 35695, 35696, 35699, 35700, 35702, 35703, 35705, 35706, 35708, 35709, 35711, 35712, 35714, 35715, 35718, 35719, 35721, 35722, 35724, 35725, 35728, 35729, 35731, 35732, 35734, 35735, 35737, 35738, 35740, 35741, 35743, 35744, 35746, 35747);
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` IN (35664, 35667, 35670, 35673, 35676, 35682, 35685, 35688, 35691, 35694, 35697, 35701, 35704, 35707, 35710, 35713, 35716, 35720, 35723, 35726, 35730, 35733, 35736, 35739, 35742, 35745, 35748, 35749);
UPDATE `creature_template` SET `speed_run` = 0.992063 WHERE `entry` IN (35702, 35703, 35704);
UPDATE `creature_template` SET `flags_extra` = 1572865 WHERE `entry` IN (34473, 35674, 35675, 35676);
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2048 WHERE `entry` IN (34454, 34455, 34463, 34472, 35680, 35681, 35682, 35699, 35700, 35701, 35711, 35712, 35713, 35734, 35735, 35736);
UPDATE `creature_template` SET `faction` = 16 WHERE `entry` IN (35465, 36301, 36302, 36303);
UPDATE `creature_template` SET `exp` = 0 WHERE `entry` IN (35610, 35774, 35775, 35776);
UPDATE `creature_template` SET `exp` = 2 WHERE `entry` IN (36070, 36473, 36474, 36475);
UPDATE `creature_template` SET `mechanic_immune_mask` = 650854271, `flags_extra` = `flags_extra` | 1073742080 WHERE `entry` IN (34686, 34687);

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (34686, 34687) AND `Index` = 0;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(34686, 0, 65994, 12340),
(34687, 0, 65998, 12340);

UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 1, `EffectApplyAuraName1` = 77, `EffectMiscValue1` = 27, `AuraInterruptFlags` = 524288 WHERE `Id` = 59555;

DELETE FROM `spell_custom_attr` WHERE `entry` IN (59555, 65472, 65473, 65474, 65998, 66243, 66270, 66273, 66274, 66406, 67580, 68106, 68107, 68108, 68260, 68273, 68275, 68276);
INSERT INTO `spell_custom_attr` (`entry`, `attributes`) VALUES
(59555, 16777216),
(65472, 16777216),
(65473, 16777216),
(65474, 16777216),
(65998, 134217728),
(66243, 16777216),
(66270, 16777216),
(66273, 16777216),
(66274, 16777216),
(66406, 16777216),
(67580, 16777216),
(68106, 134217728),
(68107, 134217728),
(68108, 134217728),
(68260, 16777216),
(68273, 16777216),
(68275, 16777216),
(68276, 16777216);

UPDATE `spell_dbc` SET `Effect1` = 77, `EffectImplicitTargetA1` = 22, `EffectImplicitTargetB1` = 15, `EffectRadiusIndex1` = 22 WHERE `Id` IN (65480, 65776, 65789, 66202);
UPDATE `spell_dbc` SET `Effect1` = 77, `EffectImplicitTargetA1` = 22, `EffectImplicitTargetB1` = 7, `EffectRadiusIndex1` = 22 WHERE `Id` = 66156;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 6, `EffectApplyAuraName1` = 4, `AuraInterruptFlags` = 524288 WHERE `Id` IN (65472, 65473, 65474);
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 6, `EffectApplyAuraName1` = 4 WHERE `Id` = 65482;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 1, `EffectApplyAuraName1` = 42, `EffectTriggerSpell1` = 65482, `ProcChance` = 100 WHERE `Id` = 65750;
UPDATE `spell_dbc` SET `Effect1` = 6, `EffectImplicitTargetA1` = 1, `EffectApplyAuraName1` = 42, `EffectTriggerSpell1` = 65962, `ProcFlags` = 20, `ProcChance` = 20 WHERE `Id` = 65963;

DELETE FROM `spell_proc` WHERE `SpellId` IN (65750, 66063);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(65750, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 100, 8000, 0),
(66063, 0, 0, 0, 0, 0, 0, 1, 0, 0, 2, 0, 0, 0, 3000, 0);

DELETE FROM `spell_script_names` WHERE (`spell_id` = 65980 AND `ScriptName` = 'spell_toc_bloodlust') OR (`spell_id` = 65983 AND `ScriptName` = 'spell_toc_heroism');
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((65480, 'EG_spell_faction_champion_analyze_raid_composition'), (65544, 'EG_spell_faction_champion_dispersion'), (65776, 'EG_spell_faction_champion_evaluate_threat'), (65789, 'EG_spell_faction_champion_melee_evaluate_threat'), (65869, 'EG_spell_faction_champion_disengage'), (65871, 'EG_spell_faction_champion_deterrence'), (65877, 'EG_spell_faction_champion_wyvern_sting'), (65924, 'EG_spell_faction_champion_overpower'), (65932, 'EG_spell_faction_champion_retaliation'), (65940, 'EG_spell_faction_champion_shattering_throw'), (66010, 'EG_spell_faction_champion_divine_shield'), (66011, 'EG_spell_faction_champion_avenging_wrath'), (66063, 'EG_spell_faction_champion_earth_shield'), (66156, 'EG_spell_faction_champion_healer_evaluate_threat'), (66202, 'EG_spell_faction_champion_evaluate_threat'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(65480, 'EG_spell_faction_champion_analyze_raid_composition'),
(65544, 'EG_spell_faction_champion_dispersion'),
(65776, 'EG_spell_faction_champion_evaluate_threat'),
(65789, 'EG_spell_faction_champion_melee_evaluate_threat'),
(65869, 'EG_spell_faction_champion_disengage'),
(65871, 'EG_spell_faction_champion_deterrence'),
(65877, 'EG_spell_faction_champion_wyvern_sting'),
(65924, 'EG_spell_faction_champion_overpower'),
(65932, 'EG_spell_faction_champion_retaliation'),
(65940, 'EG_spell_faction_champion_shattering_throw'),
(66010, 'EG_spell_faction_champion_divine_shield'),
(66011, 'EG_spell_faction_champion_avenging_wrath'),
(66063, 'EG_spell_faction_champion_earth_shield'),
(66156, 'EG_spell_faction_champion_healer_evaluate_threat'),
(66202, 'EG_spell_faction_champion_evaluate_threat');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (65875, 65876, 66132, 66133, 66140, 66141, 67158, 67159, 67160, 67161, 67162, 67163, 67303, 67304, 67305, 67306, 67307, 67308, 67547, 68378, 68400, 68401, 68497);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 6, 65875, 0, 0, 31, 0, 3, 34497, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Fjola Lightbane'),
(13, 6, 67303, 0, 0, 31, 0, 3, 34497, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Fjola Lightbane'),
(13, 6, 67304, 0, 0, 31, 0, 3, 34497, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Fjola Lightbane'),
(13, 6, 67305, 0, 0, 31, 0, 3, 34497, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Fjola Lightbane'),
(13, 6, 65876, 0, 0, 31, 0, 3, 34496, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Eydis Darkbane'),
(13, 6, 67306, 0, 0, 31, 0, 3, 34496, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Eydis Darkbane'),
(13, 6, 67307, 0, 0, 31, 0, 3, 34496, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Eydis Darkbane'),
(13, 6, 67308, 0, 0, 31, 0, 3, 34496, 0, 0, 0, 0, '', 'Twin''s Pact - Effect_1 and Effect_2 hit Eydis Darkbane'),
(13, 1, 66140, 0, 0, 31, 0, 3, 34720, 0, 0, 0, 0, '', 'Light Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Light'),
(13, 1, 67158, 0, 0, 31, 0, 3, 34720, 0, 0, 0, 0, '', 'Light Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Light'),
(13, 1, 67159, 0, 0, 31, 0, 3, 34720, 0, 0, 0, 0, '', 'Light Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Light'),
(13, 1, 67160, 0, 0, 31, 0, 3, 34720, 0, 0, 0, 0, '', 'Light Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Light'),
(13, 1, 66141, 0, 0, 31, 0, 3, 34704, 0, 0, 0, 0, '', 'Dark Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Dark'),
(13, 1, 67161, 0, 0, 31, 0, 3, 34704, 0, 0, 0, 0, '', 'Dark Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Dark'),
(13, 1, 67162, 0, 0, 31, 0, 3, 34704, 0, 0, 0, 0, '', 'Dark Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Dark'),
(13, 1, 67163, 0, 0, 31, 0, 3, 34704, 0, 0, 0, 0, '', 'Dark Bullet Summon Trigger - Effect_0 hits Val''kyr Twins Bullet Stalker Dark'),
(13, 1, 66132, 0, 0, 31, 0, 3, 34496, 0, 0, 0, 0, '', 'Twin Empathy - Effect_0 hits Eydis Darkbane'),
(13, 1, 66133, 0, 0, 31, 0, 3, 34497, 0, 0, 0, 0, '', 'Twin Empathy - Effect_0 hits Fjola Lightbane'),
(13, 1, 67547, 0, 0, 32, 0, 16, 0, 0, 0, 0, 0, '', 'Clear Val''kyr Essence - Effect_0 hits players'),
(13, 3, 68378, 0, 0, 31, 0, 3, 34497, 0, 0, 0, 0, '', 'Berserk - Effect_0 and Effect_1 hit Fjola Lightbane'),
(13, 1, 68400, 0, 0, 31, 0, 3, 34496, 0, 0, 0, 0, '', 'Instakill Dark Val''kyr - Effect_0 hits Eydis Darkbane'),
(13, 1, 68401, 0, 0, 31, 0, 3, 34497, 0, 0, 0, 0, '', 'Instakill Light Val''kyr - Effect_0 hits Fjola Lightbane'),
(13, 1, 68497, 0, 0, 31, 0, 3, 34704, 0, 0, 0, 0, '', 'Bullet Aggro - Effect_0 hits Val''kyr Twins Bullet Stalker Dark'),
(13, 1, 68497, 0, 1, 31, 0, 3, 34720, 0, 0, 0, 0, '', 'Bullet Aggro - Effect_0 hits Val''kyr Twins Bullet Stalker Light');

DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry` = 34567 AND `spell_id` = 65684) OR (`npc_entry` = 34568 AND `spell_id` = 65686);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(34567, 65684, 3, 0),
(34568, 65686, 3, 0);

UPDATE `creature_template` SET `npcflag` = 16777216, `ScriptName` = '' WHERE `entry` IN (34567, 34568);
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 34743;
UPDATE `creature_template` SET `BaseAttackTime` = 1500 WHERE `entry` IN (35347, 35348, 35349, 35350, 35351, 35352);
UPDATE `creature_template` SET `speed_walk` = 2.4, `speed_run` = 0.857143, `unit_flags` = 33554432 WHERE `entry` IN (34628, 34630, 35353, 35354, 35355, 35356, 35357, 35358);

UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (34496, 34497, 35347, 35348, 35349, 35350, 35351, 35352);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (66149, 68396) AND `ScriptName` = 'spell_bullet_controller';
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((66829, 'EG_spell_twin_valkyr_uber_spell_controller'), (67315, 'EG_spell_twin_valkyr_uber_spell_controller'), (67316, 'EG_spell_twin_valkyr_uber_spell_controller'), (67317, 'EG_spell_twin_valkyr_uber_spell_controller'), (66140, 'EG_spell_twin_valkyr_bullet_summon'), (67158, 'EG_spell_twin_valkyr_bullet_summon'), (67159, 'EG_spell_twin_valkyr_bullet_summon'), (67160, 'EG_spell_twin_valkyr_bullet_summon'), (66141, 'EG_spell_twin_valkyr_bullet_summon'), (67161, 'EG_spell_twin_valkyr_bullet_summon'), (67162, 'EG_spell_twin_valkyr_bullet_summon'), (67163, 'EG_spell_twin_valkyr_bullet_summon'), (66312, 'EG_spell_twin_valkyr_light_ball_passive'), (66314, 'EG_spell_twin_valkyr_dark_ball_passive'), (68497, 'EG_spell_twin_valkyr_bullet_aggro'), (65875, 'EG_spell_twin_valkyr_twins_pact'), (67303, 'EG_spell_twin_valkyr_twins_pact'), (67304, 'EG_spell_twin_valkyr_twins_pact'), (67305, 'EG_spell_twin_valkyr_twins_pact'), (65876, 'EG_spell_twin_valkyr_twins_pact'), (67306, 'EG_spell_twin_valkyr_twins_pact'), (67307, 'EG_spell_twin_valkyr_twins_pact'), (67308, 'EG_spell_twin_valkyr_twins_pact'), (65950, 'EG_spell_twin_valkyr_touch_of_light'), (67296, 'EG_spell_twin_valkyr_touch_of_light'), (67297, 'EG_spell_twin_valkyr_touch_of_light'), (67298, 'EG_spell_twin_valkyr_touch_of_light'), (66001, 'EG_spell_twin_valkyr_touch_of_darkness'), (67281, 'EG_spell_twin_valkyr_touch_of_darkness'), (67282, 'EG_spell_twin_valkyr_touch_of_darkness'), (67283, 'EG_spell_twin_valkyr_touch_of_darkness'), (67547, 'EG_spell_twin_valkyr_clear_essence'), (68084, 'EG_spell_twin_valkyr_clear_touch'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(66829, 'EG_spell_twin_valkyr_uber_spell_controller'),
(67315, 'EG_spell_twin_valkyr_uber_spell_controller'),
(67316, 'EG_spell_twin_valkyr_uber_spell_controller'),
(67317, 'EG_spell_twin_valkyr_uber_spell_controller'),
(66140, 'EG_spell_twin_valkyr_bullet_summon'),
(67158, 'EG_spell_twin_valkyr_bullet_summon'),
(67159, 'EG_spell_twin_valkyr_bullet_summon'),
(67160, 'EG_spell_twin_valkyr_bullet_summon'),
(66141, 'EG_spell_twin_valkyr_bullet_summon'),
(67161, 'EG_spell_twin_valkyr_bullet_summon'),
(67162, 'EG_spell_twin_valkyr_bullet_summon'),
(67163, 'EG_spell_twin_valkyr_bullet_summon'),
(66312, 'EG_spell_twin_valkyr_light_ball_passive'),
(66314, 'EG_spell_twin_valkyr_dark_ball_passive'),
(68497, 'EG_spell_twin_valkyr_bullet_aggro'),
(65875, 'EG_spell_twin_valkyr_twins_pact'),
(67303, 'EG_spell_twin_valkyr_twins_pact'),
(67304, 'EG_spell_twin_valkyr_twins_pact'),
(67305, 'EG_spell_twin_valkyr_twins_pact'),
(65876, 'EG_spell_twin_valkyr_twins_pact'),
(67306, 'EG_spell_twin_valkyr_twins_pact'),
(67307, 'EG_spell_twin_valkyr_twins_pact'),
(67308, 'EG_spell_twin_valkyr_twins_pact'),
(65950, 'EG_spell_twin_valkyr_touch_of_light'),
(67296, 'EG_spell_twin_valkyr_touch_of_light'),
(67297, 'EG_spell_twin_valkyr_touch_of_light'),
(67298, 'EG_spell_twin_valkyr_touch_of_light'),
(66001, 'EG_spell_twin_valkyr_touch_of_darkness'),
(67281, 'EG_spell_twin_valkyr_touch_of_darkness'),
(67282, 'EG_spell_twin_valkyr_touch_of_darkness'),
(67283, 'EG_spell_twin_valkyr_touch_of_darkness'),
(67547, 'EG_spell_twin_valkyr_clear_essence'),
(68084, 'EG_spell_twin_valkyr_clear_touch');

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 34564 AND `summonerType` = 0 AND `groupId` IN (1, 2, 3);
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(34564, 0, 1, 34862, 740.55, 189.11, 142.2, 3.7524, 8, 0, 'Anub''arak - Group 1 - Nerubian Burrow'),
(34564, 0, 1, 34862, 735.4, 75.36, 142.2, 2.0943, 8, 0, 'Anub''arak - Group 1 - Nerubian Burrow'),
(34564, 0, 1, 34862, 692.92, 184.81, 142.2, 5.3581, 8, 0, 'Anub''arak - Group 1 - Nerubian Burrow'),
(34564, 0, 1, 34862, 688.21, 102.85, 142.2, 0.6457, 8, 0, 'Anub''arak - Group 1 - Nerubian Burrow'),
(34564, 0, 2, 34606, 779.8038, 150.658, 158.1426, 0, 8, 0, 'Anub''arak - Group 2 - Frost Sphere'),
(34564, 0, 2, 34606, 736.0243, 113.4201, 158.0226, 0, 8, 0, 'Anub''arak - Group 2 - Frost Sphere'),
(34564, 0, 2, 34606, 712.5712, 160.9948, 158.4368, 0, 8, 0, 'Anub''arak - Group 2 - Frost Sphere'),
(34564, 0, 2, 34606, 701.4271, 126.474, 158.0205, 0, 8, 0, 'Anub''arak - Group 2 - Frost Sphere'),
(34564, 0, 2, 34606, 747.9202, 155.092, 158.0613, 0, 8, 0, 'Anub''arak - Group 2 - Frost Sphere'),
(34564, 0, 2, 34606, 769.6285, 121.1024, 158.0504, 0, 8, 0, 'Anub''arak - Group 2 - Frost Sphere'),
(34564, 0, 3, 35763, 715.5, 146.73, 142.29, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 726.25, 185.99, 142.12, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 757.17, 113.09, 142.24, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 756.37, 85.9, 142.04, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 757.8, 160.97, 142.22, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 697.66, 174.72, 142.2, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 742.56, 107.47, 142.12, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 715.97, 110.91, 142.12, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 732.43, 154.77, 142.41, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 702.08, 115.43, 142.11, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab'),
(34564, 0, 3, 35763, 706.47, 139.88, 142.53, 0, 8, 0, 'Anub''arak - Group 3 - Skittering Scarab');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (65872, 66193, 66339, 66379, 66508, 67855, 67856, 67857);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 65872, 0, 0, 31, 0, 3, 34660, 0, 0, 0, 0, '', 'Permafrost - Effect_0 hits Anub''arak (spike)'),
(13, 1, 66193, 0, 0, 31, 0, 3, 34660, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Anub''arak (spike)'),
(13, 1, 66193, 0, 0, 31, 0, 3, 34606, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Frost Sphere'),
(13, 1, 67855, 0, 0, 31, 0, 3, 34660, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Anub''arak (spike)'),
(13, 1, 67855, 0, 0, 31, 0, 3, 34606, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Frost Sphere'),
(13, 1, 67856, 0, 0, 31, 0, 3, 34660, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Anub''arak (spike)'),
(13, 1, 67856, 0, 0, 31, 0, 3, 34606, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Frost Sphere'),
(13, 1, 67857, 0, 0, 31, 0, 3, 34660, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Anub''arak (spike)'),
(13, 1, 67857, 0, 0, 31, 0, 3, 34606, 0, 1, 0, 0, '', 'Permafrost - Effect_0 does not hit Frost Sphere'),
(13, 1, 66339, 0, 0, 31, 0, 3, 34862, 0, 0, 0, 0, '', 'Summon Scarab - Effect_0 hits Nerubian Burrow'),
(13, 1, 66379, 0, 0, 31, 0, 3, 34607, 0, 0, 0, 0, '', 'Shadow Strike - Effect_0 hits Nerubian Burrower'),
(13, 1, 66508, 0, 0, 31, 0, 3, 34606, 0, 0, 0, 0, '', 'Reset Cleanup - Effect_0 hits Frost Sphere');

DELETE FROM `areatrigger_scripts` WHERE `entry` = 5475;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5475, 'at_trial_of_the_crusader_anubarak');

UPDATE `creature_template` SET `BaseAttackTime` = 1500, `speed_run` = 2.14286 WHERE `entry` IN (34566, 35615, 35616);
UPDATE `creature_template` SET `mechanic_immune_mask` = 650854271 WHERE `entry` IN (34564, 34566, 35615, 35616);
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `speed_walk` = 1.2, `speed_run` = 0.71429 WHERE `entry` IN (34605, 34650, 35658, 35659);
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `speed_run` = 1.42857 WHERE `entry` IN (34607, 34648, 35655, 35656);
UPDATE `creature_template` SET `speed_walk` = 1.2, `speed_run` = 0.428571 WHERE `entry` = 34660;
UPDATE `creature_template` SET `ScriptName` = 'EG_npc_skittering_scarab' WHERE `entry` = 35763;

UPDATE `creature_model_info` SET `BoundingRadius` = 0.62, `CombatReach` = 3 WHERE `DisplayID` = 29325;

UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 34564 AND `GroupID` IN (3, 6) AND `ID` = 0;

UPDATE `spell_dbc` SET `Effect1` = 77, `EffectImplicitTargetA1` = 22, `EffectImplicitTargetB1` = 15, `EffectRadiusIndex1` = 22 WHERE `Id` = 68678;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (65920, 65922, 65923) AND `ScriptName` = 'spell_pursuing_spikes';
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((65872, 'EG_spell_anubarak_permafrost_periodic'), (65920, 'EG_spell_anubarak_pursuing_spikes_speed_1'), (65922, 'EG_spell_anubarak_pursuing_spikes_speed_2'), (66135, 'EG_spell_anubarak_shadow_strike'), (66181, 'EG_spell_anubarak_pursuing_spikes_fail'), (66240, 'EG_spell_anubarak_leeching_swarm_damage'), (66339, 'EG_spell_anubarak_summon_scarab'), (66508, 'EG_spell_anubarak_reset_cleanup'), (67322, 'EG_spell_anubarak_burrower_submerge'), (67470, 'EG_spell_anubarak_pursuing_spikes_targeting'), (67858, 'spell_impale'), (67859, 'spell_impale'), (67860, 'spell_impale'), (68678, 'EG_spell_anubarak_random_aggro'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(65872, 'EG_spell_anubarak_permafrost_periodic'),
(65920, 'EG_spell_anubarak_pursuing_spikes_speed_1'),
(65922, 'EG_spell_anubarak_pursuing_spikes_speed_2'),
(66135, 'EG_spell_anubarak_shadow_strike'),
(66181, 'EG_spell_anubarak_pursuing_spikes_fail'),
(66240, 'EG_spell_anubarak_leeching_swarm_damage'),
(66339, 'EG_spell_anubarak_summon_scarab'),
(66508, 'EG_spell_anubarak_reset_cleanup'),
(67322, 'EG_spell_anubarak_burrower_submerge'),
(67470, 'EG_spell_anubarak_pursuing_spikes_targeting'),
(67858, 'spell_impale'),
(67859, 'spell_impale'),
(67860, 'spell_impale'),
(68678, 'EG_spell_anubarak_random_aggro');

UPDATE `spell_dbc` SET `Attributes` = `Attributes` | 536870912, `Effect1` = 3, `EffectImplicitTargetA1` = 22, `EffectImplicitTargetB1` = 7, `EffectRadiusIndex1` = 28 WHERE `Id` = 68523;

UPDATE `creature_template` SET `BaseAttackTime` = 1500 WHERE `entry` IN (34796, 35438, 35439, 35440);
UPDATE `creature_template` SET `BaseAttackTime` = 1750 WHERE `entry` IN (35447, 35448, 35449);
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82 WHERE `entry` IN (34800, 35441, 35442, 35443);
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `exp` = 0 WHERE `entry` = 34854;
UPDATE `creature_template` SET `exp` = 0 WHERE `entry` = 34660;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 2 WHERE `entry` = 34784;
UPDATE `creature_template` SET `exp` = 2 WHERE `entry` IN (35062, 35176, 35226, 35227, 35376, 36549);
UPDATE `creature_template` SET `unit_flags2` = 67584 WHERE `entry` IN (34826, 35270, 35271, 35272);
UPDATE `creature_template` SET `unit_flags` = 33554432 WHERE `entry` = 34862;
UPDATE `creature_template` SET `flags_extra` = 524288 WHERE `entry` IN (34797, 35447, 35448, 35449);
UPDATE `creature_template` SET `mingold` = 800000, `maxgold` = 900000 WHERE `entry` = 34564;
UPDATE `creature_template` SET `mingold` = 2000000, `maxgold` = 2250000 WHERE `entry` = 34566;

UPDATE `creature_template_addon` SET `SheathState` = 1 WHERE `entry` IN (34496, 34497, 34780, 34796, 35216, 35268, 35269, 35347, 35348, 35349, 35350, 35351, 35352, 35438, 35439, 35440, 35877);

UPDATE `creature_model_info` SET `BoundingRadius` = 1, `CombatReach` = 1 WHERE `DisplayID` IN (29308, 29352);
UPDATE `creature_model_info` SET `BoundingRadius` = 1.24, `CombatReach` = 12 WHERE `DisplayID` = 29816;
UPDATE `creature_model_info` SET `BoundingRadius` = 1.5, `CombatReach` = 2.25 WHERE `DisplayID` = 29781;
UPDATE `creature_model_info` SET `BoundingRadius` = 0.558, `CombatReach` = 2.25 WHERE `DisplayID` IN (29782, 29788, 29792);
UPDATE `creature_model_info` SET `BoundingRadius` = 0.5745, `CombatReach` = 2.25 WHERE `DisplayID` IN (29785, 29791);
UPDATE `creature_model_info` SET `BoundingRadius` = 0.459, `CombatReach` = 2.25 WHERE `DisplayID` IN (29786, 29790);

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 35763;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(35763, NULL, NULL, NULL, NULL, NULL, 2, NULL);

DELETE FROM `creature_addon` WHERE `guid` = 202956;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(202956, 0, 0, 0, 0, 0, 0, 1, 0, 0, 3, NULL);

UPDATE `npc_spellclick_spells` SET `cast_flags` = 1 WHERE `npc_entry` = 34796 AND `spell_id` = 46598;

DELETE FROM `spell_linked_spell` WHERE (`spell_trigger`, `spell_effect`, `type`) IN ((65940, 65941, 0), (66010, 25771, 0), (66870, -66823, 1), (67621, -67618, 1), (67622, -67619, 1), (67623, -67620, 1));

DELETE FROM `creature_formations` WHERE `leaderGUID` = 79336 AND `memberGUID` IN (79369, 79370);

DELETE FROM `creature_text` WHERE (`CreatureID` = 34496 AND `GroupID` IN (9, 10) AND `ID` = 0) OR (`CreatureID` = 34497 AND `GroupID` = 9 AND `ID` = 0);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(34496, 9, 0, 'You have Touch of |cFF9932CDDarkness.|r  Switch to |cFF9932CDDark|r Essence!', 42, 0, 100, 0, 0, 0, 35804, 0, 'Eydis Darkbane - Touch of Darkness whisper'),
(34496, 10, 0, 'The sisters go into a Berserker Rage!', 41, 0, 100, 0, 0, 0, 35208, 3, 'Eydis Darkbane - Berserk emote'),
(34497, 9, 0, 'You have Touch of |cFFFFFFFFLight.|r  Switch to |cFFFFFFFFLight|r Essence!', 42, 0, 100, 0, 0, 0, 35798, 0, 'Fjola Lightbane - Touch of Light whisper');

UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 34780 AND `GroupID` IN (3, 5, 7) AND `ID` = 0;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` IN (34496, 34497) AND `GroupID` IN (3, 4) AND `ID` = 0;
UPDATE `creature_text` SET `Sound` = 16277 WHERE `CreatureID` IN (34496, 34497) AND `GroupID` = 6 AND `ID` = 1;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 34496 AND `GroupID` IN (0, 1, 2, 5) AND `ID` = 0;
UPDATE `creature_text` SET `TextRange` = 3 WHERE `Type` = 41 AND ((`CreatureID` IN (34496, 34497) AND `GroupID` IN (3, 4)) OR (`CreatureID` = 34564 AND `GroupID` IN (3, 4, 6)) OR (`CreatureID` = 34660 AND `GroupID` = 0) OR (`CreatureID` = 34780 AND `GroupID` IN (2, 3, 5, 7, 11)) OR (`CreatureID` = 34797 AND `GroupID` IN (0, 1, 2)) OR (`CreatureID` IN (34799, 35144) AND `GroupID` = 0));
UPDATE `creature_text` SET `Emote` = 1 WHERE (`CreatureID` = 34990 AND `GroupID` IN (0, 5) AND `ID` = 0) OR (`CreatureID` = 34995 AND `GroupID` = 3 AND `ID` = 0);
UPDATE `creature_text` SET `Emote` = 5 WHERE (`CreatureID` = 34990 AND `GroupID` = 4 AND `ID` = 0) OR (`CreatureID` = 34995 AND `GroupID` = 2 AND `ID` = 0);

UPDATE `creature_loot_template` SET `MaxCount` = 3 WHERE `Entry` IN (34564, 35216, 35269, 35447, 35449) AND `Item` IN (1, 2) AND `Reference` IN (34298, 34304, 34321, 34328, 34335, 34342, 34320, 34327, 34334, 34341);
UPDATE `creature_loot_template` SET `MaxCount` = 4 WHERE `Entry` IN (34566, 35616) AND `Item` IN (1, 2) AND `Reference` IN (34324, 34331, 34338, 34345);
UPDATE `creature_loot_template` SET `Chance` = 50 WHERE `Entry` IN (34566, 35216, 35268, 35269, 35447, 35448, 35449, 35615, 35616) AND `Item` IN (3, 4) AND `Reference` IN (34312, 34319, 34326, 34333, 34340, 34347);
UPDATE `creature_loot_template` SET `Chance` = 25 WHERE `Entry` IN (35347, 35348, 35349, 35350, 35351, 35352) AND `Item` IN (3, 4) AND `Reference` IN (34312, 34319, 34326, 34333, 34340, 34347);
UPDATE `gameobject_loot_template` SET `MaxCount` = 3 WHERE `Entry` IN (27356, 27503) AND `Item` IN (1, 2) AND `Reference` IN (34325, 34332, 34339, 34346);
UPDATE `gameobject_loot_template` SET `Chance` = 50 WHERE `Entry` IN (27335, 27356, 27503) AND `Item` IN (3, 4) AND `Reference` IN (34312, 34319, 34326, 34333, 34340, 34347);
UPDATE `creature_loot_template` SET `Chance` = 50 WHERE `Entry` IN (34566, 35216, 35268, 35348, 35447, 35448, 35615) AND `Item` = 47556;
UPDATE `gameobject_loot_template` SET `Chance` = 50 WHERE `Entry` IN (27335, 27503) AND `Item` = 47556;
UPDATE `creature_loot_template` SET `MaxCount` = 1 WHERE `Entry` = 35351 AND `Item` IN (1, 2) AND `Reference` IN (34308, 34315);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND (`SourceGroup`, `SourceEntry`) IN ((27512, 2), (27512, 3), (27512, 4), (27512, 5), (27517, 2), (27517, 3), (27518, 2), (27518, 3), (195665, 1), (195665, 2), (195665, 3), (195665, 4), (195666, 1), (195666, 2), (195667, 1), (195667, 2));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(4, 27512, 2, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 27512, 3, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items'),
(4, 27512, 4, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 27512, 5, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items'),
(4, 27517, 2, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 27517, 3, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items'),
(4, 27518, 2, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 27518, 3, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items'),
(4, 195665, 1, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 195665, 2, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items'),
(4, 195665, 3, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 195665, 4, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items'),
(4, 195666, 1, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 195666, 2, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items'),
(4, 195667, 1, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Alliance items'),
(4, 195667, 2, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Crusade Tribute Chest - Horde items');

DELETE FROM `creature_loot_template` WHERE `Entry` = 35350 AND `Item` = 47556;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(35350, 47556, 0, 50, 0, 1, 0, 1, 1, 'Fjola Lightbane (1) - Crusader Orb');
