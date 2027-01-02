--
-- Spawn Pyrite (62543): 180 seconds
DELETE FROM `spell_dbc` WHERE `Id` = 62543;
INSERT INTO `spell_dbc` (`Id`, `Attributes`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`, `Effect1`, `EffectImplicitTargetA1`, `EffectMiscValue1`, `EffectMiscValueB1`, `EffectBasePoints1`, `SpellName`, `SchoolMask`) VALUES
(62543, 256, 1, 25, 1, 28, 32, 33189, 64, 0, 'Spawn Pyrite', 1);
