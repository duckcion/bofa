.set LOCALID_MOSSDEEP_CITY_HOUSE1_CELESTE_GUARD, 3

MossdeepCity_House1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_House1_OnTransition
	.byte 0

@ BOFA: the guard stands in front of the stairs unless the optional boss can be fought
MossdeepCity_House1_OnTransition:
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, GetOptionalBossState
	call_if_eq VAR_RESULT, 1, MossdeepCity_House1_EventScript_CelesteGuardAside
	end

MossdeepCity_House1_EventScript_CelesteGuardAside::
	setobjectxyperm LOCALID_MOSSDEEP_CITY_HOUSE1_CELESTE_GUARD, 2, 2
	setobjectmovementtype LOCALID_MOSSDEEP_CITY_HOUSE1_CELESTE_GUARD, MOVEMENT_TYPE_FACE_RIGHT
	return

MossdeepCity_House1_EventScript_BlackBelt::
	lock
	faceplayer
	bufferleadmonspeciesname STR_VAR_1
	msgbox MossdeepCity_House1_Text_HmmYourPokemon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetPokeblockNameByMonNature
	goto_if_eq VAR_RESULT, 0, MossdeepCity_House1_EventScript_NeutralNature
	msgbox MossdeepCity_House1_Text_ItLikesXPokeblocks, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House1_EventScript_NeutralNature::
	msgbox MossdeepCity_House1_Text_DoesntLikeOrDislikePokeblocks, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House1_EventScript_Woman::
	msgbox MossdeepCity_House1_Text_HusbandCanTellPokeblockMonLikes, MSGBOX_NPC
	end

MossdeepCity_House1_Text_HmmYourPokemon:
	.string "Hmm!\n"
	.string "Your {STR_VAR_1}…$"

MossdeepCity_House1_Text_ItLikesXPokeblocks:
	.string "It likes {STR_VAR_1}S,\n"
	.string "doesn't it?\p"
	.string "No, I'm positive of it! It definitely\n"
	.string "likes {STR_VAR_1}S!$"

MossdeepCity_House1_Text_DoesntLikeOrDislikePokeblocks:
	.string "It doesn't appear to like or dislike\n"
	.string "any {POKEBLOCK}S.$"

MossdeepCity_House1_Text_HusbandCanTellPokeblockMonLikes:
	.string "My husband can tell what kind of\n"
	.string "{POKEBLOCK}S a POKéMON likes at a glance.$"

MossdeepCity_House1_EventScript_CelesteGuard::
	lock
	faceplayer
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, GetOptionalBossState
	goto_if_eq VAR_RESULT, 1, MossdeepCity_House1_EventScript_CelesteGuardOpen
	goto_if_eq VAR_RESULT, 2, MossdeepCity_House1_EventScript_CelesteGuardGone
	msgbox MossdeepCity_House1_Text_CelesteNotYet, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House1_EventScript_CelesteGuardOpen::
	msgbox MossdeepCity_House1_Text_CelesteOpen, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House1_EventScript_CelesteGuardGone::
	msgbox MossdeepCity_House1_Text_CelesteGone, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House1_Text_CelesteNotYet:
	.string "The observatory is closed. Celeste\n"
	.string "is reading the stars and can't be\l"
	.string "disturbed.\p"
	.string "They say a visitor will come once\n"
	.string "the HIDEOUT has gone quiet and only\l"
	.string "the gym remains.$"

MossdeepCity_House1_Text_CelesteOpen:
	.string "Celeste told me your name before\n"
	.string "you walked in. Please, go upstairs.\p"
	.string "The stars only line up until you\n"
	.string "win TATE and LIZA's badge.$"

MossdeepCity_House1_Text_CelesteGone:
	.string "The stars moved on, and so did\n"
	.string "Celeste. The observatory is dark\l"
	.string "now.$"
