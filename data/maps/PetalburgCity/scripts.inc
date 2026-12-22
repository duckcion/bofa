# 1 "data/maps/PetalburgCity/scripts.pory"

# 2 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_WALLY, 2
# 3 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_BOY, 3
# 4 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_WALLYS_DAD, 5
# 5 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_GYM_BOY, 8
# 6 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_SCOTT, 9
# 7 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_SPLIT1_RIVAL, 11
# 8 "data/maps/PetalburgCity/scripts.pory"

# 9 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_MapScripts::
# 10 "data/maps/PetalburgCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_OnTransition
# 11 "data/maps/PetalburgCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_OnFrame
# 12 "data/maps/PetalburgCity/scripts.pory"
	.byte 0
# 13 "data/maps/PetalburgCity/scripts.pory"

# 14 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_OnTransition:
# 15 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_VISITED_PETALBURG_CITY
# 16 "data/maps/PetalburgCity/scripts.pory"
	call Common_EventScript_SetupRivalGfxId
# 17 "data/maps/PetalburgCity/scripts.pory"
	call_if_set FLAG_ITEM_PETALBURG_COAST_EVERSTONE, PetalburgCity_EventScript_Split1GotEverstone
# 18 "data/maps/PetalburgCity/scripts.pory"
	call_if_ge VAR_SPLIT1_STATE, 3, PetalburgCity_EventScript_Split1HideGymBlocker
# 19 "data/maps/PetalburgCity/scripts.pory"
	call_if_lt VAR_SPLIT1_STATE, 3, PetalburgCity_EventScript_Split1HideRival
# 20 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_CITY_STATE, 0, PetalburgCity_EventScript_MoveGymBoyToWestEntrance
# 21 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_DisableMapNameAndMusic
# 22 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_DisableMapNameAndMusic
# 23 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_GYM_STATE, 8, PetalburgCity_EventScript_SetGymDoorsUnlocked
# 24 "data/maps/PetalburgCity/scripts.pory"
	end
# 25 "data/maps/PetalburgCity/scripts.pory"

# 26 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_MoveGymBoyToWestEntrance::
# 27 "data/maps/PetalburgCity/scripts.pory"
	setobjectxyperm LOCALID_GYM_BOY, 5, 11
# 28 "data/maps/PetalburgCity/scripts.pory"
	return
# 29 "data/maps/PetalburgCity/scripts.pory"

# 30 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_DisableMapNameAndMusic::
# 31 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_MAP_NAME_POPUP
# 32 "data/maps/PetalburgCity/scripts.pory"
	savebgm MUS_FOLLOW_ME
# 33 "data/maps/PetalburgCity/scripts.pory"
	return
# 34 "data/maps/PetalburgCity/scripts.pory"

# 35 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_SetGymDoorsUnlocked::
# 36 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_PETALBURG_GYM_STATE, 7
# 37 "data/maps/PetalburgCity/scripts.pory"
	return
# 38 "data/maps/PetalburgCity/scripts.pory"

# 39 "data/maps/PetalburgCity/scripts.pory"
@ ---------------------------------------------------------------- Split 1
# 40 "data/maps/PetalburgCity/scripts.pory"
@ VAR_SPLIT1_STATE: 0 start, 1 Norman asked for the Everstone (Route 104),
# 41 "data/maps/PetalburgCity/scripts.pory"
@ 2 has the Everstone, 3 beat the rival (Petalburg Coast, right after the Everstone).
# 42 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1GotEverstone::
# 43 "data/maps/PetalburgCity/scripts.pory"
	call_if_lt VAR_SPLIT1_STATE, 2, PetalburgCity_EventScript_Split1SetHasEverstone
# 44 "data/maps/PetalburgCity/scripts.pory"
	return
# 45 "data/maps/PetalburgCity/scripts.pory"

# 46 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1SetHasEverstone::
# 47 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SPLIT1_STATE, 2
# 48 "data/maps/PetalburgCity/scripts.pory"
	return
# 49 "data/maps/PetalburgCity/scripts.pory"

# 50 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1HideGymBlocker::
# 51 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_GYM_BLOCKER
# 52 "data/maps/PetalburgCity/scripts.pory"
	return
# 53 "data/maps/PetalburgCity/scripts.pory"

# 54 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1HideRival::
# 55 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 56 "data/maps/PetalburgCity/scripts.pory"
	return
# 57 "data/maps/PetalburgCity/scripts.pory"

# 58 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBlocker::
# 59 "data/maps/PetalburgCity/scripts.pory"
	lock
# 60 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 61 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_SPLIT1_STATE, 2, PetalburgCity_EventScript_GymBlockerRival
# 62 "data/maps/PetalburgCity/scripts.pory"
	goto_if_ge VAR_SPLIT1_STATE, 1, PetalburgCity_EventScript_GymBlockerQuest
# 63 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymBlockerNormanAway, MSGBOX_DEFAULT
# 64 "data/maps/PetalburgCity/scripts.pory"
	release
# 65 "data/maps/PetalburgCity/scripts.pory"
	end
# 66 "data/maps/PetalburgCity/scripts.pory"

# 67 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBlockerRival::
# 68 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymBlockerRival, MSGBOX_DEFAULT
# 69 "data/maps/PetalburgCity/scripts.pory"
	release
# 70 "data/maps/PetalburgCity/scripts.pory"
	end
# 71 "data/maps/PetalburgCity/scripts.pory"

# 72 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBlockerQuest::
# 73 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymBlockerFindEverstone, MSGBOX_DEFAULT
# 74 "data/maps/PetalburgCity/scripts.pory"
	release
# 75 "data/maps/PetalburgCity/scripts.pory"
	end
# 76 "data/maps/PetalburgCity/scripts.pory"

# 77 "data/maps/PetalburgCity/scripts.pory"
@ Unused since the rival moved to Petalburg Coast (its trigger was removed).
# 78 "data/maps/PetalburgCity/scripts.pory"
@ A loss leaves VAR_SPLIT1_STATE at 2, so the rival challenges again next time.
# 79 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1Rival::
# 80 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 81 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 82 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SPLIT1_RIVAL
# 83 "data/maps/PetalburgCity/scripts.pory"
	checkplayergender
