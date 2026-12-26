.include "macros.inc"
.include "game/fightseqscript.inc"

# Battle scripts for items: tables by kind of item, then the scripts.
# The original object has all its names as labels inside one .data block (NXXJ01 map: "entry of .data"), so it was
# assembler source. Commands: game/fightseqscript.inc. Names starting with lbl_ and .L_ are not original.
# The PC build does not use this file; it reads the scripts from the game's data (game/fightseqscript.h).

.data
.balign 32

.obj ItemBallTbl, global
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
	.4byte ITEM_MonsterBall
.endobj ItemBallTbl

.obj ItemNormalTbl, global
	.4byte ITEM_Normal
	.4byte ITEM_HPKaifuku
	.4byte ITEM_HPKaifuku
	.4byte ITEM_ConditionKaifuku
	.4byte ITEM_CriticalUp
	.4byte ITEM_AbirityUp
	.4byte ITEM_EffectGuard
	.4byte ITEM_Normal
.endobj ItemNormalTbl

.obj ItemFightTbl, global
	.4byte ITEM_PippiNingyou
.endobj ItemFightTbl

.obj ITEM_MonsterBall, global
	WS_BALL_THROW
.endobj ITEM_MonsterBall

.obj ITEM_MonsGetSuccess, global
	WS_ADD_POKE .L_80413FA6
	WS_MESSAGE 0x4F86
	WS_MESSAGE_WAIT 0x40
.L_80413FA6:
	WS_GETEND
.endobj ITEM_MonsGetSuccess

.obj ITEM_MonsGetFail, global
	WS_ITEMEND
.endobj ITEM_MonsGetFail

.obj ITEM_Normal, global
	WS_SETVALUE USERWORK+0x1600C, 0xF
	WS_WKC_ACT 0x100
	WS_WAZAEND
.endobj ITEM_Normal

.obj ITEM_HPKaifuku, global
	WS_MESSAGE 0x4F7C
	WS_MESSAGE_WAIT 0x40
	WS_STATUS_RECOVER
	WS_SET32BIT ServerStatusFlag, 0x100
	WS_FIGHT_EFFECT 0x11, 7, 0
	WS_EFFECT_WAIT 0
	WS_CONDITION_GAUGE 0x11
	WS_HP_DEC 0x11
	WS_MESSAGE 0x4F96
	WS_MESSAGE_WAIT 0x40
	WS_HP_DEC_WAIT 0x11
	WS_EFFECT_WAIT 4
	WS_SETVALUE USERWORK+0x1600C, 0xF
	WS_WKC_ACT 0x100
	WS_ITEMEND
.endobj ITEM_HPKaifuku

.obj ITEM_ConditionKaifuku, global
	WS_MESSAGE 0x4F7C
	WS_MESSAGE_WAIT 0x40
	WS_STATUS_RECOVER
	WS_FIGHT_EFFECT 0x11, 7, 0
	WS_EFFECT_WAIT 0
	WS_CONDITION_GAUGE 0x11
	WS_MESSAGE_TBL ItemRecoverTbl
	WS_MESSAGE_WAIT 0x40
	WS_EFFECT_WAIT 4
	WS_SETVALUE USERWORK+0x1600C, 0xF
	WS_WKC_ACT 0x100
	WS_ITEMEND
.endobj ITEM_ConditionKaifuku

.obj ITEM_CriticalUp, global
	WS_MESSAGE 0x4F7C
	WS_MESSAGE_WAIT 0x40
	WS_STATUS_RECOVER
	WS_FIGHT_EFFECT 0x11, 0x1D, 0
	WS_EFFECT_WAIT 0
	WS_MESSAGE_TBL CondUpMsgTbl
	WS_MESSAGE_WAIT 0x40
	WS_EFFECT_WAIT 4
	WS_SETVALUE USERWORK+0x1600C, 0xF
	WS_WKC_ACT 0x100
	WS_ITEMEND
.endobj ITEM_CriticalUp

.obj ITEM_AbirityUp, global
	WS_MESSAGE 0x4F7C
	WS_MESSAGE_WAIT 0x40
	WS_STATUS_RECOVER
	WS_FIGHT_EFFECT 0x11, 1, 0
	WS_EFFECT_WAIT 0
	WS_MESSAGE_TBL CondUpMsgTbl
	WS_MESSAGE_WAIT 0x40
	WS_EFFECT_WAIT 4
	WS_SETVALUE USERWORK+0x1600C, 0xF
	WS_WKC_ACT 0x100
	WS_ITEMEND
.endobj ITEM_AbirityUp

.obj ITEM_EffectGuard, global
	WS_MESSAGE 0x4F7C
	WS_MESSAGE_WAIT 0x40
	WS_STATUS_RECOVER
	WS_FIGHT_EFFECT 0x11, 0x1C, 0
	WS_EFFECT_WAIT 0
	WS_MESSAGE_TBL ShiroikiriMsgTbl
	WS_MESSAGE_WAIT 0x40
	WS_EFFECT_WAIT 4
	WS_SETVALUE USERWORK+0x1600C, 0xF
	WS_WKC_ACT 0x100
	WS_ITEMEND
.endobj ITEM_EffectGuard

.obj ITEM_PippiNingyou, global
	WS_WAIT 0x20
	WS_GETEND
	.skip 11
.endobj ITEM_PippiNingyou
