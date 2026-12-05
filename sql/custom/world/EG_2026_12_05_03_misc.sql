--
DELETE FROM `spell_proc` WHERE `SpellId` IN (60510, 60512, 60513, 60514, 60515);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(60510, 0,  0,          0,         0,  0, 16384, 2, 1, 0,  0, 0, 0, 2, 0, 0), -- Soul Preserver
(60512, 0,  7,        240, 100663314,  0, 87376, 0, 1, 0, 12, 0, 0, 0, 0, 0), -- Healing Trance (Druid)
(60513, 0, 10, 3221225472,     65536,  0, 87376, 0, 1, 0, 12, 0, 0, 0, 0, 0), -- Healing Trance (Paladin)
(60514, 0,  6,  285482560,   8388644,  0, 87376, 0, 1, 0, 12, 0, 0, 0, 0, 0), -- Healing Trance (Priest)
(60515, 0, 11,        448,         0, 16, 87376, 0, 1, 0, 12, 0, 0, 0, 0, 0); -- Healing Trance (Shaman)