# 84 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_RESULT, MALE, PetalburgCity_EventScript_Split1PlayMayMusic
# 85 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_RESULT, FEMALE, PetalburgCity_EventScript_Split1PlayBrendanMusic
# 86 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SPLIT1_RIVAL, PetalburgCity_Movement_Split1RivalApproach
# 87 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 88 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 89 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_Split1RivalChallenge, MSGBOX_DEFAULT
# 90 "data/maps/PetalburgCity/scripts.pory"
	checkplayergender
# 91 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, MALE, PetalburgCity_EventScript_Split1BattleMay
# 92 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1BattleBrendan
# 93 "data/maps/PetalburgCity/scripts.pory"
	end
# 94 "data/maps/PetalburgCity/scripts.pory"

# 95 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1PlayMayMusic::
# 96 "data/maps/PetalburgCity/scripts.pory"
	playbgm MUS_ENCOUNTER_MAY, TRUE
# 97 "data/maps/PetalburgCity/scripts.pory"
	return
# 98 "data/maps/PetalburgCity/scripts.pory"

# 99 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1PlayBrendanMusic::
# 100 "data/maps/PetalburgCity/scripts.pory"
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
# 101 "data/maps/PetalburgCity/scripts.pory"
	return
# 102 "data/maps/PetalburgCity/scripts.pory"

# 103 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BattleMay::
# 104 "data/maps/PetalburgCity/scripts.pory"
	switch VAR_STARTER_MON
# 105 "data/maps/PetalburgCity/scripts.pory"
	case 0, PetalburgCity_EventScript_Split1MayTreecko
# 106 "data/maps/PetalburgCity/scripts.pory"
	case 1, PetalburgCity_EventScript_Split1MayTorchic
# 107 "data/maps/PetalburgCity/scripts.pory"
	case 2, PetalburgCity_EventScript_Split1MayMudkip
# 108 "data/maps/PetalburgCity/scripts.pory"
	end
# 109 "data/maps/PetalburgCity/scripts.pory"

# 110 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BattleBrendan::
# 111 "data/maps/PetalburgCity/scripts.pory"
	switch VAR_STARTER_MON
# 112 "data/maps/PetalburgCity/scripts.pory"
	case 0, PetalburgCity_EventScript_Split1BrendanTreecko
# 113 "data/maps/PetalburgCity/scripts.pory"
	case 1, PetalburgCity_EventScript_Split1BrendanTorchic
# 114 "data/maps/PetalburgCity/scripts.pory"
	case 2, PetalburgCity_EventScript_Split1BrendanMudkip
# 115 "data/maps/PetalburgCity/scripts.pory"
	end
# 116 "data/maps/PetalburgCity/scripts.pory"

# 117 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1MayTreecko::
# 118 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_TREECKO, PetalburgCity_Text_Split1RivalDefeated
# 119 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 120 "data/maps/PetalburgCity/scripts.pory"
	end
# 121 "data/maps/PetalburgCity/scripts.pory"

# 122 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1MayTorchic::
# 123 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_TORCHIC, PetalburgCity_Text_Split1RivalDefeated
# 124 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 125 "data/maps/PetalburgCity/scripts.pory"
	end
# 126 "data/maps/PetalburgCity/scripts.pory"

# 127 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1MayMudkip::
# 128 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_MUDKIP, PetalburgCity_Text_Split1RivalDefeated
# 129 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 130 "data/maps/PetalburgCity/scripts.pory"
	end
# 131 "data/maps/PetalburgCity/scripts.pory"

# 132 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BrendanTreecko::
# 133 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_TREECKO, PetalburgCity_Text_Split1RivalDefeated
# 134 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 135 "data/maps/PetalburgCity/scripts.pory"
	end
# 136 "data/maps/PetalburgCity/scripts.pory"

# 137 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BrendanTorchic::
# 138 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_TORCHIC, PetalburgCity_Text_Split1RivalDefeated
# 139 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 140 "data/maps/PetalburgCity/scripts.pory"
	end
# 141 "data/maps/PetalburgCity/scripts.pory"

# 142 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BrendanMudkip::
# 143 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_MUDKIP, PetalburgCity_Text_Split1RivalDefeated
# 144 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 145 "data/maps/PetalburgCity/scripts.pory"
	end
# 146 "data/maps/PetalburgCity/scripts.pory"

# 147 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1RivalAfter::
# 148 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_Split1RivalAfter, MSGBOX_DEFAULT
# 149 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 150 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SPLIT1_RIVAL, PetalburgCity_Movement_Split1RivalLeave
# 151 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 152 "data/maps/PetalburgCity/scripts.pory"
	removeobject LOCALID_SPLIT1_RIVAL
# 153 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 154 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_DEFEATED_PETALBURG_RIVAL
# 155 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SPLIT1_STATE, 3
# 156 "data/maps/PetalburgCity/scripts.pory"
	savebgm MUS_DUMMY
# 157 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 158 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 159 "data/maps/PetalburgCity/scripts.pory"
	end
# 160 "data/maps/PetalburgCity/scripts.pory"

# 161 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_Split1RivalApproach:
# 162 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 163 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 164 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 165 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 166 "data/maps/PetalburgCity/scripts.pory"

# 167 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_Split1RivalLeave:
# 168 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 169 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 170 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 171 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 172 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 173 "data/maps/PetalburgCity/scripts.pory"

# 174 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymBlockerNormanAway:
# 175 "data/maps/PetalburgCity/scripts.pory"
	.string "Sorry, the GYM's closed right now.\p"
# 176 "data/maps/PetalburgCity/scripts.pory"
	.string "NORMAN went out to ROUTE 104, just\n"
# 177 "data/maps/PetalburgCity/scripts.pory"
	.string "west of town. Something about an\l"
# 178 "data/maps/PetalburgCity/scripts.pory"
	.string "EVERSTONE.\p"
# 179 "data/maps/PetalburgCity/scripts.pory"
	.string "If you want to battle him, you'll\n"
# 180 "data/maps/PetalburgCity/scripts.pory"
	.string "have to go find him there.$"
