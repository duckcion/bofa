AbandonedShip_Corridors_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AbandonedShip_Corridors_B1F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, AbandonedShip_Corridors_B1F_OnLoad
	.byte 0

AbandonedShip_Corridors_B1F_OnResume:
	setdivewarp MAP_ABANDONED_SHIP_UNDERWATER1, 5, 4
	end

AbandonedShip_Corridors_B1F_OnLoad:
	call_if_unset FLAG_USED_STORAGE_KEY, AbandonedShip_Corridors_B1F_EventScript_LockStorageRoom
	call_if_set FLAG_USED_STORAGE_KEY, AbandonedShip_Corridors_B1F_EventScript_UnlockStorageRoom
	end

AbandonedShip_Corridors_B1F_EventScript_LockStorageRoom::
	setmetatile 11, 4, METATILE_InsideShip_IntactDoor_Bottom_Locked, TRUE
	return

AbandonedShip_Corridors_B1F_EventScript_UnlockStorageRoom::
	setmetatile 11, 4, METATILE_InsideShip_IntactDoor_Bottom_Unlocked, TRUE
	return

AbandonedShip_Corridors_B1F_EventScript_TuberM::
	msgbox AbandonedShip_Corridors_B1F_Text_YayItsAShip, MSGBOX_NPC
	end

AbandonedShip_Corridors_B1F_EventScript_StorageRoomDoor::
	lockall
	goto_if_set FLAG_USED_STORAGE_KEY, AbandonedShip_Corridors_B1F_EventScript_DoorIsUnlocked
	checkitem ITEM_STORAGE_KEY
	goto_if_eq VAR_RESULT, FALSE, AbandonedShip_Corridors_B1F_EventScript_DoorIsLocked
	msgbox AbandonedShip_Corridors_B1F_Text_InsertedStorageKey, MSGBOX_DEFAULT
	playse SE_PIN
	removeitem ITEM_STORAGE_KEY
	setflag FLAG_USED_STORAGE_KEY
	call AbandonedShip_Corridors_B1F_EventScript_UnlockStorageRoom
	special DrawWholeMapView
	releaseall
	end

AbandonedShip_Corridors_B1F_EventScript_DoorIsLocked::
	msgbox AbandonedShip_Corridors_B1F_Text_DoorIsLocked, MSGBOX_DEFAULT
	releaseall
	end

AbandonedShip_Corridors_B1F_EventScript_DoorIsUnlocked::
	msgbox AbandonedShip_Text_TheDoorIsOpen, MSGBOX_DEFAULT
	releaseall
	end

AbandonedShip_Corridors_B1F_EventScript_Duncan::
	trainerbattle_single TRAINER_DUNCAN, AbandonedShip_Corridors_B1F_Text_DuncanIntro, AbandonedShip_Corridors_B1F_Text_DuncanDefeat
	msgbox AbandonedShip_Corridors_B1F_Text_DuncanPostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_B1F_Text_DuncanIntro:
	.string "When we go out to sea, we SAILORS\n"
	.string "always bring our POKéMON.\l"
	.string "How about a quick battle?$"

AbandonedShip_Corridors_B1F_Text_DuncanDefeat:
	.string "Whoops, I'm sunk!$"

AbandonedShip_Corridors_B1F_Text_DuncanPostBattle:
	.string "The ship's bottom has sunk into the\n"
	.string "depths.\p"
	.string "If a POKéMON knew how to go underwater,\n"
	.string "we might make some progress…$"

AbandonedShip_Corridors_B1F_Text_YayItsAShip:
	.string "Yay!\n"
	.string "It's a ship!$"

AbandonedShip_Corridors_B1F_Text_DoorIsLocked:
	.string "The door is locked.\p"
	.string "“STORAGE” is painted on the door.$"

AbandonedShip_Corridors_B1F_Text_InsertedStorageKey:
	.string "{PLAYER} inserted and turned the\n"
	.string "STORAGE KEY.\p"
	.string "The inserted KEY stuck fast,\n"
	.string "but the door opened.$"

AbandonedShip_Text_TheDoorIsOpen:
	.string "The door is open.$"

@ --- BOFA new areas ---
AbandonedShip_Corridors_B1F_EventScript_ShipAqua2::
	trainerbattle_single TRAINER_GRUNT_SHIP_AQUA_2, AbandonedShip_Corridors_B1F_Text_ShipAqua2Intro, AbandonedShip_Corridors_B1F_Text_ShipAqua2Defeat
	msgbox AbandonedShip_Corridors_B1F_Text_ShipAqua2Post, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_B1F_EventScript_ShipSailor::
	trainerbattle_single TRAINER_SHIP_SAILOR, AbandonedShip_Corridors_B1F_Text_ShipSailorIntro, AbandonedShip_Corridors_B1F_Text_ShipSailorDefeat
	msgbox AbandonedShip_Corridors_B1F_Text_ShipSailorPost, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_B1F_EventScript_ShipMagma3::
	trainerbattle_single TRAINER_GRUNT_SHIP_MAGMA_3, AbandonedShip_Corridors_B1F_Text_ShipMagma3Intro, AbandonedShip_Corridors_B1F_Text_ShipMagma3Defeat
	msgbox AbandonedShip_Corridors_B1F_Text_ShipMagma3Post, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_B1F_Text_ShipAqua2Intro:
	.string "I've been trying to pick this\n"
	.string "storage lock for an hour!\p"
	.string "Do you have the key? No? Then\n"
	.string "scram!$"

AbandonedShip_Corridors_B1F_Text_ShipAqua2Defeat:
	.string "My lucky streak is sunk!$"

AbandonedShip_Corridors_B1F_Text_ShipAqua2Post:
	.string "If you find that STORAGE KEY, we\n"
	.string "never met.$"

AbandonedShip_Corridors_B1F_Text_ShipSailorIntro:
	.string "I came aboard to salvage this\n"
	.string "ship, not to run from hooded\l"
	.string "weirdos!\p"
	.string "Show me you're not one of them!$"

AbandonedShip_Corridors_B1F_Text_ShipSailorDefeat:
	.string "Aye, you're all right!$"

AbandonedShip_Corridors_B1F_Text_ShipSailorPost:
	.string "The captain's office is up on\n"
	.string "deck, on the far side. That's\l"
	.string "where they keep the keys.$"

AbandonedShip_Corridors_B1F_Text_ShipMagma3Intro:
	.string "Rats, ghosts and AQUA goons. And\n"
	.string "now you!$"

AbandonedShip_Corridors_B1F_Text_ShipMagma3Defeat:
	.string "This ship is cursed!$"

AbandonedShip_Corridors_B1F_Text_ShipMagma3Post:
	.string "I want to go back to the volcano…$"

AbandonedShip_Corridors_B1F_EventScript_ShipAqua1::
	trainerbattle_single TRAINER_GRUNT_SHIP_AQUA_1, AbandonedShip_Corridors_B1F_Text_ShipAqua1Intro, AbandonedShip_Corridors_B1F_Text_ShipAqua1Defeat
	msgbox AbandonedShip_Corridors_B1F_Text_ShipAqua1Post, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_B1F_Text_ShipAqua1Intro:
	.string "MAGMA brought stolen power out\n"
	.string "here on the open sea. That's our\l"
	.string "turf!\p"
	.string "You're in the way, too!$"

AbandonedShip_Corridors_B1F_Text_ShipAqua1Defeat:
	.string "Blub…$"

AbandonedShip_Corridors_B1F_Text_ShipAqua1Post:
	.string "ARCHIE needs that power for a\n"
	.string "certain submarine.$"
