"""BOFA wild encounter design: every table that design.py writes into src/data/wild_encounters.json.

One line per table:  MAP | split | levels | Pokemon in slot order
  land   12 slots: 20 20 10 10 10 10 5 5 4 4 1 1
  surf    5 slots: 60 30 5 4 1        rock 5 slots: same odds
  rod     3 slots: 60 20 20 (Good Rod; the Old and Super Rod slots are filled with the same fish)
The named Pokemon is moved up to the stage its level has reached (level-up evolutions only).
^ = the table's top level, so a Repel with a lead of that level leaves only the ^ slots.
Several maps separated by commas share one table. Splits 1-3 grass and rod tables are the user's own and not in here.
"""
LAND = """
# ---- Split 4 (caps 41 / 44 / 47)
ROUTE110 | 4 | 34-36 | Blitzle Gulpin Abra Doduo Meowth^ Poochyena Plusle^ Minun^ Elekid Voltorb Mime_Jr Mime_Jr
ROUTE117 | 4 | 35-37 | Bunnelby Ledyba Aipom^ Lillipup Togepi Illumise^ Ralts Miltank^ Scatterbug Volbeat^ Chansey Chansey
# ---- Split 5 (caps 54 / 56 / 58)
ROUTE112 | 5 | 44-46 | Ponyta Numel Machop Cubone^ Meowth Rattata^ Girafarig Kangaskhan^ Miltank Tauros^ Chimchar Chimchar
FIERY_PATH | 5 | 45-47 | Slugma Koffing Grimer Magby^ Heatmor Pansear^ Darumaka^ Torkoal Growlithe Vulpix Torchic Torchic
ROUTE113 | 5 | 45-47 | Spinda Nincada Dunsparce^ Torkoal Klink Heatmor^ Drilbur^ Pawniard Durant Durant Larvesta Larvesta
ROUTE114 | 5 | 45-47 | Seviper Zangoose Teddiursa Seedot^ Swablu Surskit^ Lickitung Lotad^ Stantler^ Snubbull Chespin Chespin
METEOR_FALLS_1F_1R | 5 | 46-48 | Zubat Solrock Lunatone Clefairy^ Baltoy Elgyem Munna^ Carbink Sigilyph^ Sigilyph^ Bagon Bagon
JAGGED_PASS | 5 | 47-49 | Machop Rhyhorn Skorupi Numel^ Diglett Spoink^ Houndour^ Whismur Scraggy Magby^ Fennekin Fennekin
# ---- Split 6 (caps 66 / 70), after Surf and the Go-Goggles
ROUTE111 | 6 | 56-58 | Cacnea Hippopotas Baltoy Skorupi^ Maractus^ Trapinch Sandile^ Helioptile Sigilyph Darumaka^ Gible Gible
MIRAGE_TOWER_1F,MIRAGE_TOWER_2F | 6 | 57-59 | Baltoy Dwebble Yamask Golett^ Trapinch Bronzor^ Sandshrew^ Hippopotas Lileep Anorith^ Archen Aerodactyl
MIRAGE_TOWER_3F,MIRAGE_TOWER_4F | 6 | 58-60 | Baltoy Yamask Golett Dwebble^ Omanyte^ Kabuto Lileep Anorith^ Shieldon Cranidos^ Archen Aerodactyl
ROUTE118 | 6 | 56-58 | Electrike Girafarig Tauros Kecleon^ Lillipup Bouffalant Pachirisu^ Blitzle^ Zigzagoon^ Kangaskhan Eevee Eevee
ROUTE119 | 6 | 57-59 | Tropius Paras Tangela Pansage^ Scyther Yanma Aipom^ Joltik Kecleon^ Venipede^ Treecko Treecko
NEW_MAUVILLE_ENTRANCE,NEW_MAUVILLE_INSIDE | 6 | 57-59 | Voltorb Magnemite Klink Ditto^ Tynamo Pachirisu^ Elekid Elgyem^ Joltik Porygon^ Rotom Rotom
ROUTE115 | 6 | 57-59 | Taillow Jigglypuff Swablu Hoothoot^ Machop Abra^ Stantler Drowzee^ Ralts Chatot^ Piplup Piplup
# ---- Split 7 (caps 73 / 80 / 86)
ROUTE120 | 7 | 61-63 | Seedot Carnivine Zorua Sewaddle Scyther^ Deerling^ Absol Budew^ Kecleon Pidove^ Bulbasaur Bulbasaur
SCORCHED_SLAB | 7 | 62-64 | Heatmor Solrock Ponyta Torkoal^ Rhyhorn Pansear^ Darumaka Growlithe Vulpix Magby^ Larvesta Larvesta
ROUTE121 | 7 | 62-64 | Drowzee Stantler Glameow Shuppet Eevee^ Solosis^ Espurr Gothita^ Furfrou Zigzagoon^ Ralts Ralts
SAFARI_ZONE_SOUTH | 7 | 62-64 | Girafarig Doduo Tauros Nidoran_F Nidoran_M^ Meowth^ Miltank Bunnelby^ Kangaskhan^ Pinsir Chansey Chansey
SAFARI_ZONE_SOUTHWEST | 7 | 62-64 | Rhyhorn Doduo Wynaut Lickitung Psyduck^ Natu^ Kangaskhan^ Tauros Exeggcute^ Eevee Chansey Chansey
SAFARI_ZONE_NORTH | 7 | 64-66 | Phanpy Natu Scyther Gligar^ Rhyhorn Mankey^ Heracross Dunsparce^ Pancham^ Machop Munchlax Munchlax
SAFARI_ZONE_NORTHWEST | 7 | 64-66 | Bouffalant Deerling Ponyta Shinx^ Girafarig Zangoose^ Pinsir Heracross^ Scyther Slakoth^ Slakoth Munchlax
SAFARI_ZONE_SOUTHEAST | 7 | 64-66 | Hoothoot Aipom Murkrow Sunkern^ Kricketot^ Mareep Chatot Stantler^ Spinarak^ Gligar Togetic Togetic
SAFARI_ZONE_NORTHEAST | 7 | 64-66 | Pineco Hoothoot Munchlax^ Houndour Miltank Girafarig^ Teddiursa Murkrow^ Shuckle^ Smeargle Larvitar Larvitar
MT_PYRE_1F,MT_PYRE_2F,MT_PYRE_3F | 7 | 64-66 | Shuppet Duskull Yamask Gastly^ Litwick Drowzee^ Drifloon^ Phantump Pumpkaboo^ Honedge Rotom Rotom
MT_PYRE_4F,MT_PYRE_5F,MT_PYRE_6F | 7 | 65-67 | Duskull Sableye Golett Misdreavus^ Gastly Yamask^ Honedge^ Absol Litwick^ Zorua Rotom Rotom
MT_PYRE_EXTERIOR | 7 | 64-66 | Murkrow Vulpix Stunky Hoothoot^ Espurr Snubbull^ Houndour^ Chingling Misdreavus^ Absol Eevee Eevee
MT_PYRE_SUMMIT | 7 | 66-68 | Chingling Sableye Natu Gothita^ Munna Solosis^ Absol Girafarig^ Sigilyph^ Ralts Beldum Beldum
ROUTE123 | 7 | 65-67 | Seviper Zangoose Shroomish Cacnea^ Budew Pancham^ Exeggcute Heracross^ Bouffalant^ Taillow Snivy Snivy
MAGMA_HIDEOUT_1F,MAGMA_HIDEOUT_2F_1R,MAGMA_HIDEOUT_2F_2R,MAGMA_HIDEOUT_2F_3R | 7 | 67-69 | Slugma Torkoal Geodude Koffing^ Magby Rhyhorn^ Onix Houndour^ Numel^ Darumaka Charmander Larvesta
MAGMA_HIDEOUT_3F_1R,MAGMA_HIDEOUT_3F_2R,MAGMA_HIDEOUT_3F_3R,MAGMA_HIDEOUT_4F | 7 | 68-70 | Heatmor Torkoal Rhyhorn Drilbur^ Darumaka Ponyta^ Houndour Magby^ Carbink Growlithe Charmander Larvesta
# ---- Split 8 (caps 90 / 92 / 96)
SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM,SHOAL_CAVE_LOW_TIDE_INNER_ROOM | 8 | 78-80 | Spheal Zubat Seel Krabby^ Snorunt Binacle^ Shellder^ Smoochum Delibird^ Cryogonal Lapras Lapras
SHOAL_CAVE_LOW_TIDE_STAIRS_ROOM,SHOAL_CAVE_LOW_TIDE_LOWER_ROOM | 8 | 79-81 | Zubat Snorunt Swinub Cubchoo^ Bergmite Spheal^ Vanillite Smoochum^ Sneasel^ Cryogonal Amaura Amaura
SHOAL_CAVE_LOW_TIDE_ICE_ROOM | 8 | 80-82 | Snorunt Swinub Lapras Vanillite^ Cubchoo Snover^ Smoochum Sneasel^ Cryogonal^ Bergmite Amaura Amaura
SEAFLOOR_CAVERN_ROOM1,SEAFLOOR_CAVERN_ROOM2,SEAFLOOR_CAVERN_ROOM3,SEAFLOOR_CAVERN_ROOM4 | 8 | 80-82 | Zubat Roggenrola Dwebble Mawile^ Sableye Carbink^ Krabby Druddigon^ Aron^ Beldum Beldum Omanyte
SEAFLOOR_CAVERN_ROOM5,SEAFLOOR_CAVERN_ROOM6,SEAFLOOR_CAVERN_ROOM7,SEAFLOOR_CAVERN_ROOM8 | 8 | 81-83 | Roggenrola Zubat Onix Sableye^ Binacle Geodude^ Druddigon Aron^ Kabuto^ Beldum Beldum Drilbur
CAVE_OF_ORIGIN_ENTRANCE,CAVE_OF_ORIGIN_1F,CAVE_OF_ORIGIN_UNUSED_RUBY_SAPPHIRE_MAP1,CAVE_OF_ORIGIN_UNUSED_RUBY_SAPPHIRE_MAP2,CAVE_OF_ORIGIN_UNUSED_RUBY_SAPPHIRE_MAP3 | 8 | 82-84 | Sableye Zubat Noibat Solrock^ Baltoy Chingling^ Bronzor^ Lunatone Carbink^ Bagon Axew Druddigon
METEOR_FALLS_1F_2R,METEOR_FALLS_B1F_1R | 8 | 80-82 | Zubat Solrock Aerodactyl Clefairy^ Elgyem Druddigon^ Noibat Carbink^ Sigilyph^ Bagon Lunatone Axew
METEOR_FALLS_B1F_2R | 8 | 81-83 | Zubat Druddigon Noibat Axew Solrock^ Carbink^ Aerodactyl^ Lunatone Bagon Bagon Deino Goomy
SKY_PILLAR_1F,SKY_PILLAR_3F,SKY_PILLAR_5F | 8 | 84-86 | Shuppet Baltoy Golett Sableye^ Sigilyph Swablu^ Bronzor^ Noibat Skarmory^ Aerodactyl Archen Bagon
ROUTE130 | 8 | 76-78 | Wynaut Wynaut Wynaut Wynaut Wynaut Wynaut Wynaut Wynaut Wynaut Wynaut Ditto Ditto
# ---- Victory Road
VICTORY_ROAD_1F | 9 | 86-88 | Makuhita Whismur Machop Zubat^ Meditite Onix^ Aron Druddigon^ Deino Pawniard^ Deino Drilbur
VICTORY_ROAD_B1F | 9 | 87-89 | Rhyhorn Roggenrola Mawile Scraggy^ Golett Sableye^ Durant^ Bronzor Riolu Axew^ Larvitar Larvitar
VICTORY_ROAD_B2F | 9 | 88-90 | Throh Sawk Zubat Klink^ Noibat Skarmory^ Drilbur Druddigon^ Aron^ Beldum Gible Pawniard
# ---- Postgame
METEOR_FALLS_STEVENS_CAVE | 10 | 92-94 | Aron Roggenrola Carbink Bronzor^ Druddigon Klink^ Mawile^ Skarmory Aerodactyl^ Lunatone Beldum Beldum
DESERT_UNDERPASS | 10 | 92-94 | Ditto Whismur Lileep Anorith^ Omanyte Kabuto^ Cranidos Shieldon^ Tirtouga Tyrunt^ Amaura Archen
ARTISAN_CAVE_1F,ARTISAN_CAVE_B1F | 10 | 92-94 | Smeargle Smeargle Smeargle Smeargle Smeargle Smeargle Smeargle Smeargle Smeargle Smeargle Smeargle Smeargle
ALTERING_CAVE | 10 | 92-94 | Ditto Wynaut Unown Smeargle^ Kecleon Zubat^ Porygon Eevee^ Munchlax^ Aerodactyl Larvesta Beldum
"""
SURF = """
# ---- Split 6: everything on water waits for Surf (from Flannery)
PETALBURG_CITY | 6 | 56-58 | Marill Ducklett^ Goldeen Poliwag^ Piplup
ROUTE102 | 6 | 56-58 | Marill Psyduck^ Surskit Lotad^ Mudkip
ROUTE103 | 6 | 56-58 | Wingull Krabby^ Buizel Corphish^ Staryu
ROUTE104 | 6 | 56-58 | Krabby Ducklett^ Wingull Binacle^ Totodile
PETALBURG_COAST | 6 | 56-58 | Wingull Clauncher Shellder^ Tentacool^ Skrelp
ROUTE105 | 6 | 57-59 | Tentacool Spheal Mantyke^ Pelipper^ Qwilfish
ROUTE106 | 6 | 57-59 | Tentacool Wingull^ Luvdisc Corsola^ Lapras
DEWFORD_TOWN | 6 | 57-59 | Tentacool Wingull^ Mantyke Qwilfish^ Corsola
ROUTE107 | 6 | 57-59 | Finneon Staryu Mantyke^ Remoraid^ Oshawott
ROUTE108 | 6 | 57-59 | Frillish Finneon^ Relicanth Skrelp^ Feebas
ROUTE109 | 6 | 57-59 | Buizel Staryu Corsola^ Luvdisc^ Squirtle
SLATEPORT_CITY | 6 | 57-59 | Remoraid Alomomola^ Clamperl Relicanth^ Horsea
ROUTE110 | 6 | 57-59 | Qwilfish Clauncher Chinchou^ Carvanha^ Froakie
MAUVILLE_CITY | 6 | 57-59 | Poliwag Panpour^ Psyduck Buizel^ Feebas
ROUTE111 | 6 | 57-59 | Barboach Basculin^ Wooper Stunfisk^ Feebas
ROUTE114 | 6 | 57-59 | Goldeen Poliwag Lotad^ Psyduck^ Froakie
ROUTE115 | 6 | 57-59 | Wailmer Horsea Skrelp^ Seel^ Squirtle
METEOR_FALLS_1F_1R | 6 | 57-59 | Barboach Zubat^ Chinchou Lunatone^ Dratini
HONEYWIND_MEADOW | 6 | 56-58 | Surskit Marill Ducklett^ Lotad^ Oshawott
ROUTE117 | 6 | 57-59 | Marill Psyduck^ Poliwag Surskit^ Wooper
ROUTE118 | 6 | 57-59 | Carvanha Basculin^ Finneon Corphish^ Dratini
ROUTE119 | 6 | 57-59 | Poliwag Lotad^ Ducklett Surskit^ Totodile
ABANDONED_SHIP_ROOMS_B1F,ABANDONED_SHIP_HIDDEN_FLOOR_CORRIDORS | 6 | 58-60 | Tentacool Frillish^ Qwilfish Clamperl^ Alomomola
GALECREST_CLIFFS | 6 | 58-60 | Wingull Mantyke^ Binacle Wailmer^ Piplup
# ---- Split 7
ROUTE120 | 7 | 61-63 | Ducklett Surskit^ Stunfisk Goomy Mudkip
SCORCHED_SLAB | 7 | 62-64 | Barboach Zubat^ Stunfisk Wooper^ Feebas
ROUTE121 | 7 | 62-64 | Wingull Staryu Slowpoke^ Corphish^ Magikarp
SAFARI_ZONE_SOUTHWEST | 7 | 62-64 | Psyduck Marill Slowpoke^ Poliwag^ Dratini
SAFARI_ZONE_NORTHWEST | 7 | 64-66 | Ducklett Wooper^ Buizel Lotad^ Squirtle
SAFARI_ZONE_SOUTHEAST | 7 | 64-66 | Wooper Marill Tympole^ Remoraid^ Totodile
LILYCOVE_CITY | 7 | 63-65 | Remoraid Staryu Mantyke^ Wingull^ Lapras
ROUTE122 | 7 | 64-66 | Frillish Wailmer^ Drifloon Relicanth^ Lapras
ROUTE123 | 7 | 65-67 | Slowpoke Psyduck^ Ducklett Goomy Oshawott
ROUTE124 | 7 | 69-71 | Tentacool Spheal Shellder^ Staryu^ Dratini
MOSSDEEP_CITY | 7 | 69-71 | Wailmer Clauncher Corsola^ Mantyke^ Lapras
# ---- Split 8
UNDERWATER_ROUTE124 | 8 | 77-79 | Clamperl Horsea Relicanth^ Chinchou^ Omanyte
UNDERWATER_ROUTE126 | 8 | 77-79 | Skrelp Relicanth^ Frillish Clamperl^ Kabuto
ROUTE125 | 8 | 76-78 | Spheal Shellder^ Seel Delibird^ Piplup
ROUTE126 | 8 | 76-78 | Alomomola Mantyke^ Luvdisc Qwilfish^ Relicanth
ROUTE127 | 8 | 76-78 | Carvanha Horsea Basculin^ Buizel^ Magikarp
ROUTE128 | 8 | 76-78 | Corsola Staryu Binacle^ Luvdisc^ Tirtouga
ROUTE129 | 8 | 76-78 | Wailmer Finneon^ Relicanth Mantyke^ Lapras
ROUTE130 | 8 | 76-78 | Frillish Alomomola^ Slowpoke Skrelp^ Dratini
ROUTE131 | 8 | 76-78 | Finneon Clauncher Binacle^ Corsola^ Squirtle
PACIFIDLOG_TOWN | 8 | 76-78 | Buizel Clauncher Remoraid^ Corsola^ Tirtouga
ROUTE132 | 8 | 77-79 | Qwilfish Horsea Krabby^ Carvanha^ Kabuto
ROUTE133 | 8 | 77-79 | Krabby Shellder^ Qwilfish Clamperl^ Oshawott
ROUTE134 | 8 | 77-79 | Binacle Horsea Basculin^ Krabby^ Mudkip
SOOTOPOLIS_CITY | 8 | 78-80 | Goldeen Magikarp Psyduck^ Feebas^ Dratini
SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM,SHOAL_CAVE_LOW_TIDE_INNER_ROOM | 8 | 78-80 | Spheal Seel^ Shellder Krabby^ Lapras
SEAFLOOR_CAVERN_ENTRANCE,SEAFLOOR_CAVERN_ROOM6,SEAFLOOR_CAVERN_ROOM7 | 8 | 80-82 | Frillish Chinchou^ Skrelp Relicanth^ Lapras
METEOR_FALLS_1F_2R,METEOR_FALLS_B1F_1R,METEOR_FALLS_B1F_2R | 8 | 80-82 | Barboach Feebas Relicanth^ Zubat^ Dratini
EVER_GRANDE_CITY | 9 | 84-86 | Luvdisc Staryu Wailmer^ Corsola^ Magikarp
VICTORY_ROAD_B2F | 9 | 87-89 | Barboach Psyduck^ Slowpoke Basculin^ Dratini
"""
ROD = """
# ---- Split 4
ROUTE109 | 4 | 34-36 | Finneon Buizel^ Staryu
SLATEPORT_CITY | 4 | 34-36 | Clamperl Remoraid^ Alomomola^
ROUTE110 | 4 | 34-36 | Qwilfish Tentacool^ Skrelp
MAUVILLE_CITY | 4 | 35-37 | Poliwag Panpour^ Feebas
ROUTE111 | 4 | 36-38 | Barboach Basculin^ Corphish
HONEYWIND_MEADOW | 4 | 38-40 | Goldeen Lotad^ Magikarp
ROUTE118 | 4 | 36-38 | Carvanha Buizel^ Basculin
# ---- Split 5
ROUTE114 | 5 | 45-47 | Goldeen Psyduck^ Poliwag
METEOR_FALLS_1F_1R | 5 | 46-48 | Barboach Wooper^ Relicanth
# ---- Split 6
ROUTE105 | 6 | 57-59 | Wailmer Tentacool^ Chinchou
ROUTE107 | 6 | 57-59 | Remoraid Finneon^ Clauncher
ROUTE108 | 6 | 57-59 | Skrelp Frillish^ Relicanth
ROUTE119 | 6 | 57-59 | Carvanha Poliwag^ Feebas
ABANDONED_SHIP_ROOMS_B1F,ABANDONED_SHIP_HIDDEN_FLOOR_CORRIDORS | 6 | 58-60 | Tentacool Skrelp^ Frillish
GALECREST_CLIFFS | 6 | 58-60 | Binacle Qwilfish^ Magikarp
# ---- Split 7
ROUTE120 | 7 | 61-63 | Goldeen Stunfisk^ Feebas
SCORCHED_SLAB | 7 | 62-64 | Barboach Wooper^ Goldeen
ROUTE121 | 7 | 62-64 | Krabby Slowpoke^ Carvanha
SAFARI_ZONE_SOUTHWEST | 7 | 62-64 | Goldeen Poliwag^ Magikarp
SAFARI_ZONE_NORTHWEST | 7 | 64-66 | Poliwag Basculin^ Feebas
SAFARI_ZONE_SOUTHEAST | 7 | 64-66 | Remoraid Wooper^ Tympole
LILYCOVE_CITY | 7 | 63-65 | Tentacool Shellder^ Staryu
ROUTE122 | 7 | 64-66 | Finneon Frillish^ Goldeen
ROUTE123 | 7 | 65-67 | Corphish Barboach^ Magikarp
ROUTE124 | 7 | 69-71 | Wailmer Shellder^ Horsea
MOSSDEEP_CITY | 7 | 69-71 | Corsola Clauncher^ Binacle
# ---- Split 8
ROUTE125 | 8 | 76-78 | Seel Spheal^ Shellder
ROUTE126 | 8 | 76-78 | Chinchou Clamperl^ Horsea
ROUTE127 | 8 | 76-78 | Carvanha Basculin^ Horsea
ROUTE128 | 8 | 76-78 | Luvdisc Remoraid^ Staryu
ROUTE129 | 8 | 76-78 | Wailmer Mantyke^ Relicanth
ROUTE130 | 8 | 76-78 | Alomomola Frillish^ Skrelp
ROUTE131 | 8 | 76-78 | Clauncher Finneon^ Binacle
PACIFIDLOG_TOWN | 8 | 76-78 | Remoraid Corsola^ Buizel
ROUTE132 | 8 | 77-79 | Krabby Carvanha^ Horsea
ROUTE133 | 8 | 77-79 | Shellder Krabby^ Clamperl
ROUTE134 | 8 | 77-79 | Binacle Basculin^ Horsea
SOOTOPOLIS_CITY | 8 | 78-80 | Goldeen Feebas^ Magikarp
SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM,SHOAL_CAVE_LOW_TIDE_INNER_ROOM | 8 | 78-80 | Seel Krabby^ Shellder
SEAFLOOR_CAVERN_ENTRANCE,SEAFLOOR_CAVERN_ROOM6,SEAFLOOR_CAVERN_ROOM7 | 8 | 80-82 | Chinchou Relicanth^ Skrelp
METEOR_FALLS_1F_2R,METEOR_FALLS_B1F_1R,METEOR_FALLS_B1F_2R | 8 | 80-82 | Barboach Goldeen^ Dratini
EVER_GRANDE_CITY | 9 | 84-86 | Corsola Luvdisc^ Staryu
VICTORY_ROAD_B2F | 9 | 87-89 | Barboach Basculin^ Feebas
"""
ROCK = """
ROUTE111 | 4 | 36-38 | Geodude Dwebble^ Nosepass Bonsly^ Shuckle
ROUTE114 | 5 | 45-47 | Dwebble Geodude^ Bonsly Roggenrola^ Kabuto
SAFARI_ZONE_NORTH | 7 | 64-66 | Geodude Sudowoodo^ Shuckle Roggenrola^ Aerodactyl
SAFARI_ZONE_NORTHEAST | 7 | 64-66 | Shuckle Geodude^ Sudowoodo Nosepass^ Larvitar
VICTORY_ROAD_B1F | 9 | 87-89 | Geodude Roggenrola^ Dwebble Nosepass^ Larvitar
"""