# 181 "data/maps/PetalburgCity/scripts.pory"

# 182 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymBlockerRival:
# 183 "data/maps/PetalburgCity/scripts.pory"
	.string "Your friend {RIVAL} is still waiting\n"
# 184 "data/maps/PetalburgCity/scripts.pory"
	.string "for you down on PETALBURG COAST.$"
# 185 "data/maps/PetalburgCity/scripts.pory"

# 186 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymBlockerFindEverstone:
# 187 "data/maps/PetalburgCity/scripts.pory"
	.string "NORMAN won't open the GYM until\n"
# 188 "data/maps/PetalburgCity/scripts.pory"
	.string "someone finds that EVERSTONE.\p"
# 189 "data/maps/PetalburgCity/scripts.pory"
	.string "Head south through TRAINER GROVE\n"
# 190 "data/maps/PetalburgCity/scripts.pory"
	.string "to PETALBURG COAST.$"
# 191 "data/maps/PetalburgCity/scripts.pory"

# 192 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_Split1RivalChallenge:
# 193 "data/maps/PetalburgCity/scripts.pory"
	.string "{RIVAL}: {PLAYER}{KUN}! There you are!\p"
# 194 "data/maps/PetalburgCity/scripts.pory"
	.string "You're about to take on the GYM?\n"
# 195 "data/maps/PetalburgCity/scripts.pory"
	.string "Not before you get past me!$"
# 196 "data/maps/PetalburgCity/scripts.pory"

# 197 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_Split1RivalDefeated:
# 198 "data/maps/PetalburgCity/scripts.pory"
	.string "Whoa… You're really strong now!$"
# 199 "data/maps/PetalburgCity/scripts.pory"

# 200 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_Split1RivalAfter:
# 201 "data/maps/PetalburgCity/scripts.pory"
	.string "{RIVAL}: Okay, you're ready.\n"
# 202 "data/maps/PetalburgCity/scripts.pory"
	.string "Go show the GYM LEADER what you've got!$"
# 203 "data/maps/PetalburgCity/scripts.pory"

# 204 "data/maps/PetalburgCity/scripts.pory"
@ Split 1: the first time the player walks into Petalburg from Route 102, Wally runs up with a Focus Sash.
# 205 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyFocusSash::
# 206 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_TEMP_2, 1
# 207 "data/maps/PetalburgCity/scripts.pory"
	goto_if_set FLAG_RECEIVED_FOCUS_SASH_WALLY, PetalburgCity_EventScript_WallyFocusSashEnd
# 208 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 209 "data/maps/PetalburgCity/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 210 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 211 "data/maps/PetalburgCity/scripts.pory"
	subvar VAR_0x8006, 3
# 212 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_PETALBURG_CITY_WALLY
# 213 "data/maps/PetalburgCity/scripts.pory"
	setobjectxyperm LOCALID_WALLY, VAR_0x8006, VAR_0x8005
# 214 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_WALLY
# 215 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, PetalburgCity_Movement_WallyRunUp
# 216 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 217 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
# 218 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 219 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WallyFocusSash, MSGBOX_DEFAULT
# 220 "data/maps/PetalburgCity/scripts.pory"
	giveitem ITEM_FOCUS_SASH
# 221 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_RECEIVED_FOCUS_SASH_WALLY
# 222 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WallyFocusSashAfter, MSGBOX_DEFAULT
# 223 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 224 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, PetalburgCity_Movement_WallyLeave
# 225 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 226 "data/maps/PetalburgCity/scripts.pory"
	removeobject LOCALID_WALLY
# 227 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_WALLY
# 228 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 229 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyFocusSashEnd::
# 230 "data/maps/PetalburgCity/scripts.pory"
	end
# 231 "data/maps/PetalburgCity/scripts.pory"

# 232 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyRunUp:
# 233 "data/maps/PetalburgCity/scripts.pory"
	walk_fast_right
# 234 "data/maps/PetalburgCity/scripts.pory"
	walk_fast_right
# 235 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 236 "data/maps/PetalburgCity/scripts.pory"

# 237 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyLeave:
# 238 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 239 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 240 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 241 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 242 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 243 "data/maps/PetalburgCity/scripts.pory"

# 244 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WallyFocusSash:
# 245 "data/maps/PetalburgCity/scripts.pory"
	.string "WALLY: Um… excuse me! You're a\n"
# 246 "data/maps/PetalburgCity/scripts.pory"
	.string "TRAINER, right?\p"
# 247 "data/maps/PetalburgCity/scripts.pory"
	.string "I'm WALLY. I want to be a TRAINER\n"
# 248 "data/maps/PetalburgCity/scripts.pory"
	.string "too, someday…\p"
# 249 "data/maps/PetalburgCity/scripts.pory"
	.string "My dad gave me this, but I don't have\n"
# 250 "data/maps/PetalburgCity/scripts.pory"
	.string "any POKéMON yet. Please, take it!$"
# 251 "data/maps/PetalburgCity/scripts.pory"

# 252 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WallyFocusSashAfter:
# 253 "data/maps/PetalburgCity/scripts.pory"
	.string "If a POKéMON holding a FOCUS SASH has\n"
# 254 "data/maps/PetalburgCity/scripts.pory"
	.string "full HP, it can survive any hit!\p"
# 255 "data/maps/PetalburgCity/scripts.pory"
	.string "Good luck… I'll catch up to you\n"
# 256 "data/maps/PetalburgCity/scripts.pory"
	.string "someday!$"
# 257 "data/maps/PetalburgCity/scripts.pory"

# 258 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Gift::
# 259 "data/maps/PetalburgCity/scripts.pory"
	goto_if_set FLAG_RECEIVED_SILK_SCARF_PETALBURG, PetalburgCity_EventScript_Gentleman_GiftDone
# 260 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_EventScript_Gentleman_Text_GiftIntro, MSGBOX_DEFAULT
# 261 "data/maps/PetalburgCity/scripts.pory"
	giveitem ITEM_SILK_SCARF
