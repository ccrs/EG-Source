--
DELETE FROM `spell_custom_attr` WHERE `entry` IN (66552, 66619, 66867, 67677, 67678, 67745, 68306);
INSERT INTO `spell_custom_attr` (`entry`, `attributes`) VALUES
(66552, 134217728), -- Waking Nightmare
(66619, 134217728), -- Shadows of the Past
(66867, 134217728), -- Hammer of the Righteous
(67677, 134217728), -- Waking Nightmare
(67678, 134217728), -- Shadows of the Past
(67745, 134217728), -- Death's Respite
(68306, 134217728); -- Death's Respite
