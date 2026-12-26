AbandonedShip_CaptainsOffice_MapScripts::
	.byte 0

AbandonedShip_CaptainsOffice_EventScript_CaptSternAide::
	lock
	faceplayer
	goto_if_set FLAG_EXCHANGED_SCANNER, AbandonedShip_CaptainsOffice_EventScript_ThisIsSSCactus
	checkitem ITEM_SCANNER
	goto_if_eq VAR_RESULT, TRUE, AbandonedShip_CaptainsOffice_EventScript_CanYouDeliverScanner
	goto_if_set FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER, AbandonedShip_CaptainsOffice_EventScript_ThisIsSSCactus
	msgbox AbandonedShip_CaptainsOffice_Text_NoSuccessFindingScanner, MSGBOX_DEFAULT
	release
	end

AbandonedShip_CaptainsOffice_EventScript_CanYouDeliverScanner::
	msgbox AbandonedShip_CaptainsOffice_Text_OhCanYouDeliverScanner, MSGBOX_DEFAULT
	release
	end

AbandonedShip_CaptainsOffice_EventScript_ThisIsSSCactus::
	msgbox AbandonedShip_CaptainsOffice_Text_ThisIsSSCactus, MSGBOX_DEFAULT
	release
	end

AbandonedShip_CaptainsOffice_Text_NoSuccessFindingScanner:
	.string "I'm investigating this ship on behalf\n"
	.string "of CAPT. STERN.\p"
	.string "He also asked me to find a SCANNER,\n"
	.string "but I haven't had any success…$"

AbandonedShip_CaptainsOffice_Text_OhCanYouDeliverScanner:
	.string "Oh! That's a SCANNER!\p"
	.string "Listen, can I get you to deliver that\n"
	.string "to CAPT. STERN?\p"
	.string "I want to investigate this ship a\n"
	.string "little more.$"

AbandonedShip_CaptainsOffice_Text_ThisIsSSCactus:
	.string "This ship is called S.S. CACTUS.\n"
	.string "It seems to be from an earlier era.$"

@ --- BOFA new areas ---
AbandonedShip_CaptainsOffice_EventScript_ShipMagma5::
	trainerbattle_double TRAINER_GRUNT_SHIP_MAGMA_5, AbandonedShip_CaptainsOffice_Text_ShipMagma5Intro, AbandonedShip_CaptainsOffice_Text_ShipMagma5Defeat, AbandonedShip_CaptainsOffice_Text_ShipMagma5NotEnough
	msgbox AbandonedShip_CaptainsOffice_Text_ShipMagma5Post, MSGBOX_AUTOCLOSE
	end

AbandonedShip_CaptainsOffice_Text_ShipMagma5Intro:
	.string "You came for the STORAGE KEY,\n"
	.string "didn't you?\p"
	.string "Two of mine against two of yours.\n"
	.string "Winner keeps it!$"

AbandonedShip_CaptainsOffice_Text_ShipMagma5Defeat:
	.string "A deal's a deal…$"

AbandonedShip_CaptainsOffice_Text_ShipMagma5Post:
	.string "The key is in the corner over\n"
	.string "there. COURTNEY is going to be so\l"
	.string "mad.$"

AbandonedShip_CaptainsOffice_Text_ShipMagma5NotEnough:
	.string "Come back with two POKéMON that\n"
	.string "can fight. I don't do warm-ups.$"