# 262 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
# 263 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_RECEIVED_SILK_SCARF_PETALBURG
# 264 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_EventScript_Gentleman_Text_GiftAfter, MSGBOX_DEFAULT
# 265 "data/maps/PetalburgCity/scripts.pory"
	release
# 266 "data/maps/PetalburgCity/scripts.pory"
	end
# 267 "data/maps/PetalburgCity/scripts.pory"

# 268 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_GiftDone::
# 269 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_EventScript_Gentleman_Text_GiftDone, MSGBOX_DEFAULT
# 270 "data/maps/PetalburgCity/scripts.pory"
	release
# 271 "data/maps/PetalburgCity/scripts.pory"
	end
# 272 "data/maps/PetalburgCity/scripts.pory"

# 273 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Text_GiftIntro:
# 274 "data/maps/PetalburgCity/scripts.pory"
	.string "Ah, a young TRAINER. Let me share\n"
# 275 "data/maps/PetalburgCity/scripts.pory"
	.string "a little secret.\p"
# 276 "data/maps/PetalburgCity/scripts.pory"
	.string "Some held items make moves of one\n"
# 277 "data/maps/PetalburgCity/scripts.pory"
	.string "type hit harder.\p"
# 278 "data/maps/PetalburgCity/scripts.pory"
	.string "A SILK SCARF boosts NORMAL-type\n"
# 279 "data/maps/PetalburgCity/scripts.pory"
	.string "moves. Here, I'd like you to have it.$"
# 280 "data/maps/PetalburgCity/scripts.pory"

# 281 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Text_GiftAfter:
# 282 "data/maps/PetalburgCity/scripts.pory"
	.string "There are items like this for every\n"
# 283 "data/maps/PetalburgCity/scripts.pory"
	.string "type. Keep an eye out for them!$"
# 284 "data/maps/PetalburgCity/scripts.pory"

# 285 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Text_GiftDone:
# 286 "data/maps/PetalburgCity/scripts.pory"
	.string "Type-boosting items are simple, but\n"
# 287 "data/maps/PetalburgCity/scripts.pory"
	.string "they make a real difference.$"
# 288 "data/maps/PetalburgCity/scripts.pory"

# 289 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_OnFrame:
# 290 "data/maps/PetalburgCity/scripts.pory"
	map_script_2 VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_WallyTutorial
# 291 "data/maps/PetalburgCity/scripts.pory"
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_WalkToWallyHouse
# 292 "data/maps/PetalburgCity/scripts.pory"
	.2byte 0
# 293 "data/maps/PetalburgCity/scripts.pory"

# 294 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyTutorial::
# 295 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 296 "data/maps/PetalburgCity/scripts.pory"
	special SavePlayerParty
# 297 "data/maps/PetalburgCity/scripts.pory"
	special LoadWallyZigzagoon
# 298 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, PetalburgCity_Movement_WallyTutorialWally
# 299 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_WallyTutorialPlayer
# 300 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 301 "data/maps/PetalburgCity/scripts.pory"
	msgbox Route102_Text_WatchMeCatchPokemon, MSGBOX_DEFAULT
# 302 "data/maps/PetalburgCity/scripts.pory"
	special StartWallyTutorialBattle
# 303 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 304 "data/maps/PetalburgCity/scripts.pory"
	msgbox Route102_Text_WallyIDidIt, MSGBOX_DEFAULT
# 305 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, Common_Movement_WalkInPlaceFasterLeft, MAP_PETALBURG_CITY
# 306 "data/maps/PetalburgCity/scripts.pory"
	waitmovement LOCALID_WALLY, MAP_PETALBURG_CITY
# 307 "data/maps/PetalburgCity/scripts.pory"
	msgbox Route102_Text_LetsGoBack, MSGBOX_DEFAULT
# 308 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 309 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_MAP_NAME_POPUP
# 310 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_PETALBURG_CITY_STATE, 3
# 311 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 312 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_DONT_TRANSITION_MUSIC
# 313 "data/maps/PetalburgCity/scripts.pory"
	special LoadPlayerParty
# 314 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_PETALBURG_GYM_STATE, 1
# 315 "data/maps/PetalburgCity/scripts.pory"
	warp MAP_PETALBURG_CITY_GYM, 4, 108
# 316 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 317 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 318 "data/maps/PetalburgCity/scripts.pory"
	end
# 319 "data/maps/PetalburgCity/scripts.pory"

# 320 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WalkToWallyHouse::
# 321 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 322 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_MAP_NAME_POPUP
# 323 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLYS_DAD, PetalburgCity_Movement_WalkToWallyHouseWallysDad
# 324 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_WalkToWallyHousePlayer
# 325 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 326 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8004, 7
# 327 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8005, 5
# 328 "data/maps/PetalburgCity/scripts.pory"
	opendoor VAR_0x8004, VAR_0x8005
# 329 "data/maps/PetalburgCity/scripts.pory"
	waitdooranim
# 330 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLYS_DAD, PetalburgCity_Movement_WalkInsideHouseWallysDad
# 331 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_WalkInsideHousePlayer
# 332 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 333 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD
# 334 "data/maps/PetalburgCity/scripts.pory"
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_PETALBURG_CITY
# 335 "data/maps/PetalburgCity/scripts.pory"
	closedoor VAR_0x8004, VAR_0x8005
# 336 "data/maps/PetalburgCity/scripts.pory"
	waitdooranim
# 337 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_MAP_NAME_POPUP
# 338 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 339 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_DONT_TRANSITION_MUSIC
# 340 "data/maps/PetalburgCity/scripts.pory"
	warp MAP_PETALBURG_CITY_WALLYS_HOUSE, 2, 4
# 341 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 342 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 343 "data/maps/PetalburgCity/scripts.pory"
	end
# 344 "data/maps/PetalburgCity/scripts.pory"

# 345 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Boy::
# 346 "data/maps/PetalburgCity/scripts.pory"
	lock
# 347 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 348 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WaterReflection, MSGBOX_DEFAULT
# 349 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 350 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_BOY, Common_Movement_FaceOriginalDirection
# 351 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 352 "data/maps/PetalburgCity/scripts.pory"
	release
# 353 "data/maps/PetalburgCity/scripts.pory"
	end
