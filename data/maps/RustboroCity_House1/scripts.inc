.set LOCALID_RUSTBORO_CITY_HOUSE1_DORIAN_GUARD, 3

RustboroCity_House1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_House1_OnTransition
	.byte 0

@ BOFA: the guard stands in front of the stairs unless the optional boss can be fought
RustboroCity_House1_OnTransition:
	setvar VAR_0x8004, 2
	specialvar VAR_RESULT, GetOptionalBossState
	call_if_eq VAR_RESULT, 1, RustboroCity_House1_EventScript_DorianGuardAside
	end

RustboroCity_House1_EventScript_DorianGuardAside::
	setobjectxyperm LOCALID_RUSTBORO_CITY_HOUSE1_DORIAN_GUARD, 5, 2
	setobjectmovementtype LOCALID_RUSTBORO_CITY_HOUSE1_DORIAN_GUARD, MOVEMENT_TYPE_FACE_LEFT
	return

RustboroCity_House1_EventScript_Trader::
	msgbox RustboroCity_House1_Text_AnyPokemonCanBeCute, MSGBOX_NPC
	end

RustboroCity_House1_EventScript_Hiker::
	msgbox RustboroCity_House1_Text_AllSortsOfPlaces, MSGBOX_NPC
	end

RustboroCity_House1_Text_AnyPokemonCanBeCute:
	.string "Any POKéMON can be cute if you raise\n"
	.string "it with care and kindness.$"

RustboroCity_House1_Text_AllSortsOfPlaces:
	.string "In all sorts of places, there are all\n"
	.string "sorts of POKéMON and people.\p"
	.string "I find that fascinating, so I go to all\n"
	.string "sorts of places.$"

RustboroCity_House1_EventScript_ResistBerries::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_RUSTBORO_RESIST_BERRIES, RustboroCity_House1_EventScript_ResistBerriesDone
	msgbox RustboroCity_House1_Text_ResistBerriesIntro, MSGBOX_DEFAULT
	checkitemspace ITEM_OCCA_BERRY, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_OCCA_BERRY
	giveitem ITEM_PASSHO_BERRY
	giveitem ITEM_RINDO_BERRY
	setflag FLAG_RECEIVED_RUSTBORO_RESIST_BERRIES
	msgbox RustboroCity_House1_Text_ResistBerriesAfter, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_ResistBerriesDone::
	msgbox RustboroCity_House1_Text_ResistBerriesAfter, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_Text_ResistBerriesIntro:
	.string "Heading to the GYM? My hike took me\n"
	.string "past some rare berry bushes.\p"
	.string "A POKéMON holding one takes less\n"
	.string "damage from a super-effective hit.\p"
	.string "One each for FIRE, WATER and GRASS.\n"
	.string "Use them wisely!$"

RustboroCity_House1_Text_ResistBerriesAfter:
	.string "They only work once, so save them\n"
	.string "for the battle that matters.$"

RustboroCity_House1_EventScript_DorianGuard::
	lock
	faceplayer
	setvar VAR_0x8004, 2
	specialvar VAR_RESULT, GetOptionalBossState
	goto_if_eq VAR_RESULT, 1, RustboroCity_House1_EventScript_DorianGuardOpen
	goto_if_eq VAR_RESULT, 2, RustboroCity_House1_EventScript_DorianGuardGone
	msgbox RustboroCity_House1_Text_DorianNotYet, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_DorianGuardOpen::
	msgbox RustboroCity_House1_Text_DorianOpen, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_DorianGuardGone::
	msgbox RustboroCity_House1_Text_DorianGone, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_Text_DorianNotYet:
	.string "Shh! Dorian is upstairs with the\n"
	.string "fossils and sees no one yet.\p"
	.string "Finish your business around town\n"
	.string "first. Dorian only bothers with\l"
	.string "trainers who are ready for ROXANNE.$"

RustboroCity_House1_Text_DorianOpen:
	.string "You're ready for ROXANNE, aren't\n"
	.string "you? Then Dorian will want to meet\l"
	.string "you. Go on up!\p"
	.string "Dorian packs up the moment you win\n"
	.string "that badge, so don't wait.$"

RustboroCity_House1_Text_DorianGone:
	.string "Dorian heard you beat ROXANNE,\n"
	.string "packed up every fossil and left\l"
	.string "town. There's nothing up there now.$"
