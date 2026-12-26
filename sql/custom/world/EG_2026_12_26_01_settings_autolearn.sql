--
DELETE FROM `command` WHERE `name` IN ('settings autoLearn');
INSERT INTO `command` (`name`, `help`) VALUES
('settings autoLearn', 'Syntax: .settings autoLearn [0/1] - Enables/Disables learning class spells from trainers and class quests automatically and for free on login, on level up and when spending talent points. Shamans also receive the totems of their class quests. Class mounts, flight forms, mage teleports and mage portals are still learned at the trainer. WARNING: a character that activates it can never earn realm first achievements again, even after deactivating it.');

DELETE FROM `trinity_string` WHERE `entry` IN (20027);
INSERT INTO `trinity_string` (`entry`, `content_default`) VALUES
(20027, 'Auto learn: %u class spell(s) learned.');
