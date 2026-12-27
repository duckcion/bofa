"""The seven optional bosses. Shown on the "Optional Bosses" sheet; the item sheet and the location names use it too.
(map, name, split, town, way in, room, ace level, opens, extra rewards as item constants, extra Pokemon)"""
BOSSES = [
    ("BossRoom_Study", "Dorian", 2, "Rustboro City", "Upstairs in the house next to the gym", "Fossil study", 25, "After Sidney on Route 116", ["GRASS_GEM"], ""),
    ("BossRoom_Cellar", "Vesper", 3, "Dewford Town", "Downstairs in the second house", "Smuggler's cellar", 34, "After Archie on the Route 106 beach", ["FOCUS_SASH"], ""),
    ("BossRoom_Casino", "Royce", 4, "Mauville City", "Behind the Game Corner's curtain (ask the Gentleman)", "Back-room casino", 46, "After Wally and Admin Courtney in Rusturf Tunnel", [], "Eevee (Lv 40)"),
    ("BossRoom_Bathhouse", "Suki", 5, "Lavaridge Town", "Through the back of the house", "Private bath", 57, "After Glacia in Frostveil Cavern", ["WATER_GEM"], ""),
    ("BossRoom_Treetop", "Thorne", 6, "Fortree City", "Up the rope ladder in the tree house above the gym (ask the Hiker)", "Treetop hideout", 69, "After your rival on Route 119", ["SCIZORITE"], ""),
    ("BossRoom_Observatory", "Celeste", 7, "Mossdeep City", "Upstairs in the house next to the gym", "Observatory", 85, "After Maxie in the Magma Hideout", ["TM_SHADOW_BALL", "COLBUR_BERRY"], ""),
    ("BossRoom_Shrine", "Red", 8, "Sootopolis City", "Ask the Black Belt beside the gym", "Sunken shrine", 91, "After Drake on Dragontide Isle", ["FOCUS_SASH", "WACAN_BERRY"], ""),
]
REWARDS = ["RARE_CANDY", "HEART_SCALE"]      # every boss gives one of each
LEADERS = {2: "Roxanne", 3: "Brawly", 4: "Wattson", 5: "Flannery", 6: "Winona", 7: "Tate & Liza", 8: "Juan"}
