HoneywindMeadow_MapScripts::
	.byte 0

HoneywindMeadow_EventScript_Picnicker::
	trainerbattle_single TRAINER_HONEY_PICNICKER, HoneywindMeadow_Text_PicnickerIntro, HoneywindMeadow_Text_PicnickerDefeat
	msgbox HoneywindMeadow_Text_PicnickerPost, MSGBOX_AUTOCLOSE
	end

HoneywindMeadow_EventScript_BugManiac::
	trainerbattle_single TRAINER_HONEY_BUG_MANIAC, HoneywindMeadow_Text_BugManiacIntro, HoneywindMeadow_Text_BugManiacDefeat
	msgbox HoneywindMeadow_Text_BugManiacPost, MSGBOX_AUTOCLOSE
	end

HoneywindMeadow_EventScript_Twins::
	trainerbattle_double TRAINER_HONEY_TWINS, HoneywindMeadow_Text_TwinsIntro, HoneywindMeadow_Text_TwinsDefeat, HoneywindMeadow_Text_TwinsNotEnough
	msgbox HoneywindMeadow_Text_TwinsPost, MSGBOX_AUTOCLOSE
	end

HoneywindMeadow_EventScript_Breeder::
	trainerbattle_single TRAINER_HONEY_BREEDER, HoneywindMeadow_Text_BreederIntro, HoneywindMeadow_Text_BreederDefeat
	msgbox HoneywindMeadow_Text_BreederPost, MSGBOX_AUTOCLOSE
	end

HoneywindMeadow_EventScript_ParasolLady::
	trainerbattle_single TRAINER_HONEY_PARASOL_LADY, HoneywindMeadow_Text_ParasolLadyIntro, HoneywindMeadow_Text_ParasolLadyDefeat
	msgbox HoneywindMeadow_Text_ParasolLadyPost, MSGBOX_AUTOCLOSE
	end

HoneywindMeadow_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_HONEY_MAGMA_1, HoneywindMeadow_Text_Grunt1Intro, HoneywindMeadow_Text_Grunt1Defeat
	msgbox HoneywindMeadow_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	end

HoneywindMeadow_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_HONEY_MAGMA_2, HoneywindMeadow_Text_Grunt2Intro, HoneywindMeadow_Text_Grunt2Defeat
	msgbox HoneywindMeadow_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

HoneywindMeadow_EventScript_Sign::
	msgbox HoneywindMeadow_Text_Sign, MSGBOX_SIGN
	end

HoneywindMeadow_Text_PicnickerIntro:
	.string "I packed sandwiches, lemonade and\n"
	.string "five POKéMON. Lunch can wait!$"

HoneywindMeadow_Text_PicnickerDefeat:
	.string "You ate me alive!$"

HoneywindMeadow_Text_PicnickerPost:
	.string "The road winds back and forth past\n"
	.string "the flower fields. The GREENHOUSE\l"
	.string "is at the very end.$"

HoneywindMeadow_Text_BugManiacIntro:
	.string "Hold still! There's a rare one on\n"
	.string "your shoulder!\p"
	.string "…No? Then show me the ones in your\n"
	.string "POKé BALLS!$"

HoneywindMeadow_Text_BugManiacDefeat:
	.string "They all flew off…$"

HoneywindMeadow_Text_BugManiacPost:
	.string "The bees have been acting strange.\n"
	.string "There's smoke down by the\l"
	.string "GREENHOUSE.$"

HoneywindMeadow_Text_TwinsIntro:
	.string "DOT: We're picking flowers!\p"
	.string "FAY: And picking fights!$"

HoneywindMeadow_Text_TwinsDefeat:
	.string "DOT & FAY: Our crowns fell off!$"

HoneywindMeadow_Text_TwinsPost:
	.string "DOT: The sun never sets on this\n"
	.string "meadow.\p"
	.string "FAY: She means it's always sunny.$"

HoneywindMeadow_Text_TwinsNotEnough:
	.string "It takes two POKéMON to battle us.\n"
	.string "Come back when you have them!$"

HoneywindMeadow_Text_BreederIntro:
	.string "Fresh air, sweet nectar and lots\n"
	.string "of exercise. That's how you raise\l"
	.string "strong POKéMON!$"

HoneywindMeadow_Text_BreederDefeat:
	.string "Oh my, yours eat well too!$"

HoneywindMeadow_Text_BreederPost:
	.string "The day care on ROUTE 117 buys all\n"
	.string "of its honey from MELISSA.$"

HoneywindMeadow_Text_ParasolLadyIntro:
	.string "This parasol isn't for rain, dear.\n"
	.string "The sun here is merciless.\p"
	.string "And so am I!$"

HoneywindMeadow_Text_ParasolLadyDefeat:
	.string "I've wilted…$"

HoneywindMeadow_Text_ParasolLadyPost:
	.string "SOLAR BEAM needs no charging in\n"
	.string "light like this. Handy, isn't it?$"

HoneywindMeadow_Text_Grunt1Intro:
	.string "Cough! This smoke gets everywhere!\n"
	.string "But the bees hate it more than we\l"
	.string "do!\p"
	.string "You didn't see any honey thieves\n"
	.string "here. Got it?$"

HoneywindMeadow_Text_Grunt1Defeat:
	.string "I got smoked!$"

HoneywindMeadow_Text_Grunt1Post:
	.string "Fine, it's for the honey. Our\n"
	.string "ADMINS want it for energy bars.\l"
	.string "Don't laugh!$"

HoneywindMeadow_Text_Grunt2Intro:
	.string "That old GREENHOUSE is ours once\n"
	.string "the gardener gives up!\p"
	.string "Stop right there!$"

HoneywindMeadow_Text_Grunt2Defeat:
	.string "Ow! Stung!$"

HoneywindMeadow_Text_Grunt2Post:
	.string "The gardener wouldn't hand over\n"
	.string "the key to VERDANTURF. She's still\l"
	.string "inside.$"

HoneywindMeadow_Text_Sign:
	.string "HONEYWIND MEADOW\p"
	.string "Follow the sand to the GREENHOUSE.\n"
	.string "Please don't pick the flowers.$"
