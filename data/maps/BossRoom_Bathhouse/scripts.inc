BossRoom_Bathhouse_MapScripts::
	.byte 0

BossRoom_Bathhouse_EventScript_Suki::
	lock
	faceplayer
	goto_if_defeated TRAINER_SUKI, BossRoom_Bathhouse_EventScript_SukiBeaten
	msgbox BossRoom_Bathhouse_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SUKI, BossRoom_Bathhouse_Text_Defeat
BossRoom_Bathhouse_EventScript_SukiBeaten::
	goto_if_set FLAG_RECEIVED_SUKI_REWARD, BossRoom_Bathhouse_EventScript_SukiDone
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_WATER_GEM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	msgbox BossRoom_Bathhouse_Text_Reward, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_SUKI_REWARD
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HEART_SCALE
	giveitem ITEM_WATER_GEM
	closemessage
	release
	end

BossRoom_Bathhouse_EventScript_SukiDone::
	msgbox BossRoom_Bathhouse_Text_Post, MSGBOX_DEFAULT
	release
	end

BossRoom_Bathhouse_EventScript_SukiAce::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MILOTIC, CRY_MODE_NORMAL
	waitmoncry
	release
	end

BossRoom_Bathhouse_Text_Intro:
	.string "Hey! This is a private bath!\p"
	.string "…Oh, you're the one everybody's\n"
	.string "talking about. I'm Suki, and I've\l"
	.string "been soaking so long I'm bored\l"
	.string "stiff.\p"
	.string "Come on, then. Make me break a\n"
	.string "sweat!$"

BossRoom_Bathhouse_Text_Defeat:
	.string "Whew! Now I need another bath!$"

BossRoom_Bathhouse_Text_Reward:
	.string "That was the best workout I've had\n"
	.string "in weeks! These are for you.$"

BossRoom_Bathhouse_Text_Post:
	.string "FLANNERY fights hot. Stay cool and\n"
	.string "you'll be fine.$"