# 354 "data/maps/PetalburgCity/scripts.pory"

# 355 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallysMom::
# 356 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WhereIsWally, MSGBOX_NPC
# 357 "data/maps/PetalburgCity/scripts.pory"
	end
# 358 "data/maps/PetalburgCity/scripts.pory"

# 359 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkToWallyHousePlayer:
# 360 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 361 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 362 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 363 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 364 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 365 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 366 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 367 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 368 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 369 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 370 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 371 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 372 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 373 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 374 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 375 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 376 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 377 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 378 "data/maps/PetalburgCity/scripts.pory"

# 379 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkInsideHousePlayer:
# 380 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 381 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 382 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 383 "data/maps/PetalburgCity/scripts.pory"

# 384 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkToWallyHouseWallysDad:
# 385 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 386 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 387 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 388 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 389 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 390 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 391 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 392 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 393 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 394 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 395 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 396 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 397 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 398 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 399 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 400 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 401 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 402 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 403 "data/maps/PetalburgCity/scripts.pory"

# 404 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkInsideHouseWallysDad:
# 405 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 406 "data/maps/PetalburgCity/scripts.pory"
	set_invisible
# 407 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 408 "data/maps/PetalburgCity/scripts.pory"

# 409 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyTutorialPlayer:
# 410 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 411 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 412 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 413 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 414 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 415 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 416 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 417 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 418 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 419 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 420 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 421 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 422 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 423 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 424 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 425 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 426 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 427 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 428 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 429 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 430 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 431 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 432 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 433 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 434 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 435 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 436 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 437 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 438 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 439 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 440 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 441 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_right
# 442 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 443 "data/maps/PetalburgCity/scripts.pory"

# 444 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyTutorialWally:
# 445 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 446 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 447 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 448 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 449 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 450 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 451 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 452 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 453 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 454 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 455 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 456 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 457 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 458 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 459 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 460 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 461 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 462 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 463 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 464 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 465 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 466 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 467 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 468 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 469 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 470 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 471 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 472 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 473 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 474 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 475 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 476 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 477 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 478 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 479 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 480 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_right
# 481 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 482 "data/maps/PetalburgCity/scripts.pory"

# 483 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymSign::
# 484 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymSign, MSGBOX_SIGN
# 485 "data/maps/PetalburgCity/scripts.pory"
	end
# 486 "data/maps/PetalburgCity/scripts.pory"

# 487 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_CitySign::
# 488 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_CitySign, MSGBOX_SIGN
# 489 "data/maps/PetalburgCity/scripts.pory"
	end
# 490 "data/maps/PetalburgCity/scripts.pory"

# 491 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman::
# 492 "data/maps/PetalburgCity/scripts.pory"
	lock
# 493 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 494 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Gentleman_Gift
# 495 "data/maps/PetalburgCity/scripts.pory"
	end
# 496 "data/maps/PetalburgCity/scripts.pory"

# 497 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyHouseSign::
# 498 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WallyHouseSign, MSGBOX_SIGN
# 499 "data/maps/PetalburgCity/scripts.pory"
	end
# 500 "data/maps/PetalburgCity/scripts.pory"

# 501 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer0::
# 502 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 503 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 0
# 504 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 505 "data/maps/PetalburgCity/scripts.pory"
	end
# 506 "data/maps/PetalburgCity/scripts.pory"

# 507 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer1::
# 508 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 509 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 1
# 510 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 511 "data/maps/PetalburgCity/scripts.pory"
	end
# 512 "data/maps/PetalburgCity/scripts.pory"

# 513 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer2::
# 514 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 515 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 2
# 516 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 517 "data/maps/PetalburgCity/scripts.pory"
	end
# 518 "data/maps/PetalburgCity/scripts.pory"

# 519 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer3::
# 520 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 521 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 3
# 522 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 523 "data/maps/PetalburgCity/scripts.pory"
	end
# 524 "data/maps/PetalburgCity/scripts.pory"

# 525 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer::
# 526 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_FacePlayer
# 527 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 528 "data/maps/PetalburgCity/scripts.pory"
	playbgm MUS_FOLLOW_ME, FALSE
# 529 "data/maps/PetalburgCity/scripts.pory"
	playse SE_PIN
# 530 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_ExclamationMark
# 531 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 532 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_Delay48
# 533 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 534 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_BoyApproachPlayer0
# 535 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_BoyApproachPlayer1
# 536 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_BoyApproachPlayer2
# 537 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_BoyApproachPlayer3
# 538 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_DEFAULT
# 539 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 540 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_LeadPlayerToGym0
# 541 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_LeadPlayerToGym1
# 542 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_LeadPlayerToGym2
# 543 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_LeadPlayerToGym3
# 544 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_ThisIsPetalburgGym, MSGBOX_DEFAULT
# 545 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_WalkInPlaceFasterRight
# 546 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 547 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 548 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_ThisIsGymSign, MSGBOX_DEFAULT
# 549 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 550 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkAway
# 551 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 552 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 553 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 554 "data/maps/PetalburgCity/scripts.pory"
	end
# 555 "data/maps/PetalburgCity/scripts.pory"

# 556 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer0::
# 557 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer0
# 558 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 559 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 560 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 561 "data/maps/PetalburgCity/scripts.pory"
	return
# 562 "data/maps/PetalburgCity/scripts.pory"

# 563 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer1::
# 564 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer1
# 565 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 566 "data/maps/PetalburgCity/scripts.pory"
	return
# 567 "data/maps/PetalburgCity/scripts.pory"

# 568 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer2::
# 569 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer2
# 570 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 571 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 572 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 573 "data/maps/PetalburgCity/scripts.pory"
	return
# 574 "data/maps/PetalburgCity/scripts.pory"

# 575 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer3::
# 576 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer3
# 577 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 578 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 579 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 580 "data/maps/PetalburgCity/scripts.pory"
	return
# 581 "data/maps/PetalburgCity/scripts.pory"

# 582 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym0::
# 583 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym0
# 584 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym0
# 585 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 586 "data/maps/PetalburgCity/scripts.pory"
	return
# 587 "data/maps/PetalburgCity/scripts.pory"

