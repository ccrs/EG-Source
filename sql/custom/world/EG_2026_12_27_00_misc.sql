--
DELETE FROM `quest_greeting` WHERE (`Type` = 0 AND `ID` IN (656, 661, 733, 1343, 1938, 1952, 2229, 2277, 3050, 4047, 4453, 4794, 5598, 5888, 6169, 6868, 6946, 7802, 7876, 8256, 8379, 9536, 10321, 10428, 11259, 11596, 32444)) OR (`Type` = 1 AND `ID` IN (2713, 138492));
INSERT INTO `quest_greeting` (`ID`, `Type`, `GreetEmoteType`, `GreetEmoteDelay`, `Greeting`, `VerifiedBuild`) VALUES
(656, 0, 5, 0, 'There were thieves everywhere! $b$bIt was horrible.  The cave came down on us.  I think the mining company is all dead, including my brother, the Foreman.', 11159), -- Wilder Thistlenettle
(661, 0, 0, 0, 'Greetings. What business have you with the Carevin family? Do you seek to assist the Carevins in their battle against the undead?', 0), -- Jonathan Carevin
(733, 0, 0, 0, 'You watch where you step around here, $Gson:lass;.  You might not be a part of our outfit, but that doesn\'t mean I won\'t take a cane to you if you fall out of line!', 12340), -- Sergeant Yohwa
(1343, 0, 1, 0, 'Well, if it isn\'t a young, bristling $c, no doubt drawn here by talk of my exploits in fields of battle!$B$BNo time for stories now, for there are great, important deeds that need doing!  So if you\'re looking for glory, then luck shines on you today...', 11159), -- Mountaineer Stormpike
(1938, 0, 0, 0, 'The Kirin Tor did not heed my warnings!  The Alliance is a sham.  Arugal is a wreckless fool.', 0), -- Dalar Dawnweaver
(1952, 0, 0, 0, 'Hello, $C.  If you\'re here, then you must know that Silverpine is saturated with our enemies.  To survive, the Forsaken must drive them back!', 0), -- High Executor Hadrec
(2229, 0, 0, 0, 'To think, the place the Warchief was born and raised lies so close.', 0), -- Krusk
(2277, 0, 0, 0, 'I have a great deal of work to do.  Are you here to aid me with my research?', 0), -- Loremaster Dibbs
(3050, 0, 0, 0, 'The tauren are sons and daughters of the Earthmother, and we show respect to all her children.  Even the beasts we slay are cherished, as their bodies give nourishment and their skins provide warmth.', 0), -- Veren Tallstrider
(4047, 0, 0, 0, 'The spirits of nature are powers to respect.  They offer great aid to the worthy, and mete out swift death to the foolish.', 0), -- Zor Lonetree
(4453, 0, 0, 0, 'Be careful where you put that foot of yours, $gmister:ma\'am;.  We\'re not all blessed with the lofty height of a $r.', 11159), -- Wizzle Brassbolts
(4794, 0, 1, 0, 'Researching in Theramore is an interesting job, but it\'s sure hard to find a soft bed in this town!', 11159), -- Morgan Stern
(5598, 0, 6, 0, 'What do you ask of me?', 0), -- Atal'ai Exile
(5888, 0, 1, 0, 'The earth calls to you, $N. Go to it, and know that your brethren are proud of you and all you will accomplish.', 0), -- Seer Ravenfeather
(6169, 0, 5, 0, 'I\'m on quest.  A quest!  A quest for new alloys and harder metals for the greatest invention of all!!', 12340), -- Klockmort Spannerspan
(6868, 0, 6, 0, 'Whatcha need, $c?  I trust that you\'ve come out to this wasteland for a reason other than idle chit chat.', 0), -- Jarkal Mossmeld
(6946, 0, 0, 0, 'Mathias found me left for dead by the Venture Co. in the Barrens. Had it not been for him, I\'d have been prowler fodder.', 0), -- Renzik "The Shiv"
(7802, 0, 0, 0, 'So few make it this far, even fewer make it past. Do not become a statistic, $N.', 0), -- Galvan the Ancient
(7876, 0, 1, 0, 'Some people wonder what we\'re doing out here in the desert.  Well... if I told you, then you\'d stay and try to make our profits!', 11159), -- Tran'rek
(8256, 0, 1, 0, 'Greetings, $N.', 0), -- Curator Thorius
(8379, 0, 0, 0, 'If you are here to beg for the privilege of working for me, then your company is quite welcome. Otherwise, there is little chance you are of any use to me.', 0), -- Archmage Xylem
(9536, 0, 1, 0, 'The quest for wealth is the only goal for a respectable goblin.$B$BWell, maybe wealth... and a big, loud death!', 11159), -- Maxwort Uberglint
(10321, 0, 0, 0, '<Emberstrife acknowledges your presence.>', 0), -- Emberstrife
(10428, 0, 1, 0, 'Whitereach Post started off as a small hunting camp... Now, everyone wants to set up shop and call this home.$B$B<Motega shrugs his shoulder>', 0), -- Motega Firemane
(11259, 0, 1, 0, 'Desolace is not such a bad place, if you don\'t mind the constant harassments from the centaurs.', 0), -- Nataka Longhorn
(11596, 0, 1, 0, 'My business plan never accounted for housing giant kodos... maybe I should have gone into the underwater basket weaving business instead.', 0), -- Smeed Scrabblescrew
(32444, 0, 0, 0, 'You have fresh orders, $n.  Get ready!', 12340), -- Kibli Killohertz
(2713, 1, 0, 0, 'This wooden board holds roughly-made wanted posters.', 12340), -- Wanted Board
(138492, 1, 0, 0, 'These shards glint with an unnatural sheen.  It is clear that they hide a deep power within.', 0); -- Shards of Myzrael
