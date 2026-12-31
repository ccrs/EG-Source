--
DELETE FROM `spell_script_names` WHERE `spell_id` IN (-348, 47960, 61291) AND `ScriptName` = 'EG_spell_warl_conflagrate_source';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-348, 'EG_spell_warl_conflagrate_source'),
(47960, 'EG_spell_warl_conflagrate_source'),
(61291, 'EG_spell_warl_conflagrate_source');

DELETE FROM `spell_script_names` WHERE `spell_id` = 17962 AND `ScriptName` = 'EG_spell_warl_conflagrate';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(17962, 'EG_spell_warl_conflagrate');

DELETE FROM `spell_script_names` WHERE `spell_id` = -22568 AND `ScriptName` = 'EG_spell_dru_ferocious_bite';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-22568, 'EG_spell_dru_ferocious_bite');

DELETE FROM `spell_script_names` WHERE `spell_id` = -5176 AND `ScriptName` = 'EG_spell_dru_wrath';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-5176, 'EG_spell_dru_wrath');

DELETE FROM `spell_script_names` WHERE `spell_id` = 53595 AND `ScriptName` = 'EG_spell_pal_hammer_of_the_righteous';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(53595, 'EG_spell_pal_hammer_of_the_righteous');

DELETE FROM `spell_script_names` WHERE `spell_id` = -53600 AND `ScriptName` = 'EG_spell_pal_shield_of_righteousness';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-53600, 'EG_spell_pal_shield_of_righteousness');

DELETE FROM `spell_script_names` WHERE `spell_id` = -29722 AND `ScriptName` = 'EG_spell_warl_incinerate';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-29722, 'EG_spell_warl_incinerate');

DELETE FROM `spell_script_names` WHERE `spell_id` = -54049 AND `ScriptName` = 'EG_spell_warl_shadow_bite';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-54049, 'EG_spell_warl_shadow_bite');

DELETE FROM `spell_script_names` WHERE `spell_id` = -32645 AND `ScriptName` = 'EG_spell_rog_envenom';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-32645, 'EG_spell_rog_envenom');

DELETE FROM `spell_script_names` WHERE `spell_id` = -2098 AND `ScriptName` = 'EG_spell_rog_eviscerate';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-2098, 'EG_spell_rog_eviscerate');

DELETE FROM `spell_script_names` WHERE `spell_id` = -48721 AND `ScriptName` = 'EG_spell_dk_blood_boil';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-48721, 'EG_spell_dk_blood_boil');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (24340, 26558, 26789, 28884, 31436, 35181, 36837, 38903, 40810, 41276, 42384, 43267, 43268, 45150, 55319, 55324, 56586, 57467, 64422, 64688, 70492, 71904, 72373, 72505, 72624, 72625) AND `ScriptName` = 'EG_spell_gen_split_damage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(24340, 'EG_spell_gen_split_damage'),
(26558, 'EG_spell_gen_split_damage'),
(26789, 'EG_spell_gen_split_damage'),
(28884, 'EG_spell_gen_split_damage'),
(31436, 'EG_spell_gen_split_damage'),
(35181, 'EG_spell_gen_split_damage'),
(36837, 'EG_spell_gen_split_damage'),
(38903, 'EG_spell_gen_split_damage'),
(40810, 'EG_spell_gen_split_damage'),
(41276, 'EG_spell_gen_split_damage'),
(42384, 'EG_spell_gen_split_damage'),
(43267, 'EG_spell_gen_split_damage'),
(43268, 'EG_spell_gen_split_damage'),
(45150, 'EG_spell_gen_split_damage'),
(55319, 'EG_spell_gen_split_damage'),
(55324, 'EG_spell_gen_split_damage'),
(56586, 'EG_spell_gen_split_damage'),
(57467, 'EG_spell_gen_split_damage'),
(64422, 'EG_spell_gen_split_damage'),
(64688, 'EG_spell_gen_split_damage'),
(70492, 'EG_spell_gen_split_damage'),
(71904, 'EG_spell_gen_split_damage'),
(72373, 'EG_spell_gen_split_damage'),
(72505, 'EG_spell_gen_split_damage'),
(72624, 'EG_spell_gen_split_damage'),
(72625, 'EG_spell_gen_split_damage');

DELETE FROM `spell_custom_attr` WHERE `entry` IN (24340, 26558, 26789, 28884, 31436, 35181, 36837, 38903, 40810, 41276, 42384, 43267, 43268, 45150, 57467, 64422, 64688, 66765, 66809, 67331, 67333, 70492, 71904, 72373, 72505, 72624, 72625);
INSERT INTO `spell_custom_attr` (`entry`, `attributes`) VALUES
(64422, 32768);

DELETE FROM `spell_script_names` WHERE `spell_id` = -8092 AND `ScriptName` = 'EG_spell_pri_mind_blast';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-8092, 'EG_spell_pri_mind_blast');

DELETE FROM `spell_group` WHERE `id` = 1061 AND `spell_id` = 48301;
INSERT INTO `spell_group` (`id`, `spell_id`) VALUES
(1061, 48301);

DELETE FROM `spell_script_names` WHERE `spell_id` = -35290 AND `ScriptName` = 'EG_spell_hun_gore';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-35290, 'EG_spell_hun_gore');

DELETE FROM `spell_script_names` WHERE `spell_id` = -56641 AND `ScriptName` = 'EG_spell_hun_steady_shot';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-56641, 'EG_spell_hun_steady_shot');

DELETE FROM `spell_script_names` WHERE `spell_id` = -23922 AND `ScriptName` = 'EG_spell_warr_shield_slam';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-23922, 'EG_spell_warr_shield_slam');

DELETE FROM `spell_script_names` WHERE `spell_id` = 46968 AND `ScriptName` = 'EG_spell_warr_shockwave';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(46968, 'EG_spell_warr_shockwave');

DELETE FROM `spell_script_names` WHERE `spell_id` = 71021 AND `ScriptName` = 'EG_spell_gen_saber_lash';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(71021, 'EG_spell_gen_saber_lash');

DELETE FROM `spell_bonus_data` WHERE `entry` = 35290;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(35290, 0, 0, 0.07, 0, 'Pet Skills - Boar (Gore)');
