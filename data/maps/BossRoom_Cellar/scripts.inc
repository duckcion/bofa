BossRoom_Cellar_MapScripts::
	.byte 0

BossRoom_Cellar_EventScript_Vesper::
	lock
	faceplayer
	goto_if_defeated TRAINER_VESPER, BossRoom_Cellar_EventScript_VesperBeaten
	msgbox BossRoom_Cellar_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VESPER, BossRoom_Cellar_Text_Defeat
BossRoom_Cellar_EventScript_VesperBeaten::
	goto_if_set FLAG_RECEIVED_VESPER_REWARD, BossRoom_Cellar_EventScript_VesperDone
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_FOCUS_SASH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	msgbox BossRoom_Cellar_Text_Reward, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_VESPER_REWARD
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HEART_SCALE
	giveitem ITEM_FOCUS_SASH
	closemessage
	release
	end

BossRoom_Cellar_EventScript_VesperDone::
	msgbox BossRoom_Cellar_Text_Post, MSGBOX_DEFAULT
	release
	end

BossRoom_Cellar_EventScript_VesperAce::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HONCHKROW, CRY_MODE_NORMAL
	waitmoncry
	release
	end

BossRoom_Cellar_Text_Intro:
	.string "…You came down here on purpose?\p"
	.string "I'm Vesper. Those crates aren't\n"
	.string "mine, and you never saw them.\p"
	.string "I don't like loose ends. I don't\n"
	.string "like talking, either.$"

BossRoom_Cellar_Text_Defeat:
	.string "…Hm. Fine.$"

BossRoom_Cellar_Text_Reward:
	.string "Take these. They fell off a boat.\p"
	.string "You never got them from me.$"

BossRoom_Cellar_Text_Post:
	.string "You're still here. I said you never\n"
	.string "saw this place.$"
