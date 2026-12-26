.set LOCALID_ABANDONEDSHIP_ROOM_B1F_COURTNEY, 2
AbandonedShip_Room_B1F_MapScripts::
	.byte 0

@ --- BOFA new areas ---
AbandonedShip_Room_B1F_EventScript_Courtney::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox AbandonedShip_Room_B1F_Text_CourtneyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_COURTNEY_SHIP, AbandonedShip_Room_B1F_Text_CourtneyDefeat
	msgbox AbandonedShip_Room_B1F_Text_CourtneyPost, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ABANDONEDSHIP_ROOM_B1F_COURTNEY
	setflag FLAG_HIDE_ABANDONED_SHIP_COURTNEY
	setflag FLAG_HIDE_ROUTE_118_GUARDS
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	release
	end

AbandonedShip_Room_B1F_Text_CourtneyIntro:
	.string "COURTNEY: {PLAYER}. You followed\n"
	.string "the current all the way here.\p"
	.string "I have thought about our battle in\n"
	.string "the tunnel four hundred and twelve\l"
	.string "times.\p"
	.string "My team is different now. VICTINI\n"
	.string "brings victory. Let us test that.$"

AbandonedShip_Room_B1F_Text_CourtneyDefeat:
	.string "…Hypothesis rejected.$"

AbandonedShip_Room_B1F_Text_CourtneyPost:
	.string "COURTNEY: Keep the power cells. We\n"
	.string "learned what we needed.\p"
	.string "MAUVILLE will have its full power\n"
	.string "back. I expect they will open\l"
	.string "ROUTE 118 again.\p"
	.string "MAXIE is moving on MT. PYRE soon.\n"
	.string "Get stronger, {PLAYER}. I want\l"
	.string "better data.$"
