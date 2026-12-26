GalecrestCliffs_MapScripts::
	.byte 0

GalecrestCliffs_EventScript_BlackBelt1::
	trainerbattle_single TRAINER_GALE_BLACK_BELT_1, GalecrestCliffs_Text_BlackBelt1Intro, GalecrestCliffs_Text_BlackBelt1Defeat
	msgbox GalecrestCliffs_Text_BlackBelt1Post, MSGBOX_AUTOCLOSE
	end

GalecrestCliffs_EventScript_BirdKeeper1::
	trainerbattle_single TRAINER_GALE_BIRD_KEEPER_1, GalecrestCliffs_Text_BirdKeeper1Intro, GalecrestCliffs_Text_BirdKeeper1Defeat
	msgbox GalecrestCliffs_Text_BirdKeeper1Post, MSGBOX_AUTOCLOSE
	end

GalecrestCliffs_EventScript_BirdKeeper2::
	trainerbattle_single TRAINER_GALE_BIRD_KEEPER_2, GalecrestCliffs_Text_BirdKeeper2Intro, GalecrestCliffs_Text_BirdKeeper2Defeat
	msgbox GalecrestCliffs_Text_BirdKeeper2Post, MSGBOX_AUTOCLOSE
	end

GalecrestCliffs_EventScript_Sign::
	msgbox GalecrestCliffs_Text_Sign, MSGBOX_SIGN
	end

GalecrestCliffs_Text_BlackBelt1Intro:
	.string "These cliffs are the DOJO's first\n"
	.string "lesson. I'm the second!$"

GalecrestCliffs_Text_BlackBelt1Defeat:
	.string "I've been taught!$"

GalecrestCliffs_Text_BlackBelt1Post:
	.string "Climb to the top and find MASTER\n"
	.string "ISHIRO. If you dare!$"

GalecrestCliffs_Text_BirdKeeper1Intro:
	.string "Feel that wind? My birds don't\n"
	.string "even need to flap!$"

GalecrestCliffs_Text_BirdKeeper1Defeat:
	.string "Grounded!$"

GalecrestCliffs_Text_BirdKeeper1Post:
	.string "See a ledge? It's a quick way back\n"
	.string "down.$"

GalecrestCliffs_Text_BirdKeeper2Intro:
	.string "Nobody reaches the DOJO without\n"
	.string "passing over my shadow!$"

GalecrestCliffs_Text_BirdKeeper2Defeat:
	.string "I've been blown away!$"

GalecrestCliffs_Text_BirdKeeper2Post:
	.string "The students up there fight one\n"
	.string "after another. No breaks!$"

GalecrestCliffs_Text_Sign:
	.string "GALECREST DOJO\p"
	.string "MASTER ISHIRO teaches here. Four\n"
	.string "battles, no rest.$"
