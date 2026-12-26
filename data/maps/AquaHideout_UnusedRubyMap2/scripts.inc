AquaHideout_UnusedRubyMap2_MapScripts::
	.byte 0

@ --- BOFA new areas ---
AquaHideout_UnusedRubyMap2_EventScript_OldBase4::
	trainerbattle_single TRAINER_GRUNT_OLD_BASE_4, AquaHideout_UnusedRubyMap2_Text_OldBase4Intro, AquaHideout_UnusedRubyMap2_Text_OldBase4Defeat
	msgbox AquaHideout_UnusedRubyMap2_Text_OldBase4Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap2_EventScript_OldBaseRuinManiac::
	trainerbattle_single TRAINER_OLD_BASE_RUIN_MANIAC, AquaHideout_UnusedRubyMap2_Text_OldBaseRuinManiacIntro, AquaHideout_UnusedRubyMap2_Text_OldBaseRuinManiacDefeat
	msgbox AquaHideout_UnusedRubyMap2_Text_OldBaseRuinManiacPost, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap2_EventScript_OldBase5::
	trainerbattle_double TRAINER_GRUNT_OLD_BASE_5, AquaHideout_UnusedRubyMap2_Text_OldBase5Intro, AquaHideout_UnusedRubyMap2_Text_OldBase5Defeat, AquaHideout_UnusedRubyMap2_Text_OldBase5NotEnough
	msgbox AquaHideout_UnusedRubyMap2_Text_OldBase5Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap2_EventScript_OldBase6::
	trainerbattle_single TRAINER_GRUNT_OLD_BASE_6, AquaHideout_UnusedRubyMap2_Text_OldBase6Intro, AquaHideout_UnusedRubyMap2_Text_OldBase6Defeat
	msgbox AquaHideout_UnusedRubyMap2_Text_OldBase6Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap2_Text_OldBase4Intro:
	.string "I kept this base clean for years,\n"
	.string "waiting for the day TEAM MAGMA\l"
	.string "came back!$"

AquaHideout_UnusedRubyMap2_Text_OldBase4Defeat:
	.string "What a mess!$"

AquaHideout_UnusedRubyMap2_Text_OldBase4Post:
	.string "Don't touch the panels! I just\n"
	.string "polished them!$"

AquaHideout_UnusedRubyMap2_Text_OldBaseRuinManiacIntro:
	.string "A forgotten base under a tidal\n"
	.string "cave! This is the find of my life!\p"
	.string "Don't you dare step on anything!$"

AquaHideout_UnusedRubyMap2_Text_OldBaseRuinManiacDefeat:
	.string "Watch the floor!$"

AquaHideout_UnusedRubyMap2_Text_OldBaseRuinManiacPost:
	.string "They let me stay because I know\n"
	.string "how the machine works. It reverses\l"
	.string "speed itself!$"

AquaHideout_UnusedRubyMap2_Text_OldBase5Intro:
	.string "Two slow, heavy hitters at once.\n"
	.string "In this room that's a nightmare!$"

AquaHideout_UnusedRubyMap2_Text_OldBase5Defeat:
	.string "Your nightmare, I meant!$"

AquaHideout_UnusedRubyMap2_Text_OldBase5Post:
	.string "Panel's right behind me. Go on.$"

AquaHideout_UnusedRubyMap2_Text_OldBase5NotEnough:
	.string "Come back with two POKéMON that\n"
	.string "can fight. I don't do warm-ups.$"

AquaHideout_UnusedRubyMap2_Text_OldBase6Intro:
	.string "COURTNEY picked each of us\n"
	.string "herself. We won't break!$"

AquaHideout_UnusedRubyMap2_Text_OldBase6Defeat:
	.string "I broke…$"

AquaHideout_UnusedRubyMap2_Text_OldBase6Post:
	.string "She's by the submarine dock, on\n"
	.string "the lowest floor.$"
