HoneywindMeadow_Greenhouse_MapScripts::
	.byte 0

HoneywindMeadow_Greenhouse_EventScript_Melissa::
	lock
	faceplayer
	goto_if_defeated TRAINER_HONEY_AROMA_LADY, HoneywindMeadow_Greenhouse_EventScript_MelissaBeaten
	playbgm MUS_ENCOUNTER_FEMALE, FALSE
	msgbox HoneywindMeadow_Greenhouse_Text_MelissaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HONEY_AROMA_LADY, HoneywindMeadow_Greenhouse_Text_MelissaDefeat
	fadedefaultbgm
HoneywindMeadow_Greenhouse_EventScript_MelissaBeaten::
	msgbox HoneywindMeadow_Greenhouse_Text_MelissaPost, MSGBOX_DEFAULT
	setflag FLAG_HIDE_ROUTE_117_GATEKEEPER
	release
	end

HoneywindMeadow_Greenhouse_EventScript_Butterfree::
	lock
	faceplayer
	msgbox HoneywindMeadow_Greenhouse_Text_Butterfree, MSGBOX_DEFAULT
	release
	end

HoneywindMeadow_Greenhouse_Text_MelissaIntro:
	.string "MELISSA: Those red hoods are gone?\n"
	.string "Oh, bless you!\p"
	.string "They smoked out my VESPIQUEN's\n"
	.string "hive and tried to steal the gate\l"
	.string "key.\p"
	.string "I lock the road to VERDANTURF when\n"
	.string "I see trouble coming, and I see a\l"
	.string "lot of it lately.\p"
	.string "I'll open it for you. But first,\n"
	.string "show my flowers that you can look\l"
	.string "after yourself!$"

HoneywindMeadow_Greenhouse_Text_MelissaDefeat:
	.string "My, my! You're in full bloom!$"

HoneywindMeadow_Greenhouse_Text_MelissaPost:
	.string "MELISSA: That was lovely! I've\n"
	.string "asked the gatekeeper on ROUTE 117\l"
	.string "to let you through.\p"
	.string "If you see any smoke over there,\n"
	.string "please put it out.$"

HoneywindMeadow_Greenhouse_Text_Butterfree:
	.string "BUTTERFREE: Freeh!$"
