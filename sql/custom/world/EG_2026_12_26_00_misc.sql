--
DELETE FROM `vehicle_seat_addon` WHERE `SeatEntry` IN (2726, 2727, 2728, 2729, 2764, 2765, 2767, 2768);
INSERT INTO `vehicle_seat_addon` (`SeatEntry`, `SeatOrientation`, `ExitParamX`, `ExitParamY`, `ExitParamZ`, `ExitParamO`, `ExitParamValue`, `AttachOffsetX`, `AttachOffsetY`, `AttachOffsetZ`) VALUES
(2726, 0, 2803.3186, 7051.4106, 5.362913, 4.73480987548828125, 2, 0.0652, -4.0196, 1.2366), -- The Helmsman's Ship (27939) seat 0
(2727, 0, 2801.4797, 7051.3794, 5.362913, 4.73480987548828125, 2, 0.0652, 4.1404, 1.2366), -- The Helmsman's Ship (27939) seat 1
(2728, 0, 2801.1677, 7046.4683, 5.362013, 4.73480987548828125, 2, 4.9681, 3.7183, 1.2357), -- The Helmsman's Ship (27939) seat 2
(2729, 0, 2803.7292, 7046.5156, 5.362013, 4.73480987548828125, 2, 4.9681, -3.7187, 1.2357), -- The Helmsman's Ship (27939) seat 3
(2764, 0, -2, 2, 0, 0, 1, -1.2784, 0.9340, 3.1201), -- Traveler's Tundra Mammoth (32633) seat 1
(2765, 0, -2, -2, 0, 0, 1, -1.3065, -0.7816, 3.2895), -- Traveler's Tundra Mammoth (32633) seat 2
(2767, 0, -2, 2, 0, 0, 1, -1.2784, 0.9340, 3.1201), -- Traveler's Tundra Mammoth (32640) seat 1
(2768, 0, -2, -2, 0, 0, 1, -1.3065, -0.7816, 3.2895); -- Traveler's Tundra Mammoth (32640) seat 2
