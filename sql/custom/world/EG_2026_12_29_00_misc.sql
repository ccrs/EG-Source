--
DELETE FROM `spell_proc` WHERE `SpellId` = 53651;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(53651, 0, 10, 3221258240, 65536, 0, 0, 2, 0, 0, 2, 0, 0, 0, 0, 0); -- Light's Beacon

DELETE FROM `spell_proc` WHERE `SpellId` = 57989;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(57989, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0); -- Shadowfiend Death

DELETE FROM `spell_proc` WHERE `SpellId` IN (54741, 64823);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(54741, 0, 3, 4, 0, 0, 65536, 5, 1, 0, 8, 0, 0, 0, 0, 1), -- Firestarter
(64823, 0, 7, 4, 0, 0, 65536, 1, 1, 0, 8, 0, 0, 0, 0, 1); -- Elune's Wrath
