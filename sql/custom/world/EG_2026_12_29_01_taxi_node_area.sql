--
DROP TABLE IF EXISTS `taxi_node_area`;
CREATE TABLE `taxi_node_area` (
  `area` int unsigned NOT NULL COMMENT 'AreaTable.dbc id, a zone id covers all its areas',
  `node` int unsigned NOT NULL COMMENT 'TaxiNodes.dbc id',
  `team` smallint unsigned NOT NULL DEFAULT '0' COMMENT '0 both, 67 Horde, 469 Alliance',
  PRIMARY KEY (`area`, `node`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

INSERT INTO `taxi_node_area` (`area`, `node`, `team`) VALUES
(35, 18, 67), -- Booty Bay - Booty Bay, Stranglethorn
(35, 19, 469), -- Booty Bay - Booty Bay, Stranglethorn
(42, 12, 469), -- Darkshire - Darkshire, Duskwood
(69, 5, 469), -- Lakeshire - Lakeshire, Redridge
(75, 56, 67), -- Stonard - Stonard, Swamp of Sorrows
(99, 195, 469), -- Rebel Camp - Rebel Camp, Stranglethorn Vale
(108, 4, 469), -- Sentinel Hill - Sentinel Hill, Westfall
(117, 20, 67), -- Grom'gol Base Camp - Grom'gol, Stranglethorn
(144, 8, 469), -- Thelsamar - Thelsamar, Loch Modan
(150, 7, 469), -- Menethil Harbor - Menethil Harbor, Wetlands
(152, 384, 67), -- The Bulwark - The Bulwark, Tirisfal
(228, 10, 67), -- The Sepulcher - The Sepulcher, Silverpine Forest
(251, 70, 67), -- Flame Crest - Flame Crest, Burning Steppes
(271, 14, 469), -- Southshore - Southshore, Hillsbrad
(272, 13, 67), -- Tarren Mill - Tarren Mill, Hillsbrad
(320, 16, 469), -- Refuge Pointe - Refuge Pointe, Arathi
(321, 17, 67), -- Hammerfall - Hammerfall, Arathi
(340, 21, 67), -- Kargath - Kargath, Badlands
(348, 43, 469), -- Aerie Peak - Aerie Peak, The Hinterlands
(378, 77, 67), -- Camp Taurajo - Camp Taurajo, The Barrens
(380, 25, 67), -- The Crossroads - Crossroads, The Barrens
(392, 80, 0), -- Ratchet - Ratchet, The Barrens
(415, 28, 469), -- Astranaar - Astranaar, Ashenvale
(431, 61, 67), -- Splintertree Post - Splintertree Post, Ashenvale
(442, 26, 469), -- Auberdine - Auberdine, Darkshore
(460, 29, 67), -- Sun Rock Retreat - Sun Rock Retreat, Stonetalon Mountains
(467, 33, 469), -- Stonetalon Peak - Stonetalon Peak, Stonetalon Mountains
(484, 30, 67), -- Freewind Post - Freewind Post, Thousand Needles
(489, 31, 469), -- Thalanaar - Thalanaar, Feralas
(496, 55, 67), -- Brackenwall Village - Brackenwall Village, Dustwallow Marsh
(513, 32, 469), -- Theramore Isle - Theramore, Dustwallow Marsh
(541, 79, 0), -- Marshal's Refuge - Marshal's Refuge, Un'Goro Crater
(608, 37, 469), -- Nijel's Point - Nijel's Point, Desolace
(702, 27, 469), -- Rut'theran Village - Rut'theran Village, Teldrassil
(976, 39, 469), -- Gadgetzan - Gadgetzan, Tanaris
(976, 40, 67), -- Gadgetzan - Gadgetzan, Tanaris
(1099, 42, 67), -- Camp Mojache - Camp Mojache, Feralas
(1116, 41, 469), -- Feathermoon Stronghold - Feathermoon, Feralas
(1237, 44, 67), -- Valormok - Valormok, Azshara
(1438, 45, 469), -- Nethergarde Keep - Nethergarde Keep, Blasted Lands
(1446, 74, 469), -- Thorium Point - Thorium Point, Searing Gorge
(1446, 75, 67), -- Thorium Point - Thorium Point, Searing Gorge
(1497, 11, 67), -- Undercity - Undercity, Tirisfal
(1519, 2, 469), -- Stormwind City - Stormwind, Elwynn
(1537, 6, 469), -- Ironforge - Ironforge, Dun Morogh
(1637, 23, 67), -- Orgrimmar - Orgrimmar, Durotar
(1638, 22, 67), -- Thunder Bluff - Thunder Bluff, Mulgore
(1997, 48, 67), -- Bloodvenom Post - Bloodvenom Post, Felwood
(1998, 65, 469), -- Talonbranch Glade - Talonbranch Glade, Felwood
(2255, 52, 469), -- Everlook - Everlook, Winterspring
(2255, 53, 67), -- Everlook - Everlook, Winterspring
(2268, 67, 469), -- Light's Hope Chapel - Light's Hope Chapel, Eastern Plaguelands
(2268, 68, 67), -- Light's Hope Chapel - Light's Hope Chapel, Eastern Plaguelands
(2358, 167, 469), -- Forest Song - Forest Song, Ashenvale
(2361, 49, 469), -- Nighthaven - Moonglade
(2361, 69, 67), -- Nighthaven - Moonglade
(2408, 38, 67), -- Shadowprey Village - Shadowprey Village, Desolace
(2418, 71, 469), -- Morgan's Vigil - Morgan's Vigil, Burning Steppes
(2479, 166, 0), -- Emerald Sanctuary - Emerald Sanctuary, Felwood
(2620, 383, 0), -- Thondroril River - Thondoril River, Western Plaguelands
(2897, 58, 67), -- Zoram'gar Outpost - Zoram'gar Outpost, Ashenvale
(3137, 64, 469), -- Talrendis Point - Talrendis Point, Azshara
(3197, 66, 469), -- Chillwind Camp - Chillwind Camp, Western Plaguelands
(3317, 76, 67), -- Revantusk Village - Revantusk Village, The Hinterlands
(3425, 72, 67), -- Cenarion Hold - Cenarion Hold, Silithus
(3425, 73, 469), -- Cenarion Hold - Cenarion Hold, Silithus
(3487, 82, 67), -- Silvermoon City - Silvermoon City
(3488, 83, 67), -- Tranquillien - Tranquillien, Ghostlands
(3507, 205, 0), -- Hatchet Hills - Zul'Aman, Ghostlands
(3536, 99, 67), -- Thrallmar - Thrallmar, Hellfire Peninsula
(3538, 100, 469), -- Honor Hold - Honor Hold, Hellfire Peninsula
(3552, 101, 469), -- Temple of Telhamat - Temple of Telhamat, Hellfire Peninsula
(3554, 102, 67), -- Falcon Watch - Falcon Watch, Hellfire Peninsula
(3557, 94, 469), -- The Exodar - The Exodar
(3584, 93, 469), -- Blood Watch - Blood Watch, Bloodmyst Isle
(3613, 120, 67), -- Garadar - Garadar, Nagrand
(3626, 119, 469), -- Telaar - Telaar, Nagrand
(3644, 117, 469), -- Telredor - Telredor, Zangarmarsh
(3645, 118, 67), -- Zabra'jin - Zabra'jin, Zangarmarsh
(3683, 127, 67), -- Stonebreaker Hold - Stonebreaker Hold, Terokkar Forest
(3684, 121, 469), -- Allerian Stronghold - Allerian Stronghold, Terokkar Forest
(3703, 128, 0), -- Shattrath City - Shattrath, Terokkar Forest
(3712, 122, 0), -- Area 52 - Area 52, Netherstorm
(3718, 151, 67), -- Swamprat Post - Swamprat Post, Zangarmarsh
(3724, 150, 0), -- Cosmowrench - Cosmowrench, Netherstorm
(3738, 139, 0), -- The Stormspire - The Stormspire, Netherstorm
(3744, 123, 67), -- Shadowmoon Village - Shadowmoon Village, Shadowmoon Valley
(3745, 124, 469), -- Wildhammer Stronghold - Wildhammer Stronghold, Shadowmoon Valley
(3766, 164, 469), -- Orebor Harborage - Orebor Harborage, Zangarmarsh
(3769, 126, 67), -- Thunderlord Stronghold - Thunderlord Stronghold, Blade's Edge Mountains
(3772, 125, 469), -- Sylvanaar - Sylvanaar, Blade's Edge Mountains
(3812, 141, 67), -- Spinebreaker Post - Spinebreaker Ridge, Hellfire Peninsula
(3844, 163, 67), -- Mok'Nathal Village - Mok'Nathal Village, Blade's Edge Mountains
(3918, 156, 469), -- Toshley's Station - Toshley's Station, Blade's Edge Mountains
(3920, 149, 469), -- Shatter Point - Shatter Point, Hellfire Peninsula
(3951, 160, 0), -- Evergrove - Evergrove, Blade's Edge Mountains
(3981, 183, 469), -- Valgarde - Valgarde Port, Howling Fjord
(3988, 295, 0), -- Kamagua - Kamagua, Howling Fjord
(3991, 190, 67), -- New Agamand - New Agamand, Howling Fjord
(3998, 185, 469), -- Westguard Keep - Westguard Keep, Howling Fjord
(4000, 191, 67), -- Vengeance Landing - Vengeance Landing, Howling Fjord
(4003, 184, 469), -- Fort Wildervar - Fort Wildervar, Howling Fjord
(4010, 179, 0), -- Mudsprocket - Mudsprocket, Dustwallow Marsh
(4018, 192, 67), -- Camp Winterhoof - Camp Winterhoof, Howling Fjord
(4023, 289, 0), -- Amber Ledge - Amber Ledge, Borean Tundra
(4032, 245, 469), -- Valiance Keep - Valiance Keep, Borean Tundra
(4037, 258, 67), -- Taunka'le Village - Taunka'le Village, Borean Tundra
(4062, 248, 67), -- Apothecary Camp - Apothecary Camp, Howling Fjord
(4087, 213, 0), -- Sun's Reach Harbor - Shattered Sun Staging Area
(4108, 246, 469), -- Fizzcrank Airstrip - Fizzcrank Airstrip, Borean Tundra
(4113, 296, 0), -- Unu'pe - Unu'pe, Borean Tundra
(4121, 226, 0), -- Transitus Shield - Transitus Shield, Coldarra
(4122, 259, 67), -- Bor'gorok Outpost - Bor'gorok Outpost, Borean Tundra
(4129, 257, 67), -- Warsong Hold - Warsong Hold, Borean Tundra
(4152, 294, 0), -- Moa'ki Harbor - Moa'ki, Dragonblight
(4158, 247, 469), -- Stars' Rest - Stars' Rest, Dragonblight
(4159, 255, 469), -- Westfall Brigade Encampment - Westfall Brigade, Grizzly Hills
(4161, 252, 0), -- Wyrmrest Temple - Wyrmrest Temple, Dragonblight
(4165, 256, 67), -- Agmar's Hammer - Agmar's Hammer, Dragonblight
(4169, 251, 469), -- Fordragon Hold - Fordragon Hold, Dragonblight
(4170, 260, 67), -- Kor'kron Vanguard - Kor'koron Vanguard, Dragonblight
(4177, 244, 469), -- Wintergarde Keep - Wintergarde Keep, Dragonblight
(4186, 254, 67), -- Venomspite - Venomspite, Dragonblight
(4204, 253, 469), -- Amberpine Lodge - Amberpine Lodge, Grizzly Hills
(4206, 250, 67), -- Conquest Hold - Conquest Hold, Grizzly Hills
(4211, 249, 67), -- Camp Oneqwah - Camp Oneqwah, Grizzly Hills
(4275, 304, 0), -- The Argent Stand - The Argent Stand, Zul'Drak
(4281, 315, 0), -- Acherus: The Ebon Hold - Acherus: The Ebon Hold
(4312, 305, 0), -- Ebon Watch - Ebon Watch, Zul'Drak
(4317, 306, 0), -- Light's Breach - Light's Breach, Zul'Drak
(4323, 307, 0), -- Zim'Torga - Zim'Torga, Zul'Drak
(4383, 308, 0), -- Lakeside Landing - River's Heart, Sholazar Basin
(4395, 310, 0), -- Dalaran - Dalaran
(4418, 320, 0), -- K3 - K3, The Storm Peaks
(4428, 321, 469), -- Frosthold - Frosthold, The Storm Peaks
(4429, 323, 67), -- Grom'arsh Crash-Site - Grom'arsh Crash-Site, The Storm Peaks
(4441, 324, 67), -- Camp Tunka'lo - Camp Tunka'lo, The Storm Peaks
(4445, 326, 0), -- Ulduar - Ulduar, The Storm Peaks
(4467, 325, 0), -- Death's Rise - Death's Rise, Icecrown
(4477, 333, 0), -- The Shadow Vault - The Shadow Vault, Icecrown
(4484, 327, 0), -- Bouldercrag's Refuge - Bouldercrag's Refuge, The Storm Peaks
(4501, 334, 0), -- The Argent Vanguard - The Argent Vanguard, Icecrown
(4538, 303, 469), -- The Sunken Ring - Valiance Landing Camp, Wintergrasp
(4558, 337, 67), -- Sunreaver's Command - Sunreaver's Command, Crystalsong Forest
(4559, 336, 469), -- Windrunner's Overlook - Windrunner's Overlook, Crystalsong Forest
(4579, 331, 0), -- Dubra'Jin - Gundrak, Zul'Drak
(4580, 335, 0), -- Crusaders' Pinnacle - Crusaders' Pinnacle, Icecrown
(4589, 332, 67), -- The Chilled Quagmire - Warsong Camp, Wintergrasp
(4658, 340, 0); -- Argent Tournament Grounds - Argent Tournament Grounds, Icecrown