# 588 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym1::
# 589 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym1
# 590 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym1
# 591 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 592 "data/maps/PetalburgCity/scripts.pory"
	return
# 593 "data/maps/PetalburgCity/scripts.pory"

# 594 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym2::
# 595 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym2
# 596 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym2
# 597 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 598 "data/maps/PetalburgCity/scripts.pory"
	return
# 599 "data/maps/PetalburgCity/scripts.pory"

# 600 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym3::
# 601 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym3
# 602 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym3
# 603 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 604 "data/maps/PetalburgCity/scripts.pory"
	return
# 605 "data/maps/PetalburgCity/scripts.pory"

# 606 "data/maps/PetalburgCity/scripts.pory"
@ Unused
# 607 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_Delay48::
# 608 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 609 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 610 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 611 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 612 "data/maps/PetalburgCity/scripts.pory"

# 613 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer0:
# 614 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 615 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 616 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 617 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 618 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 619 "data/maps/PetalburgCity/scripts.pory"

# 620 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer1:
# 621 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 622 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 623 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 624 "data/maps/PetalburgCity/scripts.pory"

# 625 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer2:
# 626 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 627 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 628 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 629 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 630 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 631 "data/maps/PetalburgCity/scripts.pory"

# 632 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer3:
# 633 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 634 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 635 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 636 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 637 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 638 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 639 "data/maps/PetalburgCity/scripts.pory"

# 640 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym0:
# 641 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 642 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 643 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 644 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 645 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 646 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 647 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 648 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 649 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 650 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 651 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 652 "data/maps/PetalburgCity/scripts.pory"

# 653 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym1:
# 654 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 655 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 656 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 657 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 658 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 659 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 660 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 661 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 662 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 663 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 664 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 665 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 666 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 667 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 668 "data/maps/PetalburgCity/scripts.pory"

# 669 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym2:
# 670 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 671 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 672 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 673 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 674 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 675 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 676 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 677 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 678 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 679 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 680 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 681 "data/maps/PetalburgCity/scripts.pory"

# 682 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym3:
# 683 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 684 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 685 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 686 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 687 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 688 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 689 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 690 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 691 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 692 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 693 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 694 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 695 "data/maps/PetalburgCity/scripts.pory"

# 696 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkAway:
# 697 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 698 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 699 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 700 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 701 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 702 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 703 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 704 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 705 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 706 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 707 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 708 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 709 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 710 "data/maps/PetalburgCity/scripts.pory"

# 711 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym0:
# 712 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 713 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 714 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 715 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 716 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 717 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 718 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 719 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 720 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 721 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 722 "data/maps/PetalburgCity/scripts.pory"

# 723 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym1:
# 724 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 725 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 726 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 727 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 728 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 729 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 730 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 731 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 732 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 733 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 734 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 735 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 736 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 737 "data/maps/PetalburgCity/scripts.pory"

# 738 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym2:
# 739 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 740 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 741 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 742 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 743 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 744 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 745 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 746 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 747 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 748 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 749 "data/maps/PetalburgCity/scripts.pory"

# 750 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym3:
# 751 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 752 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 753 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 754 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 755 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 756 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 757 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 758 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 759 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 760 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 761 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 762 "data/maps/PetalburgCity/scripts.pory"

# 763 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott0::
# 764 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 765 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 766 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 0
# 767 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 10
# 768 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 769 "data/maps/PetalburgCity/scripts.pory"
	end
# 770 "data/maps/PetalburgCity/scripts.pory"

# 771 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott1::
# 772 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 773 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 774 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 1
# 775 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 11
# 776 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 777 "data/maps/PetalburgCity/scripts.pory"
	end
# 778 "data/maps/PetalburgCity/scripts.pory"

# 779 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott2::
# 780 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 781 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 782 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 2
# 783 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 12
# 784 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 785 "data/maps/PetalburgCity/scripts.pory"
	end
# 786 "data/maps/PetalburgCity/scripts.pory"

# 787 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott3::
# 788 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 789 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 790 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 3
# 791 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 13
# 792 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 793 "data/maps/PetalburgCity/scripts.pory"
	end
# 794 "data/maps/PetalburgCity/scripts.pory"

# 795 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott::
# 796 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottStartWalkLeft
# 797 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 798 "data/maps/PetalburgCity/scripts.pory"
	playse SE_PIN
# 799 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_ExclamationMark
# 800 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 801 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_Delay48
# 802 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 803 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottApproachPlayer
# 804 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 805 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 806 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 807 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SCOTT_STATE, 1
# 808 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_AreYouATrainer, MSGBOX_DEFAULT
# 809 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 810 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_WalkInPlaceFasterRight
# 811 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 812 "data/maps/PetalburgCity/scripts.pory"
	delay 30
# 813 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WellMaybeNot, MSGBOX_DEFAULT
# 814 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 815 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_WalkInPlaceFasterLeft
# 816 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 817 "data/maps/PetalburgCity/scripts.pory"
	delay 30
# 818 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_ImLookingForTalentedTrainers, MSGBOX_DEFAULT
# 819 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 820 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_ScottExit0
# 821 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_ScottExit1
# 822 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_ScottExit2
# 823 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_ScottExit3
# 824 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
# 825 "data/maps/PetalburgCity/scripts.pory"
	removeobject LOCALID_SCOTT
# 826 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 827 "data/maps/PetalburgCity/scripts.pory"
	end
# 828 "data/maps/PetalburgCity/scripts.pory"

# 829 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit0::
# 830 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit0
# 831 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit0
# 832 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 833 "data/maps/PetalburgCity/scripts.pory"
	return
# 834 "data/maps/PetalburgCity/scripts.pory"

# 835 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit1::
# 836 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit1
# 837 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit1
# 838 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 839 "data/maps/PetalburgCity/scripts.pory"
	return
# 840 "data/maps/PetalburgCity/scripts.pory"

# 841 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit2::
# 842 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit2
# 843 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit2
# 844 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 845 "data/maps/PetalburgCity/scripts.pory"
	return
