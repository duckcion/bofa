.set LOCALID_AQUAHIDEOUT_UNUSEDRUBYMAP3_COURTNEY, 3
AquaHideout_UnusedRubyMap3_MapScripts::
	.byte 0

@ --- BOFA new areas ---
AquaHideout_UnusedRubyMap3_EventScript_OldBase7::
	trainerbattle_single TRAINER_GRUNT_OLD_BASE_7, AquaHideout_UnusedRubyMap3_Text_OldBase7Intro, AquaHideout_UnusedRubyMap3_Text_OldBase7Defeat
	msgbox AquaHideout_UnusedRubyMap3_Text_OldBase7Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap3_EventScript_OldBase8::
	trainerbattle_single TRAINER_GRUNT_OLD_BASE_8, AquaHideout_UnusedRubyMap3_Text_OldBase8Intro, AquaHideout_UnusedRubyMap3_Text_OldBase8Defeat
	msgbox AquaHideout_UnusedRubyMap3_Text_OldBase8Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap3_EventScript_Courtney::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox AquaHideout_UnusedRubyMap3_Text_CourtneyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_COURTNEY_OLD_BASE, AquaHideout_UnusedRubyMap3_Text_CourtneyDefeat
	msgbox AquaHideout_UnusedRubyMap3_Text_CourtneyPost, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_LEFTOVERS, AquaHideout_UnusedRubyMap3_EventScript_GiveLeftovers
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AQUAHIDEOUT_UNUSEDRUBYMAP3_COURTNEY
	setflag FLAG_HIDE_OLD_BASE_COURTNEY
	setflag FLAG_HIDE_SEAFLOOR_MAGMA_BLOCKER
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	release
	end

AquaHideout_UnusedRubyMap3_Text_OldBase7Intro:
	.string "This dock was here before AQUA\n"
	.string "ever had a submarine!$"

AquaHideout_UnusedRubyMap3_Text_OldBase7Defeat:
	.string "They still have a submarine, and\n"
	.string "we don't…$"

AquaHideout_UnusedRubyMap3_Text_OldBase7Post:
	.string "The panel on the far side of this\n"
	.string "room goes to the dock.$"

AquaHideout_UnusedRubyMap3_Text_OldBase8Intro:
	.string "You beat everyone else? Then it's\n"
	.string "down to me!$"

AquaHideout_UnusedRubyMap3_Text_OldBase8Defeat:
	.string "Down and out!$"

AquaHideout_UnusedRubyMap3_Text_OldBase8Post:
	.string "COURTNEY… I'm sorry…$"

AquaHideout_UnusedRubyMap3_Text_CourtneyIntro:
	.string "COURTNEY: MAXIE sent you. Of\n"
	.string "course he did.\p"
	.string "He stopped believing. He says the\n"
	.string "sea and the land must share. I do\l"
	.string "not share.\p"
	.string "I turned the machine off. I want\n"
	.string "your real strength, and I want it\l"
	.string "at full speed.\p"
	.string "This is the final analysis,\n"
	.string "{PLAYER}!$"

AquaHideout_UnusedRubyMap3_Text_CourtneyDefeat:
	.string "…Conclusion: I was wrong.$"

AquaHideout_UnusedRubyMap3_Text_CourtneyPost:
	.string "COURTNEY: You did not fight for\n"
	.string "the land or the sea. You fought\l"
	.string "for everyone.\p"
	.string "…I will tell my people to stand\n"
	.string "down. MAXIE can have his truce.\p"
	.string "He is waiting on you. The guards\n"
	.string "at the SEAFLOOR CAVERN off ROUTE\l"
	.string "128 will let you in.\p"
	.string "That panel to the west goes back\n"
	.string "up to the surface.$"

AquaHideout_UnusedRubyMap3_EventScript_GiveLeftovers::
	msgbox AquaHideout_UnusedRubyMap3_Text_GiveLeftovers, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_LEFTOVERS
	return

AquaHideout_UnusedRubyMap3_Text_GiveLeftovers:
	.string "…Take these. We're clearing out of\n"
	.string "here anyway.$"
