AbandonedShip_Deck_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedShip_Deck_OnTransition
	.byte 0

AbandonedShip_Deck_OnTransition:
	setflag FLAG_LANDMARK_ABANDONED_SHIP
	end

@ --- BOFA new areas ---
AbandonedShip_Deck_EventScript_ShipMagma1::
	trainerbattle_single TRAINER_GRUNT_SHIP_MAGMA_1, AbandonedShip_Deck_Text_ShipMagma1Intro, AbandonedShip_Deck_Text_ShipMagma1Defeat
	msgbox AbandonedShip_Deck_Text_ShipMagma1Post, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Deck_EventScript_ShipMagma4::
	trainerbattle_single TRAINER_GRUNT_SHIP_MAGMA_4, AbandonedShip_Deck_Text_ShipMagma4Intro, AbandonedShip_Deck_Text_ShipMagma4Defeat
	msgbox AbandonedShip_Deck_Text_ShipMagma4Post, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Deck_EventScript_ShipBlocker::
	lock
	faceplayer
	msgbox AbandonedShip_Deck_Text_ShipBlocker, MSGBOX_DEFAULT
	release
	end

AbandonedShip_Deck_Text_ShipMagma1Intro:
	.string "TABITHA said nobody would follow\n"
	.string "us out to this old wreck!$"

AbandonedShip_Deck_Text_ShipMagma1Defeat:
	.string "He was wrong again!$"

AbandonedShip_Deck_Text_ShipMagma1Post:
	.string "The hold is locked, and the\n"
	.string "captain's quarters are crawling\l"
	.string "with us. Go home!$"

AbandonedShip_Deck_Text_ShipMagma4Intro:
	.string "The captain's office is off\n"
	.string "limits! There's a key in there,\l"
	.string "and… uh, forget the key!$"

AbandonedShip_Deck_Text_ShipMagma4Defeat:
	.string "Forget me, too…$"

AbandonedShip_Deck_Text_ShipMagma4Post:
	.string "COURTNEY locked herself in the\n"
	.string "storage hold below with the power\l"
	.string "cells.$"

AbandonedShip_Deck_Text_ShipBlocker:
	.string "This wreck belongs to TEAM MAGMA.\p"
	.string "We're waiting on a delivery from\n"
	.string "ADMIN TABITHA in NEW MAUVILLE.\l"
	.string "Nobody boards until then!$"
