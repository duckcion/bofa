.set LOCALID_NEWMAUVILLE_INSIDE_TABITHA, 19
NewMauville_Inside_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, NewMauville_Inside_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, NewMauville_Inside_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, NewMauville_Inside_OnLoad
	.byte 0

NewMauville_Inside_OnResume:
	call_if_eq VAR_TEMP_1, 1, NewMauville_Inside_EventScript_SetBarrierStateBlueButton
	call_if_eq VAR_TEMP_2, 1, NewMauville_Inside_EventScript_SetBarrierStateGreenButton
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, NewMauville_Inside_EventScript_TryRemoveVoltorb
	end

NewMauville_Inside_EventScript_TryRemoveVoltorb::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

NewMauville_Inside_OnTransition:
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 0
	call_if_unset FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb1
	call_if_unset FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb2
	call_if_unset FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb3
	end

NewMauville_Inside_EventScript_ShowVoltorb1::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_1
	return

NewMauville_Inside_EventScript_ShowVoltorb2::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_2
	return

NewMauville_Inside_EventScript_ShowVoltorb3::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_3
	return

NewMauville_Inside_OnLoad:
	call_if_eq VAR_NEW_MAUVILLE_STATE, 2, NewMauville_Inside_EventScript_SetGeneratorOffMetatiles
	end

NewMauville_Inside_EventScript_BlueButton::
	lockall
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_2, 0
	playse SE_PIN
	call NewMauville_Inside_EventScript_SetBarrierStateBlueButton
	special DrawWholeMapView
	releaseall
	end

NewMauville_Inside_EventScript_GreenButton::
	lockall
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 1
	playse SE_PIN
	call NewMauville_Inside_EventScript_SetBarrierStateGreenButton
	special DrawWholeMapView
	releaseall
	end

NewMauville_Inside_EventScript_SetBarrierStateBlueButton::
	setmetatile 23, 34, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 23, 35, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 23, 36, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 23, 37, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 16, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 17, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 18, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 19, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 0, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 1, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 2, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 3, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 37, 33, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 37, 34, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 37, 35, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 37, 36, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 28, 22, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 28, 23, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 28, 24, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 28, 25, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 10, 24, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 10, 25, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 10, 26, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 10, 27, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 21, 5, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 6, 11, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 13, 10, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 16, 22, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 4, 26, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 30, 38, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 2, 11, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 17, 10, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 25, 18, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 18, 36, METATILE_BikeShop_Button_Green, FALSE
	return

NewMauville_Inside_EventScript_SetBarrierStateGreenButton::
	setmetatile 23, 34, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 23, 35, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 23, 36, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 23, 37, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 10, 16, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 10, 17, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 10, 18, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 10, 19, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 10, 0, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 10, 1, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 10, 2, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 10, 3, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 37, 33, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 37, 34, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 37, 35, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 37, 36, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 28, 22, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 28, 23, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 28, 24, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 28, 25, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 24, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 25, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 26, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 27, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 21, 5, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 2, 11, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 17, 10, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 25, 18, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 18, 36, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 6, 11, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 13, 10, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 16, 22, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 4, 26, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 30, 38, METATILE_BikeShop_Button_Blue, FALSE
	return

NewMauville_Inside_EventScript_RedButton::
	lockall
	msgbox NewMauville_Inside_Text_SteppedOnSwitchGeneratorStopped, MSGBOX_DEFAULT
	call NewMauville_Inside_EventScript_SetGeneratorOffMetatiles
	setvar VAR_NEW_MAUVILLE_STATE, 2
	releaseall
	end

NewMauville_Inside_EventScript_SetGeneratorOffMetatiles::
	setmetatile 33, 6, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 32, 2, METATILE_BikeShop_Generator_Off_Tile0, TRUE
	setmetatile 33, 2, METATILE_BikeShop_Generator_Off_Tile1, TRUE
	setmetatile 34, 2, METATILE_BikeShop_Generator_Off_Tile2, TRUE
	setmetatile 35, 2, METATILE_BikeShop_Generator_Off_Tile3, TRUE
	setmetatile 32, 3, METATILE_BikeShop_Generator_Off_Tile4, TRUE
	setmetatile 33, 3, METATILE_BikeShop_Generator_Off_Tile5, TRUE
	setmetatile 34, 3, METATILE_BikeShop_Generator_Off_Tile6, TRUE
	setmetatile 35, 3, METATILE_BikeShop_Generator_Off_Tile7, TRUE
	special DrawWholeMapView
	return

