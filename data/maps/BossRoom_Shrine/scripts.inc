BossRoom_Shrine_MapScripts::
	.byte 0

BossRoom_Shrine_EventScript_Red::
	lock
	faceplayer
	goto_if_defeated TRAINER_RED_SHRINE, BossRoom_Shrine_EventScript_RedBeaten
	msgbox BossRoom_Shrine_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RED_SHRINE, BossRoom_Shrine_Text_Defeat
BossRoom_Shrine_EventScript_RedBeaten::
	goto_if_set FLAG_RECEIVED_RED_REWARD, BossRoom_Shrine_EventScript_RedDone
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_FOCUS_SASH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_WACAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	msgbox BossRoom_Shrine_Text_Reward, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_RED_REWARD
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HEART_SCALE
	giveitem ITEM_FOCUS_SASH
	giveitem ITEM_WACAN_BERRY
	closemessage
	release
	end

BossRoom_Shrine_EventScript_RedDone::
	msgbox BossRoom_Shrine_Text_Post, MSGBOX_DEFAULT
	release
	end

BossRoom_Shrine_EventScript_RedAce::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	waitmoncry
	release
	end

BossRoom_Shrine_Text_Intro:
	.string "…\p"
	.string "…\p"
	.string "…!$"

BossRoom_Shrine_Text_Defeat:
	.string "…$"

BossRoom_Shrine_Text_Reward:
	.string "…\p"
	.string "({PLAYER} was handed something.)$"

BossRoom_Shrine_Text_Post:
	.string "…\p"
	.string "(They nod.)$"
