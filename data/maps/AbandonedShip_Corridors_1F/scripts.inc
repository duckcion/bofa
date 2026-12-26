AbandonedShip_Corridors_1F_MapScripts::
	.byte 0

AbandonedShip_Corridors_1F_EventScript_Youngster::
	msgbox AbandonedShip_Corridors_1F_Text_IsntItFunHere, MSGBOX_NPC
	end

AbandonedShip_Corridors_1F_EventScript_Charlie::
	trainerbattle_single TRAINER_CHARLIE, AbandonedShip_Corridors_1F_Text_CharlieIntro, AbandonedShip_Corridors_1F_Text_CharlieDefeat
	msgbox AbandonedShip_Corridors_1F_Text_CharliePostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_1F_Text_CharlieIntro:
	.string "What's so funny about having my inner\n"
	.string "tube aboard the ship?$"

AbandonedShip_Corridors_1F_Text_CharlieDefeat:
	.string "Whoa, you overwhelmed me!$"

AbandonedShip_Corridors_1F_Text_CharliePostBattle:
	.string "It's not easy throwing POKé BALLS\n"
	.string "while hanging on to an inner tube!$"

AbandonedShip_Corridors_1F_Text_IsntItFunHere:
	.string "Isn't it fun here?\n"
	.string "I get excited just being here!$"

@ --- BOFA new areas ---
AbandonedShip_Corridors_1F_EventScript_ShipMagma2::
	trainerbattle_single TRAINER_GRUNT_SHIP_MAGMA_2, AbandonedShip_Corridors_1F_Text_ShipMagma2Intro, AbandonedShip_Corridors_1F_Text_ShipMagma2Defeat
	msgbox AbandonedShip_Corridors_1F_Text_ShipMagma2Post, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_1F_EventScript_ShipHexManiac::
	trainerbattle_single TRAINER_SHIP_HEX_MANIAC, AbandonedShip_Corridors_1F_Text_ShipHexManiacIntro, AbandonedShip_Corridors_1F_Text_ShipHexManiacDefeat
	msgbox AbandonedShip_Corridors_1F_Text_ShipHexManiacPost, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_1F_Text_ShipMagma2Intro:
	.string "This deck creaks every time\n"
	.string "someone moves. I heard you a mile\l"
	.string "away!$"

AbandonedShip_Corridors_1F_Text_ShipMagma2Defeat:
	.string "I should've stayed quiet…$"

AbandonedShip_Corridors_1F_Text_ShipMagma2Post:
	.string "TEAM AQUA is sneaking around in\n"
	.string "here, too. They want our cells!$"

AbandonedShip_Corridors_1F_Text_ShipHexManiacIntro:
	.string "The crew of the S.S. CACTUS never\n"
	.string "left…\p"
	.string "Would you like to join them?$"

AbandonedShip_Corridors_1F_Text_ShipHexManiacDefeat:
	.string "They like you… How sad…$"

AbandonedShip_Corridors_1F_Text_ShipHexManiacPost:
	.string "They whisper to me at night. They\n"
	.string "want the red hoods gone.$"
