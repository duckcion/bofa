.set LOCALID_FROSTVEIL_GLACIA, 1

FrostveilCavern_Lake_MapScripts::
	.byte 0

FrostveilCavern_Lake_EventScript_Glacia::
	lock
	faceplayer
	goto_if_defeated TRAINER_GLACIA_FROSTVEIL, FrostveilCavern_Lake_EventScript_GlaciaBeaten
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox FrostveilCavern_Lake_Text_GlaciaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GLACIA_FROSTVEIL, FrostveilCavern_Lake_Text_GlaciaDefeat
	fadedefaultbgm
FrostveilCavern_Lake_EventScript_GlaciaBeaten::
	msgbox FrostveilCavern_Lake_Text_GlaciaPost, MSGBOX_DEFAULT
	giveitem ITEM_ABOMASITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_ABOMASITE
	msgbox FrostveilCavern_Lake_Text_GlaciaBye, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FROSTVEIL_GLACIA
	setflag FLAG_HIDE_FROSTVEIL_GLACIA
	fadescreen FADE_FROM_BLACK
	release
	end

FrostveilCavern_Lake_Text_GlaciaIntro:
	.string "GLACIA: Welcome. I am GLACIA of\n"
	.string "the ELITE FOUR.\p"
	.string "I came to HOENN to train my ICE\n"
	.string "POKéMON in the hottest place I\l"
	.string "could find. This volcano is\l"
	.string "perfect.\p"
	.string "The springs froze? Oh, dear. My\n"
	.string "POKéMON do get carried away.\p"
	.string "Very well. If you can melt us, I\n"
	.string "will take the cold with me.$"

FrostveilCavern_Lake_Text_GlaciaDefeat:
	.string "How your spirit burns…$"

FrostveilCavern_Lake_Text_GlaciaPost:
	.string "GLACIA: You and your POKéMON are\n"
	.string "hotter than magma.\p"
	.string "SIDNEY and PHOEBE wrote to me\n"
	.string "about you. Now I see why. Please,\l"
	.string "take this.$"

FrostveilCavern_Lake_Text_GlaciaBye:
	.string "GLACIA: The springs will run hot\n"
	.string "again, and LAVARIDGE GYM can open\l"
	.string "its doors.\p"
	.string "I will be waiting at the POKéMON\n"
	.string "LEAGUE. Do not let your fire go\l"
	.string "out.$"