NewMauville_Inside_EventScript_Generator::
	lockall
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, NewMauville_Inside_EventScript_GeneratorOff
	msgbox NewMauville_Inside_Text_GeneratorRadiatingHeat, MSGBOX_DEFAULT
	releaseall
	end

NewMauville_Inside_EventScript_GeneratorOff::
	msgbox NewMauville_Inside_Text_GeneratorQuietedDown, MSGBOX_DEFAULT
	releaseall
	end

NewMauville_Inside_EventScript_Voltorb1::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb1
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb1
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb1
	setflag FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb1::
	setflag FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_EventScript_Voltorb2::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb2
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb2
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb2
	setflag FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb2::
	setflag FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_EventScript_Voltorb3::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb3
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb3
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb3
	setflag FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb3::
	setflag FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_Text_GeneratorRadiatingHeat:
	.string "The generator is radiating heat that\n"
	.string "can be felt even at a distance.\p"
	.string "It looks like it should be turned off\n"
	.string "as soon as possible.$"

NewMauville_Inside_Text_GeneratorQuietedDown:
	.string "The generator quieted down.$"

NewMauville_Inside_Text_SteppedOnSwitchGeneratorStopped:
	.string "{PLAYER} stepped on the switch.\p"
	.string "Click…\p"
	.string "… … … … … … … …\n"
	.string "… … … … … … … …\p"
	.string "The generator appears to have\n"
	.string "stopped…$"

@ --- BOFA new areas ---
NewMauville_Inside_EventScript_NewMauville1::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_1, NewMauville_Inside_Text_NewMauville1Intro, NewMauville_Inside_Text_NewMauville1Defeat
	msgbox NewMauville_Inside_Text_NewMauville1Post, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauville2::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_2, NewMauville_Inside_Text_NewMauville2Intro, NewMauville_Inside_Text_NewMauville2Defeat
	msgbox NewMauville_Inside_Text_NewMauville2Post, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauvilleGuitarist::
	trainerbattle_single TRAINER_NEW_MAUVILLE_GUITARIST, NewMauville_Inside_Text_NewMauvilleGuitaristIntro, NewMauville_Inside_Text_NewMauvilleGuitaristDefeat
	msgbox NewMauville_Inside_Text_NewMauvilleGuitaristPost, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauville3::
	trainerbattle_double TRAINER_GRUNT_NEW_MAUVILLE_3, NewMauville_Inside_Text_NewMauville3Intro, NewMauville_Inside_Text_NewMauville3Defeat, NewMauville_Inside_Text_NewMauville3NotEnough
	msgbox NewMauville_Inside_Text_NewMauville3Post, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauville4::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_4, NewMauville_Inside_Text_NewMauville4Intro, NewMauville_Inside_Text_NewMauville4Defeat
	msgbox NewMauville_Inside_Text_NewMauville4Post, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauvilleManiac::
	trainerbattle_single TRAINER_NEW_MAUVILLE_MANIAC, NewMauville_Inside_Text_NewMauvilleManiacIntro, NewMauville_Inside_Text_NewMauvilleManiacDefeat
	msgbox NewMauville_Inside_Text_NewMauvilleManiacPost, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauville5::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_5, NewMauville_Inside_Text_NewMauville5Intro, NewMauville_Inside_Text_NewMauville5Defeat
	msgbox NewMauville_Inside_Text_NewMauville5Post, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauville6::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_6, NewMauville_Inside_Text_NewMauville6Intro, NewMauville_Inside_Text_NewMauville6Defeat
	msgbox NewMauville_Inside_Text_NewMauville6Post, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_NewMauville7::
	trainerbattle_single TRAINER_GRUNT_NEW_MAUVILLE_7, NewMauville_Inside_Text_NewMauville7Intro, NewMauville_Inside_Text_NewMauville7Defeat
	msgbox NewMauville_Inside_Text_NewMauville7Post, MSGBOX_AUTOCLOSE
	end

NewMauville_Inside_EventScript_Tabitha::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox NewMauville_Inside_Text_TabithaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_TABITHA_NEW_MAUVILLE, NewMauville_Inside_Text_TabithaDefeat
	msgbox NewMauville_Inside_Text_TabithaPost, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_NEWMAUVILLE_INSIDE_TABITHA
	setflag FLAG_HIDE_NEW_MAUVILLE_TABITHA
	setflag FLAG_HIDE_ABANDONED_SHIP_BLOCKERS
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	release
	end

NewMauville_Inside_Text_NewMauville1Intro:
	.string "Who let you in? WATTSON was\n"
	.string "supposed to be asleep on the job!$"

