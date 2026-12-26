AquaHideout_UnusedRubyMap1_MapScripts::
	.byte 0

@ --- BOFA new areas ---
AquaHideout_UnusedRubyMap1_EventScript_OldBase1::
	trainerbattle_single TRAINER_GRUNT_OLD_BASE_1, AquaHideout_UnusedRubyMap1_Text_OldBase1Intro, AquaHideout_UnusedRubyMap1_Text_OldBase1Defeat
	msgbox AquaHideout_UnusedRubyMap1_Text_OldBase1Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap1_EventScript_OldBase2::
	trainerbattle_single TRAINER_GRUNT_OLD_BASE_2, AquaHideout_UnusedRubyMap1_Text_OldBase2Intro, AquaHideout_UnusedRubyMap1_Text_OldBase2Defeat
	msgbox AquaHideout_UnusedRubyMap1_Text_OldBase2Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap1_EventScript_OldBase3::
	trainerbattle_single TRAINER_GRUNT_OLD_BASE_3, AquaHideout_UnusedRubyMap1_Text_OldBase3Intro, AquaHideout_UnusedRubyMap1_Text_OldBase3Defeat
	msgbox AquaHideout_UnusedRubyMap1_Text_OldBase3Post, MSGBOX_AUTOCLOSE
	end

AquaHideout_UnusedRubyMap1_EventScript_MagmaAlly::
	lock
	faceplayer
	msgbox AquaHideout_UnusedRubyMap1_Text_MagmaAlly, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox AquaHideout_UnusedRubyMap1_Text_MagmaAllyDone, MSGBOX_DEFAULT
	release
	end

AquaHideout_UnusedRubyMap1_Text_OldBase1Intro:
	.string "Welcome to TEAM MAGMA's first\n"
	.string "base! The old security machine\l"
	.string "still works.\p"
	.string "In here, the slow go first!$"

AquaHideout_UnusedRubyMap1_Text_OldBase1Defeat:
	.string "Too slow? Too fast? I'm confused!$"

AquaHideout_UnusedRubyMap1_Text_OldBase1Post:
	.string "The machine never shuts off. Only\n"
	.string "COURTNEY has the switch.$"

AquaHideout_UnusedRubyMap1_Text_OldBase2Intro:
	.string "MAXIE built this place to expand\n"
	.string "the land! We'll finish what he\l"
	.string "started!$"

AquaHideout_UnusedRubyMap1_Text_OldBase2Defeat:
	.string "We're finished…$"

AquaHideout_UnusedRubyMap1_Text_OldBase2Post:
	.string "GROUDON should have been ours.$"

AquaHideout_UnusedRubyMap1_Text_OldBase3Intro:
	.string "The truce is a lie! TEAM MAGMA\n"
	.string "works with nobody!$"

AquaHideout_UnusedRubyMap1_Text_OldBase3Defeat:
	.string "Nobody… helped me…$"

AquaHideout_UnusedRubyMap1_Text_OldBase3Post:
	.string "Take the door. The warp panels\n"
	.string "will spin you around, but there's\l"
	.string "only one way through.$"

AquaHideout_UnusedRubyMap1_Text_MagmaAlly:
	.string "Psst! I'm still loyal to MAXIE. He\n"
	.string "asked me to look after you.\p"
	.string "Let me patch up your team.$"

AquaHideout_UnusedRubyMap1_Text_MagmaAllyDone:
	.string "Listen: an old machine keeps TRICK\n"
	.string "ROOM up in every battle down here.\l"
	.string "The slower POKéMON moves first.\p"
	.string "Come back whenever you need a\n"
	.string "rest.$"