# 846 "data/maps/PetalburgCity/scripts.pory"

# 847 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit3::
# 848 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit3
# 849 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit3
# 850 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 851 "data/maps/PetalburgCity/scripts.pory"
	return
# 852 "data/maps/PetalburgCity/scripts.pory"

# 853 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottStartWalkLeft:
# 854 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 855 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 856 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 857 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 858 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 859 "data/maps/PetalburgCity/scripts.pory"

# 860 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottApproachPlayer:
# 861 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 862 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 863 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 864 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 865 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 866 "data/maps/PetalburgCity/scripts.pory"

# 867 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit0:
# 868 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 869 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 870 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 871 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 872 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 873 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 874 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 875 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 876 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 877 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 878 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 879 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 880 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 881 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 882 "data/maps/PetalburgCity/scripts.pory"

# 883 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit0:
# 884 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 885 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 886 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 887 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 888 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 889 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 890 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 891 "data/maps/PetalburgCity/scripts.pory"

# 892 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit1:
# 893 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 894 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 895 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 896 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 897 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 898 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 899 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 900 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 901 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 902 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 903 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 904 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 905 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 906 "data/maps/PetalburgCity/scripts.pory"

# 907 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit1:
# 908 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 909 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 910 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 911 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 912 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 913 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 914 "data/maps/PetalburgCity/scripts.pory"

# 915 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit2:
# 916 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 917 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 918 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 919 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 920 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 921 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 922 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 923 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 924 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 925 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 926 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 927 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 928 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 929 "data/maps/PetalburgCity/scripts.pory"

# 930 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit2:
# 931 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 932 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 933 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 934 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 935 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 936 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 937 "data/maps/PetalburgCity/scripts.pory"

# 938 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit3:
# 939 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 940 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 941 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 942 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 943 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 944 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 945 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 946 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 947 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 948 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 949 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 950 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 951 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 952 "data/maps/PetalburgCity/scripts.pory"

# 953 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit3:
# 954 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 955 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 956 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 957 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 958 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 959 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 960 "data/maps/PetalburgCity/scripts.pory"

# 961 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBoy::
# 962 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_NPC
# 963 "data/maps/PetalburgCity/scripts.pory"
	end
# 964 "data/maps/PetalburgCity/scripts.pory"

# 965 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WhereIsWally:
# 966 "data/maps/PetalburgCity/scripts.pory"
	.string "Where has our WALLY gone?\p"
# 967 "data/maps/PetalburgCity/scripts.pory"
	.string "We have to leave for VERDANTURF TOWN\n"
# 968 "data/maps/PetalburgCity/scripts.pory"
	.string "very soon…$"
# 969 "data/maps/PetalburgCity/scripts.pory"

# 970 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_AreYouRookieTrainer:
# 971 "data/maps/PetalburgCity/scripts.pory"
	.string "Hiya! Are you maybe…\n"
# 972 "data/maps/PetalburgCity/scripts.pory"
	.string "A rookie TRAINER?\p"
# 973 "data/maps/PetalburgCity/scripts.pory"
	.string "Do you know what POKéMON TRAINERS\n"
# 974 "data/maps/PetalburgCity/scripts.pory"
	.string "do when they reach a new town?\p"
# 975 "data/maps/PetalburgCity/scripts.pory"
	.string "They first check what kind of GYM\n"
# 976 "data/maps/PetalburgCity/scripts.pory"
	.string "is in the town.$"
# 977 "data/maps/PetalburgCity/scripts.pory"

# 978 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_ThisIsPetalburgGym:
# 979 "data/maps/PetalburgCity/scripts.pory"
	.string "See? This is PETALBURG CITY's GYM.$"
# 980 "data/maps/PetalburgCity/scripts.pory"

# 981 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_ThisIsGymSign:
# 982 "data/maps/PetalburgCity/scripts.pory"
	.string "This is the GYM's sign. Look for it\n"
# 983 "data/maps/PetalburgCity/scripts.pory"
	.string "whenever you're looking for a GYM.$"
# 984 "data/maps/PetalburgCity/scripts.pory"

# 985 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WaterReflection:
# 986 "data/maps/PetalburgCity/scripts.pory"
	.string "My face is reflected in the water.\p"
# 987 "data/maps/PetalburgCity/scripts.pory"
	.string "It's a shining grin full of hope…\p"
# 988 "data/maps/PetalburgCity/scripts.pory"
	.string "Or it could be a look of somber silence\n"
# 989 "data/maps/PetalburgCity/scripts.pory"
	.string "struggling with fear…\p"
# 990 "data/maps/PetalburgCity/scripts.pory"
	.string "What do you see reflected in your face?$"
# 991 "data/maps/PetalburgCity/scripts.pory"

# 992 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_FullPartyExplanation:
# 993 "data/maps/PetalburgCity/scripts.pory"
	.string "Let's say you have six POKéMON.\n"
# 994 "data/maps/PetalburgCity/scripts.pory"
	.string "If you catch another one…\p"
# 995 "data/maps/PetalburgCity/scripts.pory"
	.string "It is automatically sent to a STORAGE\n"
# 996 "data/maps/PetalburgCity/scripts.pory"
	.string "BOX over a PC connection.$"
# 997 "data/maps/PetalburgCity/scripts.pory"

# 998 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymSign:
# 999 "data/maps/PetalburgCity/scripts.pory"
	.string "PETALBURG CITY POKéMON GYM\n"
# 1000 "data/maps/PetalburgCity/scripts.pory"
	.string "LEADER: NORMAN\l"
# 1001 "data/maps/PetalburgCity/scripts.pory"
	.string "“A man in pursuit of power!”$"
# 1002 "data/maps/PetalburgCity/scripts.pory"

# 1003 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_CitySign:
# 1004 "data/maps/PetalburgCity/scripts.pory"
	.string "PETALBURG CITY\n"
# 1005 "data/maps/PetalburgCity/scripts.pory"
	.string "“Where people mingle with nature.”$"
# 1006 "data/maps/PetalburgCity/scripts.pory"

# 1007 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WallyHouseSign:
# 1008 "data/maps/PetalburgCity/scripts.pory"
	.string "WALLY'S HOUSE$"
