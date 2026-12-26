MtPyre_1F_MapScripts::
	.byte 0

MtPyre_1F_EventScript_CleanseTagWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CLEANSE_TAG, MtPyre_1F_EventScript_ReceivedCleanseTag
	msgbox MtPyre_1F_Text_TakeThisForYourOwnGood, MSGBOX_DEFAULT
	giveitem ITEM_CLEANSE_TAG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CLEANSE_TAG
	release
	end

MtPyre_1F_EventScript_ReceivedCleanseTag::
	msgbox MtPyre_1F_Text_ExplainCleanseTag, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_EventScript_PokefanF::
	msgbox MtPyre_1F_Text_ComeToPayRespects, MSGBOX_NPC
	end

MtPyre_1F_EventScript_Man::
	msgbox MtPyre_1F_Text_RestingPlaceOfZigzagoon, MSGBOX_NPC
	end

MtPyre_1F_Text_TakeThisForYourOwnGood:
	.string "All sorts of beings wander the slopes\n"
	.string "of MT. PYRE…\p"
	.string "There is no telling what may happen.\n"
	.string "Take this. It's for your own good.$"

MtPyre_1F_Text_ExplainCleanseTag:
	.string "Have a POKéMON hold that\n"
	.string "CLEANSE TAG.\p"
	.string "It will help ward off wild POKéMON.$"

MtPyre_1F_Text_ComeToPayRespects:
	.string "Did you come to pay your respect\n"
	.string "to the spirits of departed POKéMON?\p"
	.string "You must care for your POKéMON a lot.$"

MtPyre_1F_Text_RestingPlaceOfZigzagoon:
	.string "This is the final resting place of my\n"
	.string "ZIGZAGOON. I cherished it…$"

@ --- BOFA custom locations ---
MtPyre_1F_EventScript_HollowbrookWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CEMETERY_KEY, MtPyre_1F_EventScript_HollowbrookWomanAfter
	msgbox MtPyre_1F_Text_HollowbrookWoman, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_CEMETERY_KEY
	playfanfare MUS_OBTAIN_ITEM
	message MtPyre_1F_Text_GotCemeteryKey
	waitfanfare
	waitmessage
	waitbuttonpress
MtPyre_1F_EventScript_HollowbrookWomanAfter::
	msgbox MtPyre_1F_Text_HollowbrookWomanAfter, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_Text_HollowbrookWoman:
	.string "You smell of WRAITHWOOD FOREST.\n"
	.string "Have you been to HOLLOWBROOK?\p"
	.string "I was born there. My family is\n"
	.string "still there, behind the iron gate.\p"
	.string "I'm too old to make the trip.\n"
	.string "Would you visit them for me?$"

MtPyre_1F_Text_GotCemeteryKey:
	.string "{PLAYER} obtained the CEMETERY\n"
	.string "KEY!$"

MtPyre_1F_Text_HollowbrookWomanAfter:
	.string "The cemetery is at the north end\n"
	.string "of HOLLOWBROOK, past the forest.\p"
	.string "Something in the mausoleum drove\n"
	.string "everyone away. Be careful, dear.$"
