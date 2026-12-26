HollowbrookCemetery_Crypt_MapScripts::
	.byte 0

HollowbrookCemetery_Crypt_EventScript_HexManiac2::
	trainerbattle_single TRAINER_CEMETERY_HEX_MANIAC_2, HollowbrookCemetery_Crypt_Text_HexManiac2Intro, HollowbrookCemetery_Crypt_Text_HexManiac2Defeat
	msgbox HollowbrookCemetery_Crypt_Text_HexManiac2Post, MSGBOX_AUTOCLOSE
	end

HollowbrookCemetery_Crypt_EventScript_Spiritomb::
	lock
	faceplayer
	msgbox HollowbrookCemetery_Crypt_Text_Spiritomb, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SPIRITOMB, 78
	waitse
	playmoncry SPECIES_SPIRITOMB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setflag FLAG_HIDE_CEMETERY_SPIRITOMB
	goto Common_EventScript_RemoveStaticPokemon
	end

HollowbrookCemetery_Crypt_Text_HexManiac2Intro:
	.string "I am the last keeper of\n"
	.string "HOLLOWBROOK.\p"
	.string "No one touches the KEYSTONE!$"

HollowbrookCemetery_Crypt_Text_HexManiac2Defeat:
	.string "So it chose you…$"

HollowbrookCemetery_Crypt_Text_HexManiac2Post:
	.string "It drove the whole town away with\n"
	.string "its laughter. If you can take it,\l"
	.string "take it far from here.$"

HollowbrookCemetery_Crypt_Text_Spiritomb:
	.string "The KEYSTONE is cracked. One\n"
	.string "hundred and eight voices laugh at\l"
	.string "once!$"
