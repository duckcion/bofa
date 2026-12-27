.set LOCALID_JAW_FOSSIL, 1
.set LOCALID_SAIL_FOSSIL, 2

MirageTower_4F_MapScripts::
	.byte 0

MirageTower_4F_EventScript_JawFossil::
	lock
	faceplayer
	msgbox MirageTower_4F_Text_TakeJawFossil, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MirageTower_4F_EventScript_LeaveJawFossil
	giveitem ITEM_JAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	closemessage
	setflag FLAG_HIDE_MIRAGE_TOWER_JAW_FOSSIL
	setflag FLAG_HIDE_MIRAGE_TOWER_SAIL_FOSSIL
	removeobject LOCALID_JAW_FOSSIL
	delay 30
	setflag FLAG_CHOSE_JAW_FOSSIL
	goto MirageTower_4F_EventScript_CollapseMirageTower
	end

MirageTower_4F_EventScript_LeaveJawFossil::
	msgbox MirageTower_4F_Text_LeftJawFossilAlone, MSGBOX_DEFAULT
	release
	end

MirageTower_4F_EventScript_SailFossil::
	lock
	faceplayer
	msgbox MirageTower_4F_Text_TakeSailFossil, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MirageTower_4F_EventScript_LeaveSailFossil
	giveitem ITEM_SAIL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	closemessage
	setflag FLAG_HIDE_MIRAGE_TOWER_SAIL_FOSSIL
	setflag FLAG_HIDE_MIRAGE_TOWER_JAW_FOSSIL
	removeobject LOCALID_SAIL_FOSSIL
	delay 30
	setflag FLAG_CHOSE_SAIL_FOSSIL
	goto MirageTower_4F_EventScript_CollapseMirageTower
	end

MirageTower_4F_EventScript_LeaveSailFossil::
	msgbox MirageTower_4F_Text_LeaveSailFossilAlone, MSGBOX_DEFAULT
	release
	end

MirageTower_4F_EventScript_CollapseMirageTower::
	setvar VAR_0x8004, 1   @ vertical pan
	setvar VAR_0x8005, 1   @ horizontal pan
	setvar VAR_0x8006, 32  @ num shakes
	setvar VAR_0x8007, 2   @ shake delay
	special ShakeCamera
	waitstate
	special DoMirageTowerCeilingCrumble
	waitstate
	setvar VAR_MIRAGE_TOWER_STATE, 1
	clearflag FLAG_LANDMARK_MIRAGE_TOWER
	warp MAP_ROUTE111, 19, 59
	waitstate
	release
	end

MirageTower_4F_Text_TakeJawFossil:
	.string "You found the JAW FOSSIL.\p"
	.string "If this FOSSIL is taken, the ground\n"
	.string "around it will likely crumble away…\p"
	.string "Take the JAW FOSSIL anyway?$"

MirageTower_4F_Text_LeftJawFossilAlone:
	.string "{PLAYER} left the JAW FOSSIL alone.$"

MirageTower_4F_Text_TakeSailFossil:
	.string "You found the SAIL FOSSIL.\p"
	.string "If this FOSSIL is taken, the ground\n"
	.string "around it will likely crumble away…\p"
	.string "Take the SAIL FOSSIL anyway?$"

MirageTower_4F_Text_LeaveSailFossilAlone:
	.string "{PLAYER} left the SAIL FOSSIL alone.$"