# 1009 "data/maps/PetalburgCity/scripts.pory"

# 1010 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_AreYouATrainer:
# 1011 "data/maps/PetalburgCity/scripts.pory"
	.string "Excuse me!\p"
# 1012 "data/maps/PetalburgCity/scripts.pory"
	.string "Let me guess, from the way you're\n"
# 1013 "data/maps/PetalburgCity/scripts.pory"
	.string "dressed, are you a POKéMON TRAINER?$"
# 1014 "data/maps/PetalburgCity/scripts.pory"

# 1015 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WellMaybeNot:
# 1016 "data/maps/PetalburgCity/scripts.pory"
	.string "… … … … … …\p"
# 1017 "data/maps/PetalburgCity/scripts.pory"
	.string "Well, maybe not.\n"
# 1018 "data/maps/PetalburgCity/scripts.pory"
	.string "Your clothes aren't all that dirty.\p"
# 1019 "data/maps/PetalburgCity/scripts.pory"
	.string "You're either a rookie TRAINER,\n"
# 1020 "data/maps/PetalburgCity/scripts.pory"
	.string "or maybe you're just an ordinary kid.$"
# 1021 "data/maps/PetalburgCity/scripts.pory"

# 1022 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_ImLookingForTalentedTrainers:
# 1023 "data/maps/PetalburgCity/scripts.pory"
	.string "I'm roaming the land in search of\n"
# 1024 "data/maps/PetalburgCity/scripts.pory"
	.string "talented TRAINERS.\p"
# 1025 "data/maps/PetalburgCity/scripts.pory"
	.string "I'm sorry to have taken your time.$"
# 1026 "data/maps/PetalburgCity/scripts.pory"

# 1027 "data/maps/PetalburgCity/scripts.pory"
@ Rock trader: any Pokémon for Geodude or Rhyhorn (50/50, Lv5, Relaxed, perfect IVs). Once only.
# 1028 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTrader::
# 1029 "data/maps/PetalburgCity/scripts.pory"
	lock
# 1030 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 1031 "data/maps/PetalburgCity/scripts.pory"
	goto_if_set FLAG_PETALBURG_NPC_TRADE_COMPLETED, PetalburgCity_EventScript_RockTraderDone
# 1032 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderOffer, MSGBOX_YESNO
# 1033 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_RockTraderDecline
# 1034 "data/maps/PetalburgCity/scripts.pory"
	special ChoosePartyMon
# 1035 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 1036 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x800A, VAR_0x8004
# 1037 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, PetalburgCity_EventScript_RockTraderDecline
# 1038 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x8005, VAR_0x800A
# 1039 "data/maps/PetalburgCity/scripts.pory"
	specialvar VAR_RESULT, GetTradeSpecies
# 1040 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, SPECIES_NONE, PetalburgCity_EventScript_RockTraderDecline
# 1041 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8004, INGAME_TRADE_GEODUDE
# 1042 "data/maps/PetalburgCity/scripts.pory"
	random 2
# 1043 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, 0, PetalburgCity_EventScript_RockTraderDoTrade
# 1044 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8004, INGAME_TRADE_RHYHORN
# 1045 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTraderDoTrade::
# 1046 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x8005, VAR_0x800A
# 1047 "data/maps/PetalburgCity/scripts.pory"
	special CreateInGameTradePokemon
# 1048 "data/maps/PetalburgCity/scripts.pory"
	special DoInGameTradeScene
# 1049 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 1050 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_PETALBURG_NPC_TRADE_COMPLETED
# 1051 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderThanks, MSGBOX_DEFAULT
# 1052 "data/maps/PetalburgCity/scripts.pory"
	release
# 1053 "data/maps/PetalburgCity/scripts.pory"
	end
# 1054 "data/maps/PetalburgCity/scripts.pory"

# 1055 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTraderDecline::
# 1056 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderDecline, MSGBOX_DEFAULT
# 1057 "data/maps/PetalburgCity/scripts.pory"
	release
# 1058 "data/maps/PetalburgCity/scripts.pory"
	end
# 1059 "data/maps/PetalburgCity/scripts.pory"

# 1060 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTraderDone::
# 1061 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderDone, MSGBOX_DEFAULT
# 1062 "data/maps/PetalburgCity/scripts.pory"
	release
# 1063 "data/maps/PetalburgCity/scripts.pory"
	end
# 1064 "data/maps/PetalburgCity/scripts.pory"

# 1065 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderOffer:
# 1066 "data/maps/PetalburgCity/scripts.pory"
	.string "I've got two tough rock POKéMON\n"
# 1067 "data/maps/PetalburgCity/scripts.pory"
	.string "in my bag, and I can't decide which\l"
# 1068 "data/maps/PetalburgCity/scripts.pory"
	.string "one to part with.\p"
# 1069 "data/maps/PetalburgCity/scripts.pory"
	.string "Give me any POKéMON and I'll let\n"
# 1070 "data/maps/PetalburgCity/scripts.pory"
	.string "fate pick which one you get.\p"
# 1071 "data/maps/PetalburgCity/scripts.pory"
	.string "Only one trade, mind you.\n"
# 1072 "data/maps/PetalburgCity/scripts.pory"
	.string "Want to do it?$"
# 1073 "data/maps/PetalburgCity/scripts.pory"

# 1074 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderThanks:
# 1075 "data/maps/PetalburgCity/scripts.pory"
	.string "Rock types laugh off NORMAL moves.\n"
# 1076 "data/maps/PetalburgCity/scripts.pory"
	.string "Your dad's GYM won't know what hit it!$"
# 1077 "data/maps/PetalburgCity/scripts.pory"

# 1078 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderDecline:
# 1079 "data/maps/PetalburgCity/scripts.pory"
	.string "No? Suit yourself.$"
# 1080 "data/maps/PetalburgCity/scripts.pory"

# 1081 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderDone:
# 1082 "data/maps/PetalburgCity/scripts.pory"
	.string "Treat that POKéMON well.\n"
# 1083 "data/maps/PetalburgCity/scripts.pory"
	.string "It's as hard-headed as I am!$"