NewMauville_Inside_Text_NewMauville1Defeat:
	.string "Power failure!$"

NewMauville_Inside_Text_NewMauville1Post:
	.string "We're filling power cells for\n"
	.string "something big. That's all you get.$"

NewMauville_Inside_Text_NewMauville2Intro:
	.string "See these barriers? They're meant\n"
	.string "to keep brats like you out!$"

NewMauville_Inside_Text_NewMauville2Defeat:
	.string "You just walked around them?!$"

NewMauville_Inside_Text_NewMauville2Post:
	.string "The buttons, huh… I told them we\n"
	.string "should have guarded the buttons.$"

NewMauville_Inside_Text_NewMauvilleGuitaristIntro:
	.string "I snuck in here to plug in my amp.\n"
	.string "The sound in this place is unreal!$"

NewMauville_Inside_Text_NewMauvilleGuitaristDefeat:
	.string "Unplugged!$"

NewMauville_Inside_Text_NewMauvilleGuitaristPost:
	.string "Those MAGMA guys keep cutting my\n"
	.string "power. Kick them out for me!$"

NewMauville_Inside_Text_NewMauville3Intro:
	.string "Hold it! I guard this hall with\n"
	.string "two POKéMON at once!$"

NewMauville_Inside_Text_NewMauville3Defeat:
	.string "Both of them?!$"

NewMauville_Inside_Text_NewMauville3Post:
	.string "TABITHA is going to dock my pay\n"
	.string "for this.$"

NewMauville_Inside_Text_NewMauville3NotEnough:
	.string "Come back with two POKéMON that\n"
	.string "can fight. I don't do warm-ups.$"

NewMauville_Inside_Text_NewMauville4Intro:
	.string "The deeper you go, the hotter it\n"
	.string "gets. TEAM MAGMA loves it!$"

NewMauville_Inside_Text_NewMauville4Defeat:
	.string "I'm burned out!$"

NewMauville_Inside_Text_NewMauville4Post:
	.string "Halfway there, kid. Your team\n"
	.string "looks tired, though.$"

NewMauville_Inside_Text_NewMauvilleManiacIntro:
	.string "The power plant POKéMON! It's\n"
	.string "here! I saw its wings!\p"
	.string "You can't have it!$"

NewMauville_Inside_Text_NewMauvilleManiacDefeat:
	.string "My once in a lifetime sighting!$"

NewMauville_Inside_Text_NewMauvilleManiacPost:
	.string "It landed right on the generator.\n"
	.string "Then that MAGMA ADMIN threw a BALL\l"
	.string "at it…$"

NewMauville_Inside_Text_NewMauville5Intro:
	.string "Shh! I'm carrying power cells! Do\n"
	.string "you know what happens if I drop\l"
	.string "one?$"

NewMauville_Inside_Text_NewMauville5Defeat:
	.string "I dropped one!$"

NewMauville_Inside_Text_NewMauville5Post:
	.string "It's fine. We're all fine.\n"
	.string "Probably.$"

NewMauville_Inside_Text_NewMauville6Intro:
	.string "The ABANDONED SHIP crew is waiting\n"
	.string "for these cells. You won't slow us\l"
	.string "down!$"

NewMauville_Inside_Text_NewMauville6Defeat:
	.string "Slowed down…$"

NewMauville_Inside_Text_NewMauville6Post:
	.string "Oops. Forget I said anything about\n"
	.string "a ship.$"

NewMauville_Inside_Text_NewMauville7Intro:
	.string "Last guard before the generator!\n"
	.string "I've been waiting all day for\l"
	.string "this!$"

NewMauville_Inside_Text_NewMauville7Defeat:
	.string "All day, for that?$"

NewMauville_Inside_Text_NewMauville7Post:
	.string "ADMIN TABITHA! They're coming!$"

NewMauville_Inside_Text_TabithaIntro:
	.string "TABITHA: Hehehe! You again! You're\n"
	.string "too late, brat.\p"
	.string "The power cells are charged and\n"
	.string "already on their way to the\l"
	.string "ABANDONED SHIP!\p"
	.string "And look what came to feed on the\n"
	.string "generator. ZAPDOS! It's mine now!$"

NewMauville_Inside_Text_TabithaDefeat:
	.string "Not even with ZAPDOS?!$"

NewMauville_Inside_Text_TabithaPost:
	.string "TABITHA: Grr! Fine! Keep your\n"
	.string "generator!\p"
	.string "COURTNEY has the cells aboard the\n"
	.string "ABANDONED SHIP on ROUTE 108.\l"
	.string "You'll never find her in that\l"
	.string "wreck!$"
