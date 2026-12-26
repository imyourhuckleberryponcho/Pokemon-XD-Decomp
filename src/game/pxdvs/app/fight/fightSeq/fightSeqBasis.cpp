#include <game/ppcops.h>
#include <game/pcabil.h>
#include "game/portxd_xg.h"
#include "game/portxd_forms.h"
#include <game/gcptr.h>
#include <dolphin/types.h>
#include <game/pcret.h>
#include <game/pcillusion.h>
#include <game/explimit.h>
#include <game/statusval.h>
#include <game/fightseqscript.h>
#include <game/pcjoutai.h>
#include <game/pcgenrules.h>
#ifndef __MWERKS__
extern "C" { u32 (*PortXD_BattleExp)(FightOutPokemon* loser, void* winner, u32 exp, u16 giveExp, s32 metCount, s32 shareCount) = 0; }
#endif

#pragma optimize_for_size on
#pragma pool_strings off

struct FightOutPokemon;

#ifndef __MWERKS__
extern "C" u32 PortXD_XG_fightSeqWazaDamageCalcHikaePokemon_1BC(void);
extern "C" u8 fightOutPokemonIsHpMantan(FightOutPokemon* fop);
extern "C" u8 wazaDB_GetBouon(u16 id);
extern "C" void fightWaza_SetZokusei(void* waza, u16 zokusei);
extern "C" void PortXD_XG_SetSavedWaza(FightOutPokemon* fop, u16 waza);
#endif

#pragma pack(push, 1)
struct WsCheckTypeCmd {
    u8 opcode;
    u8 side;
    u8 type;
    ws_ptr jump;
};
struct WsSideCondCmd {
    u8 opcode;
    u8 side;
    ws_u16 id;
    ws_ptr jump;
};
struct WsWazaKoukaCmd {
    u8 opcode;
    u8 side;
    ws_u32 id;
    u8 expect;
    ws_ptr jump;
};
struct WsArg32Cmd {
    u8 opcode;
    ws_u32 arg;
};
struct WsArg16Cmd {
    u8 opcode;
    ws_u16 arg;
};
struct WsBit8Cmd {
    u8 opcode;
    ws_ptrto(u8) addr;
    u8 value;
};
struct WsBit16Cmd {
    u8 opcode;
    ws_ptrto(u16) addr;
    ws_u16 value;
};
struct WsBit32Cmd {
    u8 opcode;
    ws_ptrto(u32) addr;
    ws_u32 value;
};
struct WsSetWorkCmd {
    u8 opcode;
    ws_ptrto(u8) dst;
    ws_ptrto(u8) src;
    u8 count;
};
struct WsSetWorkOfsCmd {
    u8 opcode;
    ws_ptrto(u8) dst;
    ws_ptrto(u8) table;
    ws_ptrto(u8) ofs;
    u8 count;
};
struct WsConditionCmd {
    u8 opcode;
    u8 side;
    ws_u32 kind;
    ws_ptr jump;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct WsIf8Cmd { u8 opcode; u8 kind; ws_ptrto(u8) addr; u8 value; ws_ptr jump; };
struct WsIf16Cmd { u8 opcode; u8 kind; ws_ptrto(u16) addr; ws_u16 value; ws_ptr jump; };
struct WsIf32Cmd { u8 opcode; u8 kind; ws_ptrto(u32) addr; ws_u32 value; ws_ptr jump; };
struct WsIfwCmd { u8 opcode; ws_ptrto(u8) a; ws_ptrto(u8) b; u8 count; ws_ptr jump; };
struct WsMonsCmd { u8 opcode; u8 side; u8 type; ws_ptr jump; };
struct WsSpeabiHaveCmd { u8 opcode; u8 side; ws_ptr jump; };
struct WsSpeabiCmd { u8 opcode; u8 side; u8 tokusei; ws_ptr jump; };
struct WsSideCmd { u8 opcode; u8 side; };
struct WsFightEffectCmd { u8 opcode; u8 side; u8 effect; ws_ptrto(u16) arg; };
struct WsFightEffect2Cmd { u8 opcode; u8 side; ws_ptrto(u8) effect; ws_ptrto(u16) arg; };
struct WsLoopCmd { u8 opcode; ws_ptr jump; };
struct WsZenmetuCheckCmd { u8 opcode; ws_u32 flag; };
#pragma pack(pop)
extern "C" u8 fight_seq_server_work3_temp;
extern "C" u16 TSUIKATbl[];
extern "C" {
u8 menuCBRule_ProhibitionSuicide(void);
void fightSeqFightEffect(u8 side, u32 effect, u16 arg);
u8 menuCBRule_EnableSbToSleep(void);
u8 menuCBRule_EnableSbToIceed(void);
u8 menuCBRule_EnableSkillSwap(void);
u8 menuCBRule_EnableSkill_Michidure(void);
u8 menuCBRule_EnableSkill_SonicBoom(void);
void fightSeqWazaSeqSet(u8 arg, s32 flag);
#ifdef __MWERKS__
u8 fightSeqMichidureCheckAct(void);
#else
void fightSeqMichidureCheckAct(void* cmd);
#define fightSeqMichidureCheckAct() fightSeqMichidureCheckAct(0)
#endif
u8 fightSeqFightOutPokemonTokuseiCheckWazaHit(FightOutPokemon* a, FightOutPokemon* d, s32 f);
u8 fightSeqIsGuard(FightOutPokemon* p, u16 waza);
u16 fightSeqRegulationGetJoutaiCount(u16 id, u32 arg);
}
struct WsFightEffCmd { u8 opcode; u8 side; u8 effect; ws_ptr arg; };
extern "C" {
u8 wazaSequenceSysLastWazaIsImpactPoint(u32 id);
#ifdef __MWERKS__
extern u8 WAZA_Wait[];
extern u8 WAZA_MigawariKizetsu[];
#endif
}
#pragma pack(push, 1)
struct WsCondChgCmd { u8 opcode; u8 side; u8 kind; u8 type; u8 value; ws_ptr jump; };
#pragma pack(pop)
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Yokodori[];
#endif
extern u8 lbl_804EB918;
void fightSeqPressurePpdecCheck(FightOutPokemon* attacker, FightOutPokemon* target, u32 msg);
}
struct YokodoriData { FightOutPokemon* attacker; FightOutPokemon* found; };
static void fightSeqWsBadgeCheckYokodori(FightOutPokemon* p);
static s32 _fightSeqWsBadgecheckSubYokodori(void* p, u16 idx, void* data);
extern "C" {
void fightMainDebugMenu(void);
void fightMainAllCamera(u32 a, u32 b);
#ifdef __MWERKS__
extern u8 WAZA_MineReshuffleStart[];
#endif

}
static s32 _fightSeqZenmetuCheckSubFightTrainer(void* p, u16 idx, void* data);
static s32 _fightSeqZenmetuCheckSubFightOutPokemon(void* p, u16 idx, void* data);
struct ModelSequence { void DoModelAnimation(int); };
static void _fightSeqTuikaActSub(u8 a, u8 b, u8* out);
extern "C" {
u8 fightSeqWazaFloorJoutaiCheck(void* side, FightOutPokemon* target, u16 waza);
void figthSeqZokuseiCheckCalc(void* waza, u16 type, u16 wazaId, u8 apply);
}

extern "C" {

struct Sequence;
#ifdef __MWERKS__
#define SEQ_LOOKFLAG(p) ((p)[0x61])
#define SEQ_LOOKSEQ(p) (*(Sequence**)((p) + 0x78))
#else
#include <game/modelsequenceview.h>
#define SEQ_LOOKFLAG(p) (((ModelSequenceLayout*)(p))->m_unk61)
#define SEQ_LOOKSEQ(p) (*(Sequence**)&((ModelSequenceLayout*)(p))->m_unk78)
#endif
class WazaSequence;
Sequence* fightOutPokemon_GetSequencePtr(FightOutPokemon* fop);
WazaSequence* Sequence_LoadWaza(Sequence* seq, u16 id, u16 kind, u8 flag);
void WazaSequence_Start(WazaSequence* waza, s32 flag);
u8 WazaSequence_IsActive(WazaSequence* waza);
void WazaSequence_Free(WazaSequence* waza);
void GSthreadSwitch(void);
void fightMenuFightOutPokemonOpenStatusMenu(FightOutPokemon* fop, PCARG(u8, u16) type, s32 flag);
void fightMenuFightOutPokemonCloseStatusMenuAnotherMine(s32 menuId, FightOutPokemon* fop, PCARG(u8, u16) type, s32 a, s32 b);
void fightMenuFightOutPokemonCloseStatusMenu(FightOutPokemon* fop, PCARG(u8, u16) type, s32 flag);
s32 fightFloor_GetFightType(void* floor);

extern u8 ActionSeqNo;

void* fightSeq_GetWazaSeq(void);
void fightSeq_NextWazaSeq(s32 size);
void fightSeq_JumpWazaSeq(void* target);
void fightSeqTuikaAct(u8, u8);
void fightSeqLoopInitAct(void* waza);
void WS_CONDITION_CHECK(void);
void fightSeqDamageLoss(u8, u8);
void fightSeqTypeCheck(u8, u8, u8, u8, u8);
void fightWazaInitLoop(void* waza);
void fightWaza_SetKaisuu(void* waza, u8 value);
void fightMenuCloseMsg(void);
u32 fightFloor_GetAppointMsgId(void* floor);
extern u32 ServerStatusFlag;
extern u8* UserWork;
extern u8 ServerWork[8];
void fightSeq_CallWazaSeq(void* seq);
void fightSeqOpenMsg(u32 msg);
void fightMainWaitFrame(u32 frames);
FightOutPokemon* fightTargetGetPtrAsNowFightType(u32, void*);
u8 fightOutPokemonIsJoutaiDataId(FightOutPokemon*, u32);
u8 fightOutPokemonIsZokuseiDataId(FightOutPokemon*, u32);
u8 fightOutPokemonIsJoutaiNormal(FightOutPokemon*);
u8 fightOutPokemonIsJoutaiKaragenki(FightOutPokemon*);
u8 fightOutPokemonCheckFightOut(FightOutPokemon*);
u8 fightSideIsJoutaiDataId(void*, u32);
s32 fightOutPokemonGetJoutaiMigawariHp(FightOutPokemon*);
void fightOutPokemonInitJoutaiDataId(FightOutPokemon*, u32);

u32 HSD_Rand(void);
u32 fightOutPokemonGetTokuseiDataId(FightOutPokemon*);
u32 fightOutPokemonGetSoubiItemSoubiDataId(FightOutPokemon*);
void* fightOutPokemon_GetFightWazaPtr(FightOutPokemon*);
u16 fightOutPokemon_GetUseWazaDataId(FightOutPokemon*);
PCARG(u16, u32) figthOutPokemonGetPokemonDataId(FightOutPokemon*);
u16 wazaDB_GetSeqId(u16);
extern u32 fight_waza_critical_data_number;
u8 fightFloor_GetFightKindDoCriticalAttackFlag(PCARG(u32, void*));
void* fightWazaCriticalDataBiosGetPtr(u16);
u8 fightWazaCriticalDataBiosGetBunbo(void*);
void fightWaza_SetCritical(void*, u32);

char* GSmsgGetGSchar(u32 msg);
void GSprint(s32 layer, s32 x, s32 y, s32 color, const char* fmt, ...);
u8 GSsndPlayVolume(u32 id, s32 time, u8 vol, u32 flag);
void* Sequence_GetWaza(void* sequence, u16 wzxID, u32 kind);
u8 dbgMenuFightGetTuikakoukaFlag(void);
s32 dbgMenuGetLayerID(void);
s32 fightAbicntFitMinMax(s32 value);
void fightAi_AddStoreWaza(FightOutPokemon* a, void* t, u16 waza);
void fightAi_DereteExpectWaza(FightOutPokemon* a, void* t, u16 waza);
void* fightFloorBiosGetFightFloorPtr(void);
u16 fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(void* floor, u16 tokuseiId, u8 mode, FightOutPokemon* pokemon);
u16 fightFloorGetFightOutPokemonPtrAry(void* floor, bool fightOut, u8 mode, FightOutPokemon* pokemon, FightOutPokemon** ary);
FightOutPokemon* fightFloorGetFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(void* floor, u16 tokuseiId, u8 useAry, u8 mode, FightOutPokemon* pokemon);
FightOutPokemon* fightFloorGetFightOutPokemonPtrRandom(void* floor, bool fightOut, u8 mode, FightOutPokemon* pokemon);
void* fightFloorGetFightOutPokemonPtrToFightTrainerPtr(void* floor, FightOutPokemon* pokemon);
void* fightFloorGetFightOutPokemonPtrToHeroPtr(void* floor, FightOutPokemon* pokemon);
u8 fightFloorGetNowTenkouDataId(void* floor, u8 checkTokusei);
StatusU32 fightFloorGetStatus(void* floor, u16 dataId, u16 status, u16 arg);
u16 fightFloorGetValidFightOutPokemonCount(void* floor, u8 mode, FightOutPokemon* pokemon, u8 fightOut);
u8 fightFloorIsIrekaeFightOutPokemon(void* floor);
u8 fightFloorIsNowEncountOpeningVirtualBattle(void* floor);
u8 fightFloorIsUseFightTimerCommand(void* floor);
u8 fightFloorLoopValidFightOutPokemon(void* floor, void* func, void* data, u8 useAry);
void fightFloorLoopValidFightTrainer(void* floor, void* func, void* data, u8 thread);
u8 fightFloorSetFightResultId(void* floor, u16 resultId);
void fightFloorSetTuusinErrorFightResult(void* floor);
FightOutPokemon* fightFloor_GetAppointPokemonPtr(void* floor);
u32 fightFloor_GetEnvSndId(void* floor);
u32 fightFloor_GetFightKind(void* floor);
u8 fightFloor_GetFightKindGetExpFlag(void* floor);
u8 fightFloor_GetFightKindGetFriendFlag(void* floor);
u8 fightFloor_GetFightKindKeikentihueruFlag(void* floor);
u8 fightFloor_GetFightKindRegulationFlag(void* floor);
u16 fightFloor_GetFightSideFightOutPokemonSideMax(void* floor);
u8 fightFloor_GetFightTypeEntryPokemonNum(void* floor);
u8 fightFloor_GetFightTypeFightoutPokemonNum(void* floor);
u8 fightFloor_GetFightTypeTrainerNum(void* floor);
void fightFloor_SetAppointItemDataId(void* floor, u16 id);
void fightFloor_SetAppointPokemonPtr(void* floor, FightOutPokemon* pokemon);
void fightFloor_SetAttackPokemonFightWazaJoutaiDataId(void* floor, u16 id);
void fightFloor_SetCriticakMsgId(void* floor, u32 value);
void fightFloor_SetIrekaePokemonPtr(void* floor, FightOutPokemon* value);
void fightFloor_SetItemPokemonPtr(void* floor, FightOutPokemon* pokemon);
void fightFloor_SetKizetuPokemonPtr(void* floor, FightOutPokemon* value);
void fightFloor_SetTokuseiPokemonPtr(void* floor, FightOutPokemon* value);
void fightFloor_SetWazakoukaMsgId(void* floor, u32 value);
u16 fightGetFightResultId(void);
void fightMenuAllFightOutPokemonCloseStatusMenu(u8 wait);
void fightMenuAllFightTrainerCloseStatusMenu(u8 wait);
void fightMenuCloseInfoMenu(u8 wait);
void fightMenuFightOutPokemonRenewStatusMenu(FightOutPokemon* p, PCARG(u8, u16) id, bool flag);
void fightMenuFightStatusStartAnimHP(GCuptr menu, GCsptr hp);
u32 fightMenuGetFightOutPokemonPtrToStatusMenuId(FightOutPokemon* p, PCARG(u8, u16) id, bool flag);
u32 fightMenuOpenMsg(u32 msg);
u8 fightMenuWazaKoukaMsg(u32 msg, GCuptr value, u16 item);
u8 fightMenuWazaOutMsg(GCuptr value, u16 waza);
void fightMsgctrlSetValue(s32 id, GCuptr value);
void fightOutPokemonAddFightOutPokemonEnemyDamage(FightOutPokemon* fop, FightOutPokemon* target, u16 damage);
u8 fightOutPokemonCheckMeetEnemyFightPokemon(FightOutPokemon* fop, void* fp);
bool fightOutPokemonCheckValid(FightOutPokemon* fop);
u8 fightOutPokemonCheckWriteJoutaiDataId(FightOutPokemon* fop, u16 id);
void fightOutPokemonCreate(FightOutPokemon* fop, void* fp, void* seq);
u16 fightOutPokemonDoItemSoubi(FightOutPokemon* fop, u16 item, u8 mode, u8 update);
void fightOutPokemonFreeAllSequenceWaza(FightOutPokemon* fop);
s32 fightOutPokemonGetBuffJoutaiDataId(FightOutPokemon* fop, u16 id);
void* fightOutPokemonGetNicknamePtr(FightOutPokemon* fop);
void* fightOutPokemonGetPokemonPtr(FightOutPokemon* fop);
u16 fightOutPokemonGetSoubiItemDataId(FightOutPokemon* fop);
u16 fightOutPokemonGetUseWazaDataId(FightOutPokemon* fop);
u16 fightOutPokemonGetUserFightTargetIdJoutaiDataId(FightOutPokemon* fop, u16 id);
u16 fightOutPokemonGetWazaZokuseiDataId(FightOutPokemon* fop);
u16 fightOutPokemonGetZokuseiDataId(FightOutPokemon* fop, u8 idx);
void fightOutPokemonInit(FightOutPokemon* fop);
void fightOutPokemonInitJoutaiKeep(FightOutPokemon* fop);
u8 fightOutPokemonIsAlly(FightOutPokemon* fop, FightOutPokemon* other);
u8 fightOutPokemonIsGcHeroFightOutPokemon(FightOutPokemon* fop);
u8 fightOutPokemonIsHinsi(FightOutPokemon* fop);
u16 fightOutPokemonIsJoutaiKie(FightOutPokemon* fop);
u8 fightOutPokemonIsUseHensinBuff(FightOutPokemon* fop);
void fightOutPokemonKizetuEffect(FightOutPokemon* fop, u8 mode);
void fightOutPokemonSetBuffJoutaiDataId(FightOutPokemon* fop, u16 id, s32 value);
void fightOutPokemonSetHensinStatusAfterLevelUp(FightOutPokemon* fop);
void fightOutPokemonSetJoutaiMigawariHp(FightOutPokemon* fop, s32 hp);
void fightOutPokemonSetWazaEffectDownFlag(FightOutPokemon* fop, u8 flag);
void fightOutPokemonWriteJoutaiDataId(FightOutPokemon* fop, u16 id, PCARG(u16, u32) value);
u8 fightOutPokemon_GetAbicntAverage(FightOutPokemon* fop);
u8 fightOutPokemon_GetAbicntAvoid(FightOutPokemon* fop);
void* fightOutPokemon_GetFightPokemonPtr(FightOutPokemon* fop);
s16 fightOutPokemon_GetGamanDamageValue(FightOutPokemon* fop);
s16 fightOutPokemon_GetIrekaeTargetEntryId(FightOutPokemon* fop);
u8 fightOutPokemon_GetIrekaetaFlag(FightOutPokemon* fop);
u8 fightOutPokemon_GetItemKoraetaFlag(FightOutPokemon* fop);
s32 fightOutPokemon_GetKaigaraDamageValue(FightOutPokemon* fop);
u8 fightOutPokemon_GetKizetuFlag(FightOutPokemon* fop);
void* fightOutPokemon_GetMotoFightPokemonPtr(FightOutPokemon* fop);
u16 fightOutPokemon_GetMotoWazaDataId(FightOutPokemon* fop);
u8 fightOutPokemon_GetNoPressureFlag(FightOutPokemon* fop);
u8 fightOutPokemon_GetReceivesWazaHiraishinFlag(FightOutPokemon* fop);
u16 fightOutPokemon_GetStockItemDataId(FightOutPokemon* fop);
void fightOutPokemon_SetDamageAtkTargetId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetDamageAtkValue(FightOutPokemon* fop, s16 value);
void fightOutPokemon_SetDamageSpeTargetId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetDamageSpeValue(FightOutPokemon* fop, s16 value);
void fightOutPokemon_SetGamanDamageTargetId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetGamanDamageValue(FightOutPokemon* fop, s16 value);
void fightOutPokemon_SetHitWazaDataId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetHitWazaZokuseiDataId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetIrekaeTargetEntryId(FightOutPokemon* fop, s16 value);
void fightOutPokemon_SetIrekaetaFlag(FightOutPokemon* fop, u8 value);
void fightOutPokemon_SetItemKoraetaFlag(FightOutPokemon* fop, u8 value);
void fightOutPokemon_SetKaigaraDamageValue(FightOutPokemon* fop, u32 value);
void fightOutPokemon_SetKizetuFlag(FightOutPokemon* fop, u8 value);
void fightOutPokemon_SetMyselfDamageAtkTargetId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetMyselfDamageAtkValue(FightOutPokemon* fop, s16 value);
void fightOutPokemon_SetMyselfDamageSpeTargetId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetMyselfDamageSpeValue(FightOutPokemon* fop, s16 value);
void fightOutPokemon_SetOutWazaKoukanaiFlag(FightOutPokemon* fop, u8 value);
void fightOutPokemon_SetPassPpdecFlag(FightOutPokemon* fop, u8 value);
void fightOutPokemon_SetReceivesWazaHiraishinFlag(FightOutPokemon* fop, u8 value);
void fightOutPokemon_SetStockItemDataId(FightOutPokemon* fop, u16 value);
bool fightPokemonCheckFightOut(void* fp);
void fightPokemonGetEffortFromPokemon(void* fp, u8 pokerus, u16 enemyDataId);
void fightPokemonGetFriendFormPokemonFriendFilterId(void* fp, void* out);
u32 fightPokemonGetLevelToExp(void* fp, u8 level);
void* fightPokemonGetNicknamePtr(void* fp);
void* fightPokemonGetPokemonPtr(void* fp);
u16 fightPokemonGetSoubiItemSoubiDataId(void* fp);
void fightPokemonGrowBasisStatus(void* fp, u32 exp);
void fightPokemonInit(void* fp);
u8 fightPokemonIsJoutaiDataId(void* fp, u16 id);
void fightPokemonToMenuLvupStatus(void* fp, void* lvup);
s16 fightPokemon_GetEntryId(void* fp);
u8 fightPokemon_GetHokakuFlag(void* fp);
void* fightPokemon_GetMotoPokemonPtr(void* fp);
void* fightPokemon_GetPokemonBuffPtr(void* fp);
void fightPokemon_SetLevelUpFlag(void* fp, u8 value);
void fightSeqCheckSetHensinBuffToMotoFightPokemon(FightOutPokemon* p, u16 id);
void fightSeqCheckSetHensinBuffToMotoPokemon(FightOutPokemon* p, u16 id);
void fightSeqCheckSetHensinBuffToMotoPokemon2(FightOutPokemon* p, u16 a, s32 b, u8 c);
s32 fightSeqCondChgActTypeToPokemonStatusId(u8 type);
u8 fightSeqFightOutPokemonTokuseiCheckWazaHitBefore(FightOutPokemon* atk, FightOutPokemon* def);
u8 fightSeqIsTenkouHit(u16);
void fightSeqKizetuInit(FightOutPokemon* p);
u8 fightSeqRegulationCheck(u16 param2, u32 param1, u32 param3);
u8 fightSeqRegulationOverTwoCheck(u16 type, u32 elem);
u8 fightSeqRegulationZenmetuCheck(u16 param2);
u8 fightSeqTameWazaCheck(u16 id);
s32 fightSeqWazaDamageCalc(FightOutPokemon*, FightOutPokemon*, FightOutPokemon*, u16, u16, PCARG(u16, s32));
void* fightSeq_GetWazaSeqPtr_u8(u8 idx);
bool fightSideCheckValid(void* side);
u32 fightSideGetFightPokemonNokoriHp(void* side, u16 trainerNum, u16 pokemonNum);
u16 fightSideGetJoutaiUserFightTargetId(void* side, u16 id);
u32 fightSideGetNokoriFightPokemonNum(void* side, u16 trainerNum, u16 pokemonNum);
void* fightSideGetValidFightTrainerPtr(void* side, u16 idx);
void* fightSide_GetFightTrainerPtr(void* side, u16 index);
void fightSide_SetMakibisiCheckFlag(void* side, u8 flag);
void* fightTargetGetPtr(u16 slotType, void* ptr, PCARG(u8, u16) type);
void* fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(u16 slotType, u16 type);
u16 fightTargetGetTragetPtrToRelativeHostSideFightTargetId(void* target, u16 type);
bool fightTimerCommandBlock(void);
void fightTimerCommandInit(void);
void fightTimerCommandStart(void);
void fightTimerCommandTerminate(void);
u8 fightTrainerAiDB_GetParamStoreFlag(u16 id);
u8 fightTrainerCheckCanGetExp(void* trainer);
FightOutPokemon* fightTrainerCheckFightPokemonFightOut(void* trainer, void* fp);
void* fightTrainerCheckTemotiPokemonFightEntry(void* trainer, void* pokemon);
bool fightTrainerCheckValid(void* trainer);
u16 fightTrainerDB_GetAiDataId(u16 id);
void* fightTrainerGetEntryIdToFightPokemonPtr(void* trainer, s16 entryId);
s16 fightTrainerGetFightOutPokemonToTemotiBanme(void* trainer, FightOutPokemon* fo);
void* fightTrainerGetValidFightPokemonPtr(void* trainer, u16 index);
u8 fightTrainerIsGcHero(void* trainer);
u8 fightTrainerIsMineFightPokemon(void* trainer, void* fp);
void* fightTrainerSearchIrekaeFightPokemon(void* trainer, u16* index);
s16 fightTrainerSelectIrekaeFightPokemon(void* trainer, PCARG(u16, u32) a, u32 b, GCuptr c);
void* fightTrainer_GetFightPokemonPtr(u8* t, u16 i);
u16 fightTrainer_GetFightTrainerDataId(u8* t);
void* fightTrainer_GetFightoutPokemonPtr(u8* t, u16 i);
void* fightTrainer_GetHeroPtr(u8* t);
PCARG(GCuptr, void*) fightTrainer_GetSequencePtr(u8* t);
void fightWazaBiosCopy(void* dst, void* src);
u8 fightWazaCheckWriteJoutaiDataId(void* waza, u16 id);
u32 fightWazaDoEffectFunc(PCARG(u16, u32) wazaID, u32 a, u32 b, u32 c);
u8 fightWazaHitKakurituDataBiosGetKake(void* data);
void* fightWazaHitKakurituDataBiosGetPtr(u16 id);
u8 fightWazaHitKakurituDataBiosGetWaru(void* data);
void fightWazaInitJoutai(void* waza);
void fightWazaInitJoutaiDataId(void* waza, u16 id);
bool fightWazaIsHit(void* waza);
u8 fightWazaIsJoutaiDataId(void* waza, u16 id);
u8 fightWazaIsJoutaiSousai(void* waza);
u8 fightWazaIsMix(void* waza);
void fightWazaWriteJoutaiDataId(void* waza, u16 id, u32 value);
void fightWazaWzxTypeFuncMigawari(u16 waza, FightOutPokemon* user, FightOutPokemon* target, u32 a, u32 b);
u8 fightWaza_GetCritical(void* waza);
s32 fightWaza_GetDamage(void* waza);
u8 fightWaza_GetDamageValue(void* waza);
s32 fightWaza_GetHitDamage(void* waza);
u16 fightWaza_GetIryoku(void* waza);
u8 fightWaza_GetKaisuu(void* waza);
u16 fightWaza_GetUseWazaDataId(void* waza);
s8 fightWaza_GetWazaBanme(void* waza);
u16 fightWaza_GetZokusei(void* waza);
void fightWaza_SetDamage(void* waza, s32 value);
void fightWaza_SetHitDamage(void* waza, s32 value);
void fightWaza_SetMotoWazaDataId(void* waza, u16 value);
u8 figthOutPokemonGetLevel(FightOutPokemon* fop);
s32 figthOutPokemonGetSoubiItemBuff(FightOutPokemon* fop);
u32 figthPokemonGetExp(void* fp);
u8 figthPokemonGetLevel(void* fp);
void figthPokemonSetExp(void* fp, u32 exp);
void fn_8014718C(FightOutPokemon* fop, u8 value);
u8 fn_80148688(FightOutPokemon* fop);
StatusU32 heroGetStatus(void* hero, u32 selector, u16 index);
void menuFightStatusStartAnimEXP(s32 id, u32 exp);
s32 menuFightStatusWaitAnimeEXP(s32 id, u8 wait);
s32 menuFightStatusWaitAnimeHP(s32 id, u8 wait);
bool menuIsCheck(s32 menuID);
u8 pokemonCheckInfectPokerus(void* pokemon, u8 checkCured);
u16 pokemonDB_GetGiveExp(u16 id);
PC_ABIL(u8) pokemonDB_GetTokuseiDataId(u16 id, u16 idx);
u8 pokemonDB_GetZokuseiDataId(u16 id, u16 idx);
u8 pokemonGetDarkPokemonLevel(void* pokemon);
StatusU32 pokemonGetStatus(void* ptr, u16 pokemonDataId, u32 kind, u16 index);
void pokemonInit(void* pokemon);
u8 pokemonIsDarkPokemon(void* pokemon);
s8 pokemonSearchWazaDataId(void* pokemon, u16 waza);
u16 pokemon_GetHp(void* poke);
u16 pokemon_GetMaxHp(void* poke);
u16 pokemon_GetPokemonDataId(void* poke);
u16 pokemon_GetPokemonWazaDataId(void* poke, u32 wazaNum);
u8 pokemon_GetPokemonWazaPp(void* poke, u32 wazaNum);
u32 pokemon_GetPoolExp(void* poke);
u8 pokemon_GetSeikaku(void* poke);
u8 pokemon_GetTokuseiFlag(void* poke);
void pokemon_SetHp(void* poke, u16 data);
void pokemon_SetPokemonWazaPp(void* poke, u32 wazaNum, u8 data);
void pokemon_SetPoolExp(void* poke, u32 data);
void soundContinueBGMEX(u32 bgm, u32 time, s32);
u32 soundPauseBGMEX(u32 time, s32);
u8 wazaCheckDarkWaza(u16 wazaID);
u8 wazaDB_GetAddFightKoukaAvg(u16 id);
u8 wazaDB_GetAvg(u16 id);
s16 wazaDB_GetIryoku(u16 id);
u8 wazaDB_GetMajikku(u16 id);
u8 wazaDB_GetMamoru(u16 id);
u32 wazaDB_GetName(u16 id);
u8 wazaDB_GetRangeId(u16 id);
u8 wazaDB_GetYokodori(u16 id);
u8 wazaDB_GetZokuseiDataId(u16 id);
u8 waza_GetZokuseiKindData(u16 id);
u8 zokuseiBiosGetWazaKind(u16 id);

static inline void wsCopyBytes(u8* dst, u8* src, int count) {
    int i;
    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
}

void WS_TYPE_CHECK_NO_HIT(void) {
    fightSeq_GetWazaSeq();
    fightSeqTypeCheck(0, 1, 1, 0, 1);
}

extern u8 fight_seq_wkc_work;
#ifdef __MWERKS__
extern u8 WAZA_Ikari[];
extern u8 WAZA_Melt2[];
extern u8 WAZA_BlankMsg[];
extern u8* WazaEffectTbl[];
#endif
extern "C++" {
static s32 _WsWkcActSubSetStockItem(void* arg, u16 id, void* userData);
static s32 _WsWkcActSubJoutaiMigawari(void* arg, u16 id, void* userData);
}

#define WKC_LOAD_TARGETS()                                                        \
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);                          \
    if (attacker) {                                                               \
        soubi = fightOutPokemonGetSoubiItemSoubiDataId(attacker);                 \
        fw = fightOutPokemon_GetFightWazaPtr(attacker);                           \
        hit = fightWazaIsHit(fw);                                                 \
        waza = fightOutPokemon_GetUseWazaDataId(attacker);                        \
        moto = fightOutPokemon_GetMotoWazaDataId(attacker);                       \
        if (moto == 0xFFFF) seqWaza = 0; else seqWaza = moto;                     \
        zokusei = fightWaza_GetZokusei(fw);                                       \
        range = wazaDB_GetRangeId(waza);                                          \
        seqId = wazaDB_GetSeqId(waza);                                            \
        iryoku = wazaDB_GetIryoku(waza);                                          \
    } else {                                                                      \
        soubi = 0;                                                                \
        fw = 0;                                                                   \
        hit = 0;                                                                  \
        waza = 0;                                                                 \
        moto = 0;                                                                 \
        seqWaza = 0;                                                              \
        zokusei = 9;                                                              \
        range = 1;                                                                \
        seqId = 0;                                                                \
        iryoku = 0;                                                               \
    }                                                                             \
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);                          \
    if (defender) {                                                               \
        atkDamage = fightOutPokemon_GetMyselfDamageAtkValue(defender);            \
        speDamage = fightOutPokemon_GetMyselfDamageSpeValue(defender);            \
    } else {                                                                      \
        atkDamage = 0;                                                            \
        speDamage = 0;                                                            \
    }

extern "C" {
s16 fightOutPokemon_GetMyselfDamageAtkValue(FightOutPokemon* fop);
s16 fightOutPokemon_GetMyselfDamageSpeValue(FightOutPokemon* fop);
void pokemonSetStatus(void* ptr, u16 pokemonDataId, u32 kind, u16 index, u32 value);
void fightSeqFightOutPokemonTokuseiCheckSinkuroDef(void* unused, FightOutPokemon* p);
s32 fightSeqFightOutPokemonTokuseiCheckWazaHitAfter(FightOutPokemon* attacker, FightOutPokemon* defender);
void fightSeqFightOutPokemonTokuseiCheckWazaHitAfterAll(void);
void fightSeqFightOutPokemonTokuseiCheckSinkuroAtk(FightOutPokemon* p, FightOutPokemon* q);
void fightOutPokemonSetIdBuffJoutaiDataId(FightOutPokemon* fop, u16 id, u16 value);
void fightSeqSoubiItemCheckWazaHitAfterAll(void);
s32 fightSeqSoubiItemCheckWazaHitAfter(FightOutPokemon* attacker, FightOutPokemon* defender);
void fightOutPokemonSetVisibility(FightOutPokemon* fop, u8 visible);
void Sequence_SetStatus(Sequence* seq, u32 status);
u8 fightOutPokemonCheckNoAttackFlag(FightOutPokemon* fop);
void fightOutPokemonInitJoutaiKie(FightOutPokemon* fop);
void fightOutPokemon_SetVanishoffFlag(FightOutPokemon* fop, u8 value);
void fightSeqVanishOff(FightOutPokemon* p);
u8 fightOutPokemon_GetVanishoffFlag(FightOutPokemon* fop);
void fightFloorReplaceFightOutPokemonAttackToDefense(void* floor);
void fightOutPokemon_SetSketchWazaDataId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetLastSelectWazaDataId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetLastUseWazaDataId(FightOutPokemon* fop, u16 value);
void fightOutPokemon_SetLastReceiveWazaTargetDataId(FightOutPokemon* fop, u16 value);
u8 wazaDB_GetOumugaesi(u16 id);
void fightOutPokemonSetOumuWazaDataId(FightOutPokemon* fop, FightOutPokemon* target, u16 waza);
u8 fightOutPokemon_GetTameWazaFlag(FightOutPokemon* fop);
void fightFloor_SetDefPokemonAndAtkFightWazaTargetId(void* floor, FightOutPokemon* pokemon);

u16 fightOutPokemonGetIdBuffJoutaiDataId(FightOutPokemon* fop, u16 id);
void WS_WKC_ACT(void) {
    u16 type = (u8)fightFloor_GetFightType(0);
    u32 soubi;
    u16 zokusei;
    u16 waza;
    u16 seqId;
    u16 moto;
    void* fw;
    u8 mode;
    u8 range;
    u8 done;
    bool hit;
    s16 atkDamage;
    s16 speDamage;
    u16 iryoku;
    u16 seqWaza;
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    u8 stopAt;
    u8* seq;

    done = 0;
    seq = (u8*)fightSeq_GetWazaSeq();
    mode = seq[1];
    stopAt = seq[2];
    WKC_LOAD_TARGETS();
    for (;;) {
        switch (fight_seq_wkc_work) {
        case 0:
            if (fightOutPokemonIsJoutaiDataId(defender, 0x13) == 1 && fightOutPokemonCheckFightOut(defender) == 1 &&
                attacker != defender && fightOutPokemonIsAlly(attacker, defender) == 0 && hit == 1 &&
                (atkDamage != 0 || speDamage != 0) && iryoku != 0) {
                s32 id = fightSeqCondChgActTypeToPokemonStatusId(1);
                s8 stat = pokemonGetStatus(defender, 0, id, 0);
                if (stat < 12) {
                    pokemonSetStatus(defender, 0, id, 0, (s8)(stat + 1));
                    fightSeq_CallWazaSeq(WAZA_Ikari);
                    done = 1;
                }
            }
            fight_seq_wkc_work++;
            break;
        case 1:
            if (fightOutPokemonIsJoutaiDataId(defender, 7) == 1 && fightOutPokemonCheckFightOut(defender) == 1 &&
                attacker != defender && fightOutPokemon_GetMyselfDamageSpeValue(defender) != 0 && fightWazaIsHit(fw) == 1 &&
                wazaDB_GetZokuseiDataId(waza) == 0xA) {
                fightOutPokemonInitJoutaiDataId(defender, 7);
                fightSeqCheckSetHensinBuffToMotoPokemon(defender, 0x7C);
                fightSeq_CallWazaSeq(WAZA_Melt2);
                done = 1;
            }
            fight_seq_wkc_work++;
            break;
        case 2:
            fightSeqFightOutPokemonTokuseiCheckSinkuroDef(attacker, defender);
            fight_seq_wkc_work++;
            break;
        case 3:
            if ((u8)fightSeqFightOutPokemonTokuseiCheckWazaHitAfter(attacker, defender) != 0) {
                done = 1;
            }
            fight_seq_wkc_work++;
            break;
        case 4:
            fightSeqFightOutPokemonTokuseiCheckWazaHitAfterAll();
            fight_seq_wkc_work++;
            break;
        case 5:
            fightSeqFightOutPokemonTokuseiCheckSinkuroAtk(attacker, defender);
            fight_seq_wkc_work++;
            break;
        case 6:
            if ((ServerStatusFlag & 0x02000000) && (u16)soubi == 0x1D && moto != 0xA5 &&
                fightOutPokemonCheckWriteJoutaiDataId(attacker, 0x36) == 2) {
                if (moto == 0xE2 && fightWazaIsJoutaiDataId(fw, 0x45) == 1) {
                    fight_seq_wkc_work++;
                    break;
                }
                fightOutPokemonWriteJoutaiDataId(attacker, 0x36, 0);
                fightOutPokemonSetIdBuffJoutaiDataId(attacker, 0x36, moto);
            }
            if (fightOutPokemonIsJoutaiDataId(attacker, 0x36) == 1) {
                u16 lock = fightOutPokemonGetIdBuffJoutaiDataId(attacker, 0x36);
                if (pokemonSearchWazaDataId(fightOutPokemonGetPokemonPtr(attacker), lock) < 0) {
                    fightOutPokemonInitJoutaiDataId(attacker, 0x36);
                }
            }
            fight_seq_wkc_work++;
            break;
        case 7:
            fightFloorLoopValidFightOutPokemon(0, (void*)_WsWkcActSubSetStockItem, 0, 0);
            fight_seq_wkc_work++;
            break;
        case 8:
            fightSeqSoubiItemCheckWazaHitAfterAll();
            fight_seq_wkc_work++;
            break;
        case 9:
            fightSeqSoubiItemCheckWazaHitAfter(attacker, defender);
            fight_seq_wkc_work++;
            break;
        case 10:
            if (fightOutPokemonCheckFightOut(attacker) == 1) {
                u16 kie = fightOutPokemonIsJoutaiKie(attacker);
                if (kie != 0) {
                    if (kie != 0x1F) {
                        fightOutPokemonSetVisibility(attacker, 0);
                    } else {
                        Sequence_SetStatus(fightOutPokemon_GetSequencePtr(attacker), 3);
                    }
                }
            }
            fight_seq_wkc_work++;
            break;
        case 11:
            if (fightOutPokemonCheckFightOut(attacker) == 1 &&
                (hit == 0 || fightOutPokemonIsJoutaiKie(attacker) == 0 || fightOutPokemonCheckNoAttackFlag(attacker) == 1)) {
                fightOutPokemonInitJoutaiKie(attacker);
                if (waza != 0x39 && waza != 0x14A) {
                    fightOutPokemon_SetVanishoffFlag(attacker, 1);
                    fightSeqVanishOff(attacker);
                }
            }
            fight_seq_wkc_work++;
            break;
        case 12:
            if (fightOutPokemonCheckFightOut(defender) == 1 && fightOutPokemon_GetVanishoffFlag(defender) == 0 &&
                fightOutPokemonIsJoutaiKie(defender) == 0) {
                fightSeqVanishOff(defender);
            }
            fight_seq_wkc_work++;
            break;
        case 13:
            fightFloorLoopValidFightOutPokemon(0, (void*)_WsWkcActSubJoutaiMigawari, 0, 0);
            fight_seq_wkc_work++;
            break;
        case 14:
            if (ServerStatusFlag & 0x1000) {
                fightFloorReplaceFightOutPokemonAttackToDefense(0);
                ServerStatusFlag &= ~0x1000;
                WKC_LOAD_TARGETS();
            }
            if (wazaDB_GetSeqId(seqWaza) != 0x7F || (wazaDB_GetSeqId(seqWaza) == 0x7F && hit == 0)) {
                fightOutPokemon_SetSketchWazaDataId(attacker, moto);
            }
            if (fightOutPokemonCheckFightOut(attacker) == 1 && wazaDB_GetSeqId(seqWaza) != 0x7F) {
                if (ServerStatusFlag & 0x02000000) {
                    fightOutPokemon_SetLastSelectWazaDataId(attacker, moto);
                    fightOutPokemon_SetLastUseWazaDataId(attacker, waza);
                } else {
                    fightOutPokemon_SetLastSelectWazaDataId(attacker, 0xFFFF);
                    fightOutPokemon_SetLastUseWazaDataId(attacker, 0xFFFF);
                }
                if (fightOutPokemonCheckFightOut(defender) == 1) {
                    fightOutPokemon_SetLastReceiveWazaTargetDataId(
                        defender, fightTargetGetTragetPtrToRelativeHostSideFightTargetId(attacker, type));
                }
                if ((ServerStatusFlag & 0x02000000) && hit == 1) {
                    if (moto == 0xFFFF) {
                        fightOutPokemon_SetHitWazaDataId(defender, moto);
                    } else {
                        fightOutPokemon_SetHitWazaDataId(defender, waza);
                        fightOutPokemon_SetHitWazaZokuseiDataId(defender, zokusei);
                    }
                } else {
                    fightOutPokemon_SetHitWazaDataId(defender, 0xFFFF);
                }
            }
            fight_seq_wkc_work++;
            break;
        case 15:
            if (fightOutPokemonCheckValid(attacker) == 1 && XG_CONST(0, wazaDB_GetOumugaesi(seqWaza)) == 1 &&
                (ServerStatusFlag & 0x02000000) && attacker != defender && fightOutPokemonCheckValid(defender) == 1 && hit == 1) {
                fightOutPokemonSetOumuWazaDataId(defender, attacker, moto);
            }
            fight_seq_wkc_work++;
            break;
        case 16:
            if (!(ServerStatusFlag & 0x80000) && fightFloor_GetFightSideFightOutPokemonSideMax(0) >= 2 &&
                fightOutPokemon_GetTameWazaFlag(attacker) == 0 && range == 4 && !(ServerStatusFlag & 0x200)) {
                FightOutPokemon* next = fightTargetGetPtrAsNowFightType(0xE, defender);
                if (fightOutPokemonCheckFightOut(next) == 1) {
                    fightFloor_SetDefPokemonAndAtkFightWazaTargetId(0, next);
                    fightSeqLoopInitAct(fw);
                    ServerStatusFlag |= 0x200;
                    fight_seq_wkc_work = 0;
                    fightSeq_CallWazaSeq(WAZA_BlankMsg);
                    fightSeq_JumpWazaSeq(WazaEffectTbl[seqId]);
                    return;
                }
                ServerStatusFlag |= 0x200;
            }
            fight_seq_wkc_work++;
            break;
        case 17:
            if (mode == 0) {
                fightMenuAllFightTrainerCloseStatusMenu(0);
                fightMenuAllFightOutPokemonCloseStatusMenu(0);
                fightMenuCloseMsg();
            }
            break;
        }
        if (mode == 1 && done == 0) {
            fight_seq_wkc_work = 0x11;
        }
        if (mode == 2 && stopAt == fight_seq_wkc_work) {
            fight_seq_wkc_work = 0x11;
        }
        if (fight_seq_wkc_work == 0x11 || done != 0) {
            break;
        }
    }
    if (fight_seq_wkc_work == 0x11 && done == 0) {
        fightSeq_NextWazaSeq(3);
    }
}
extern "C++" {

static s32 _WsWkcActSubJoutaiMigawari(void* pokemon, u16 id, void* user) {
    FightOutPokemon* p = (FightOutPokemon*)pokemon;
    if (fightOutPokemonIsJoutaiDataId(p, 0x14) == 1 && fightOutPokemonGetJoutaiMigawariHp(p) <= 0) {
        fightOutPokemonInitJoutaiDataId(p, 0x14);
    }
    return 1;
}

static s32 _WsWkcActSubSetStockItem(void* pokemon, u16 id, void* user) {
    FightOutPokemon* p = (FightOutPokemon*)pokemon;
    u16 item = fightOutPokemon_GetStockItemDataId(p);
    if (item != 0) {
        fightOutPokemonDoItemSoubi(p, item, 1, 0);
        fightOutPokemon_SetStockItemDataId(p, 0);
        fightSeqCheckSetHensinBuffToMotoPokemon(p, 0x82);
    }
    return 1;
}
extern "C" {

extern u8 fight_seq_cond_chg_multi;
extern "C++" {
static void _fightSeqStatusUpDownEffect(u16 kind, u8 target);
}
extern "C" {
void WS_COND_CHG_BIT_CHECK(void) {
    int big;
    u8* seq;
    FightOutPokemon* p;
    void* side;
    u8 kind = 0;
    u16 effect = 0;
    int hits = 0;
    seq = (u8*)fightSeq_GetWazaSeq();
    p = fightTargetGetPtrAsNowFightType(seq[1], 0);
    side = fightTargetGetPtrAsNowFightType(2, p);
    u32 tokusei = fightOutPokemonGetTokuseiDataId(p);
    u8 flags = seq[3];
    u8 bits = seq[2];
    int multi;
    if (flags & 1) {
        big = flags & 2;
        u16 base = 0x15;
        if (big) {
            base = 0x2D;
        }
        for (; bits != 0; kind++, bits = (u8)(bits >> 1)) {
            if (bits & 1) {
                u8 stat;
                u32 id;
                id = fightSeqCondChgActTypeToPokemonStatusId(kind);
                stat = pokemonGetStatus(p, 0, id, 0);
                if (flags & 8) {
                    if (stat != 0) {
                        hits++;
                        effect = base + kind;
                    }
                } else if (XG_CONST(0, fightSideIsJoutaiDataId(side, 0x4C)) == 0 && (u16)tokusei != 0x1D && (u16)tokusei != 0x49 &&
                           ((u16)tokusei != 0x33 || (u16)id != 0xEB) && ((u16)tokusei != 0x34 || (u16)id != 0xE6) && stat != 0) {
                    hits++;
                    effect = kind;
                    effect = base + effect;
                }
            }
        }
        if (hits > 1) {
            if (big) {
                effect = 0x3A;
            } else {
                effect = 0x39;
            }
        }
    } else {
        big = flags & 2;
        u16 base = 0xE;
        if (big) {
            base = 0x26;
        }
        for (; bits != 0; kind++, bits = (u8)(bits >> 1)) {
            if ((bits & 1) && (u8)pokemonGetStatus(p, 0, fightSeqCondChgActTypeToPokemonStatusId(kind), 0) < 12) {
                hits++;
                effect = base + kind;
            }
        }
        if (hits > 1) {
            if (big) {
                effect = 0x38;
            } else {
                effect = 0x37;
            }
        }
    }
    multi = (flags & 4);
    if (multi && hits < 2) {
        fightSeq_NextWazaSeq(4);
        return;
    }
    if (hits != 0 && fight_seq_cond_chg_multi == 0) {
        _fightSeqStatusUpDownEffect(effect, seq[1]);
        if (multi && hits > 1) {
            fight_seq_cond_chg_multi = 1;
        }
        fightSeq_NextWazaSeq(4);
        return;
    }
    fightSeq_NextWazaSeq(4);
}
}
extern "C++" {

extern "C" {
void fightSeqFightOutPokemonEffect(u16 id, FightOutPokemon* fop, u8 wait, u8 openMenu);
}
extern "C++" {
static void _fightSeqStatusUpDownEffect(u16 kind, u8 target) {
    FightOutPokemon* p = fightTargetGetPtrAsNowFightType(target, 0);
    if (kind == 0x37 || kind == 0x38) {
        fightSeqFightOutPokemonEffect(0x2C, p, 0, 1);
    } else if (kind == 0x39 || kind == 0x3A) {
        fightSeqFightOutPokemonEffect(0x3C, p, 0, 1);
    } else {
        switch (kind) {
        case 0xF:
        case 0x12:
        case 0x27:
        case 0x2A:
            fightSeqFightOutPokemonEffect(0x26, p, 0, 1);
            break;
        case 0x10:
        case 0x13:
        case 0x15:
        case 0x28:
        case 0x2B:
        case 0x2D:
            fightSeqFightOutPokemonEffect(0x28, p, 0, 1);
            break;
        case 0x11:
        case 0x29:
            fightSeqFightOutPokemonEffect(0x2A, p, 0, 1);
            break;
        case 0x14:
        case 0x2C:
            fightSeqFightOutPokemonEffect(0x2C, p, 0, 1);
            break;
        case 0x16:
        case 0x19:
        case 0x2E:
        case 0x31:
            fightSeqFightOutPokemonEffect(0x27, p, 0, 1);
            break;
        case 0x17:
        case 0x1A:
        case 0x1C:
        case 0x2F:
        case 0x32:
        case 0x34:
            fightSeqFightOutPokemonEffect(0x29, p, 0, 1);
            break;
        case 0x18:
        case 0x30:
            fightSeqFightOutPokemonEffect(0x2B, p, 0, 1);
            break;
        case 0x1B:
        case 0x33:
            fightSeqFightOutPokemonEffect(0x3C, p, 0, 1);
            break;
        }
    }
}
}
extern "C" {

void WS_COND_CHG_WORK_SET(void) {
    s32 base = 0;
    u8 packed;
    int v;
    fightSeq_GetWazaSeq();
    packed = UserWork[0x1601e];
#ifndef __MWERKS__
    if (PortXD_IsXG()) {
        u32 hi = packed & 0xF0;
        if (hi == 0x10) {
            base = 0xF;
        } else if (hi == 0x90) {
            base = 0x16;
        } else if (hi > 0x90) {
            base = 0x2E;
        } else if (hi >= 0x20) {
            base = 0x27;
        }
    } else
#endif
    switch (packed & 0xF0) {
    case 0x10:
        base = 0xF;
        break;
    case 0x20:
        base = 0x27;
        break;
    case 0x90:
        base = 0x16;
        break;
    case 0xA0:
        base = 0x2E;
        break;
    }
    s32 low = (packed & 0xF) - 1;
    v = low;
    v = base + v;
    UserWork[0x160a4] = v;
    UserWork[0x160a5] = 0;
    fightSeq_NextWazaSeq(1);
}

extern "C++" {
static u16 _fightSeqFightEffectStatusUpDown(u8 effect, u8 kind);
}
extern "C" {
void fightOutPokemonLoadWazaEffect(FightOutPokemon* fop, u16 waza, u8 kind, u8 flag);
}
extern "C" {
struct FightTargetData;
}
extern "C" {
FightTargetData* fightTargetDataBiosGetPtr(u16 index);
}
extern "C" {
void* fightTargetDataBiosGetBuff(FightTargetData* data);
}
extern "C" {
void fightOutPokemonWazaEffect(FightOutPokemon* fop, PCARG(u16, s32) waza, s32 b, u8 close, void* buff);
}
extern "C" {
Sequence* fightOutPokemonCreateSequence(FightOutPokemon* fop, u16 tenki, s8 rare);
}
extern "C" {
void battleGridReplacePokemon(Sequence* oldSeq, Sequence* newSeq);
}
extern "C" {
void battleGridUpdate(void);
}
extern "C" {
void fightOutPokemon_SetSequencePtr(FightOutPokemon* fop, Sequence* value);
}
extern "C" {
void Sequence_Free(void*);
}
void fightSeqFightEffect(u8 side, u32 effect, u16 arg) {
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    FightOutPokemon* p;
    u8 type;
    type = fightFloor_GetFightType(0);
    p = fightTargetGetPtrAsNowFightType(side, 0);
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    u8 kind = UserWork[0x1601E] & 0xF;
    u8 amount = UserWork[0x1601E] & 0xF0;
    if (effect == 0x11 || (u32)(effect - 1) <= 1 || effect == 0x1A) {
        if (effect == 1) {
            u16 id;
            if (ServerWork) {
                if (ServerWork[3] != 0) {
                    switch (ServerWork[3]) {
                    case 15:
                    case 18:
                        id = 0x26;
                        break;
                    case 16:
                    case 19:
                    case 21:
                        id = 0x28;
                        break;
                    case 17:
                        id = 0x2A;
                        break;
                    case 20:
                        id = 0x2C;
                        break;
                    case 22:
                    case 25:
                        id = 0x27;
                        break;
                    case 23:
                    case 26:
                    case 28:
                        id = 0x29;
                        break;
                    case 24:
                        id = 0x2B;
                        break;
                    case 27:
                        id = 0x3C;
                        break;
                    default:
                        id = _fightSeqFightEffectStatusUpDown(amount, kind);
                        break;
                    }
                } else {
                    id = _fightSeqFightEffectStatusUpDown(amount, kind);
                }
            } else {
                id = _fightSeqFightEffectStatusUpDown(amount, kind);
            }
            fightSeqFightOutPokemonEffect(id, p, 0, 1);
        }
        if (effect == 0x1A) {
            fightSeqFightOutPokemonEffect(0x2D, p, 0, 1);
        }
        if (effect == 0x11) {
            fightOutPokemonLoadWazaEffect(p, 0x121, 1, 0);
            fightOutPokemonLoadWazaEffect(attacker, 0x121, 2, 0);
            fightOutPokemonWazaEffect(p, 0x121, 1, 1, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
            fightOutPokemonWazaEffect(attacker, 0x121, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x12)));
        }
        if (effect == 2) {
            fightWazaWzxTypeFuncMigawari(0xA4, p, p, 0, 0);
        }
        return;
    }
    if (ServerStatusFlag & 0x80) {
        fightSeq_CallWazaSeq(WAZA_Wait);
        return;
    }
    if ((effect - 0xA) <= 3 || effect == 0x25 || (u32)(effect - 0x20) <= 2 || effect == 0x1E) {
        if (effect == 0xA) {
            fightOutPokemonLoadWazaEffect(p, 0xF0, 1, 0);
            fightOutPokemonWazaEffect(p, 0xF0, 1, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0xB) {
            fightOutPokemonLoadWazaEffect(p, 0xF1, 1, 0);
            fightOutPokemonWazaEffect(p, 0xF1, 1, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0xC) {
            fightOutPokemonLoadWazaEffect(p, 0xC9, 2, 0);
            fightOutPokemonWazaEffect(p, 0xC9, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0xD) {
            fightOutPokemonLoadWazaEffect(p, 0x102, 2, 0);
            fightOutPokemonWazaEffect(p, 0x102, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0x25) {
            fightOutPokemonLoadWazaEffect(p, 0x16F, 2, 0);
            fightOutPokemonWazaEffect(p, 0x16F, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0x20) {
            fightOutPokemonLoadWazaEffect(p, 0xF0, 1, 0);
            fightOutPokemonWazaEffect(p, 0xF0, 1, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0x22) {
            fightOutPokemonLoadWazaEffect(p, 0xC9, 1, 0);
            fightOutPokemonWazaEffect(p, 0xC9, 1, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0x21) {
            fightOutPokemonLoadWazaEffect(p, 0xF1, 1, 0);
            fightOutPokemonWazaEffect(p, 0xF1, 1, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (effect == 0x1E) {
            if (fightFloorGetNowTenkouDataId(0, 0) == 2) {
                fightSeqFightOutPokemonEffect(0x80, p, 0, 0);
            } else if (fightFloorGetNowTenkouDataId(0, 0) == 1) {
                fightSeqFightOutPokemonEffect(0x7F, p, 0, 0);
            } else if (fightFloorGetNowTenkouDataId(0, 0) == 3) {
                fightSeqFightOutPokemonEffect(0x7E, p, 0, 0);
            } else if (fightFloorGetNowTenkouDataId(0, 0) == 4) {
                fightSeqFightOutPokemonEffect(0x7D, p, 0, 0);
            } else if (fightFloorGetNowTenkouDataId(0, 0) == 5) {
                fightSeqFightOutPokemonEffect(0xDC, p, 0, 0);
            } else {
                fightSeqFightOutPokemonEffect(0x9D, p, 0, 0);
            }
        }
        return;
    }
    if (effect == 0x17) {
        fightSeqFightOutPokemonEffect(0x57, p, 0, 1);
    }
    if (effect == 0x1F) {
        fightSeqFightOutPokemonEffect(0x9D, p, 0, 0);
    }
    if (effect == 0x18) {
        fightSeqFightOutPokemonEffect(0x58, p, 0, 1);
    }
    if (effect == 0x23) {
        fightSeqFightOutPokemonEffect(0xA3, p, 0, 1);
    }
    if (effect == 0x24) {
        fightSeqFightOutPokemonEffect(0xD8, p, 0, 1);
    }
    if (effect == 0x19) {
        fightOutPokemonLoadWazaEffect(p, 1, 2, 0);
        fightOutPokemonWazaEffect(p, 1, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x12)));
    }
    if (effect == 0xE) {
        fightSeqFightOutPokemonEffect(0x38, p, 0, 1);
    }
    if (effect == 0x16) {
        fightOutPokemonLoadWazaEffect(p, 0x111, 3, 0);
        fightOutPokemonWazaEffect(p, 0x111, 3, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
    }
    if (effect == 0x12) {
        fightOutPokemonLoadWazaEffect(p, 0xF8, 2, 0);
        fightOutPokemonWazaEffect(p, 0xF8, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x12)));
    }
    if (effect == 0x13) {
        fightOutPokemonLoadWazaEffect(defender, 0x161, 2, 0);
        fightOutPokemonWazaEffect(defender, 0x161, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x12)));
    }
    if (effect == 0x15) {
        fightSeqFightOutPokemonEffect(0x3B, p, 0, 1);
    }
    if (effect == 0x7) {
        fightSeqFightOutPokemonEffect(0x39, p, 0, 1);
    }
    if (effect == 0x1B) {
        fightSeqFightOutPokemonEffect(0x32, p, 0, 1);
    }
    if (effect == 0x1C) {
        fightOutPokemonLoadWazaEffect(p, 0x36, 3, 0);
        fightOutPokemonWazaEffect(p, 0x36, 3, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
    }
    if (effect == 0x1D) {
        fightOutPokemonLoadWazaEffect(p, 0x74, 3, 0);
        fightOutPokemonWazaEffect(p, 0x74, 3, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
    }
    if (effect == 9) {
        fightSeqFightOutPokemonEffect(0x86, p, 0, 1);
    }
    if (effect == 6) {
        u16 id = fightOutPokemonGetIdBuffJoutaiDataId(p, 0xE);
        fightOutPokemonLoadWazaEffect(p, id, 2, 0);
        fightOutPokemonWazaEffect(p, id, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x12)));
    }
    if (effect == 0x10) {
        if (fightOutPokemon_GetUseWazaDataId(p) == 0x157) {
            fightOutPokemonLoadWazaEffect(p, 0x157, 3, 0);
            fightOutPokemonWazaEffect(p, 0x157, 3, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
        if (fightOutPokemon_GetUseWazaDataId(p) == 0xA8) {
            fightOutPokemonLoadWazaEffect(p, 0xA8, 3, 0);
            fightOutPokemonWazaEffect(p, 0xA8, 3, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
        }
    }
    if (effect == 0) {
        u32 tenki = fightFloorGetNowTenkouDataId(0, 1);
        Sequence* oldSeq = fightOutPokemon_GetSequencePtr(p);
        Sequence* newSeq = fightOutPokemonCreateSequence(p, tenki, -1);
        u16 id;
        switch (tenki) {
        case 1:
            id = 0x84;
            break;
        case 2:
            id = 0x85;
            break;
        case 4:
            id = 0x82;
            break;
        case 3:
        default:
            id = 0x83;
            break;
        }
        Sequence_LoadWaza(oldSeq, 0x81, 4, 0);
        Sequence_LoadWaza(newSeq, id, 4, 0);
        fightMenuFightOutPokemonOpenStatusMenu(p, type, 1);
        fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, p, type, 0, 1);
        fightSeqFightOutPokemonEffect(0x81, p, 1, 0);
        battleGridReplacePokemon(oldSeq, newSeq);
        battleGridUpdate();
        fightOutPokemon_SetSequencePtr(p, newSeq);
        fightSeqFightOutPokemonEffect(id, p, 0, 0);
        Sequence_Free(oldSeq);
    }
    if (effect == 0x14) {
        fightOutPokemonLoadWazaEffect(p, 0x75, 3, 0);
        fightOutPokemonWazaEffect(p, 0x75, 3, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
    }
    if (effect == 0x26) {
        fightOutPokemonLoadWazaEffect(p, 0x164, 2, 0);
        fightOutPokemonWazaEffect(p, 0x164, 2, 0, fightTargetDataBiosGetBuff(fightTargetDataBiosGetPtr(0x11)));
    }
}
extern "C++" {

static u16 _fightSeqFightEffectStatusUpDown(u8 effect, u8 kind) {
    u8 dir;
    u16 result;
#ifndef __MWERKS__
    result = effect;
#endif
#ifndef __MWERKS__
    if (PortXD_IsXG() && effect >= 0x20 && effect < 0x90) {
        dir = 1;
    } else
#endif
    switch (effect) {
    case 0x10:
        dir = 1;
        break;
    case 0x20:
        dir = 1;
        break;
    case 0x90:
        dir = 0;
        break;
    case 0xA0:
        dir = 0;
        break;
    }
    if (kind == 1 || kind == 4) {
        if (dir == 1) {
            result = 0x26;
        } else {
            result = 0x27;
        }
    }
    if (kind == 2 || kind == 5 || kind == 7) {
        if (dir == 1) {
            result = 0x28;
        } else {
            result = 0x29;
        }
    }
    if (kind == 3) {
        if (dir == 1) {
            result = 0x2A;
        } else {
            result = 0x2B;
        }
    }
    if (kind == 6) {
        if (dir == 1) {
            result = 0x2C;
        } else {
            result = 0x3C;
        }
    }
    return result;
}
extern "C" {

void fightSeqFightOutPokemonEffect(u16 id, FightOutPokemon* fop, u8 wait, u8 openMenu) {
    WazaSequence* waza;
    u8 type = fightFloor_GetFightType(0);
    Sequence* seq = fightOutPokemon_GetSequencePtr(fop);
    if (seq != 0) {
        waza = Sequence_LoadWaza(seq, id, 4, 0);
        if (waza != 0) {
            WazaSequence_Start(waza, 1);
            if (openMenu == 1) {
                fightMenuFightOutPokemonOpenStatusMenu(fop, type, 1);
                fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, fop, type, 0, 1);
            }
            if (wait == 1) {
                while (WazaSequence_IsActive(waza)) {
                    GSthreadSwitch();
                }
                WazaSequence_Free(waza);
                if (openMenu == 1) {
                    fightMenuFightOutPokemonCloseStatusMenu(fop, type, 0);
                }
            }
        }
    }
}

#ifdef __MWERKS__
static inline void* wsResolve(void* a) {
    u32 v = (u32)a;
    if ((v & 0xFF000000) == 0xFF000000) {
        return UserWork + (v & 0xFFFFFF);
    }
    return a;
}
#else
extern "C++" {
static inline void* wsResolveGC(u32 v) {
    if ((v & 0xFF000000) == 0xFF000000) {
        return UserWork + (v & 0xFFFFFF);
    }
    return PortXD_GameAddress(v);
}
template <class T> static inline void* wsResolve(const ws_tptr<T>& f) { return wsResolveGC(f.gc()); }
static inline void* wsResolve(const ws_ptr& f) { return wsResolveGC(f.gc()); }
}
#endif
void WS_FIGHT_EFFECT2(void) {
    WsFightEffect2Cmd* cmd = (WsFightEffect2Cmd*)fightSeq_GetWazaSeq();
    u8* e;
    u8 effect;
    volatile u16* a;
    u32 arg;
    fightTargetGetPtrAsNowFightType(cmd->side, 0);
    e = (u8*)wsResolve(cmd->effect);
    if (e != 0) {
        effect = *e;
    } else {
        effect = 0;
    }
    a = cmd->arg;
    if (a != 0) {
        arg = *a;
    } else {
        arg = 0;
    }
#ifndef __MWERKS__
    if (PortXD_IsXG() && (effect == 0xC || effect == 0xD || effect == 0x25)) {
        fightSeq_NextWazaSeq(10);
        return;
    }
#endif
    fightSeqFightEffect(cmd->side, effect, arg);
    fightSeq_NextWazaSeq(10);
}

void WS_FIGHT_EFFECT(void) {
    WsFightEffectCmd* cmd = (WsFightEffectCmd*)fightSeq_GetWazaSeq();
    u16* p;
    u32 v;
    fightTargetGetPtrAsNowFightType(cmd->side, 0);
    p = (u16*)wsResolve(cmd->arg);
    if (p != 0) {
        v = *p;
    } else {
        v = 0;
    }
    fightSeqFightEffect(cmd->side, cmd->effect, v);
    fightSeq_NextWazaSeq(7);
}

void WS_ALERTEND(void) { ActionSeqNo = 2; }

void WS_SPEABI_HAVE_CHECK(void) {
    WsSpeabiHaveCmd* cmd = (WsSpeabiHaveCmd*)fightSeq_GetWazaSeq();
    if (fightFloorGetFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(0, cmd->side, 0, 0, 0) != 0) {
        fightSeq_JumpWazaSeq(cmd->jump);
        return;
    }
    fightSeq_NextWazaSeq(6);
}

void WS_MONS_TYPE(void) {
    WsMonsCmd* cmd = (WsMonsCmd*)fightSeq_GetWazaSeq();
    FightOutPokemon* pokemon = fightTargetGetPtrAsNowFightType(cmd->side, 0);
    if (fightOutPokemonIsZokuseiDataId(pokemon, cmd->type) == 1) {
        fightSeq_JumpWazaSeq(cmd->jump);
        return;
    }
    fightSeq_NextWazaSeq(7);
}
}
}
}
}
}
}
}
#undef WKC_LOAD_TARGETS

void WS_GOSUB(void) {
    fightSeq_CallWazaSeq((void*)((WsArg32Cmd*)fightSeq_GetWazaSeq())->arg);
    fightSeq_NextWazaSeq(5);
}

void WS_SPEABIEND(void) { ActionSeqNo = 2; }

void WS_SEQEND(void) { ActionSeqNo = 1; }

void WS_WAZAEND(void) { ActionSeqNo = 1; }

void WS_SEQRET(void) { ActionSeqNo = 2; }

void WS_HP_GAUGE_REDRAW(void) {
    fightSeq_GetWazaSeq();
    fightSeq_NextWazaSeq(2);
}

void WS_CLIENT_BIT_WAIT(void) {
    fightSeq_GetWazaSeq();
    fightSeq_NextWazaSeq(1);
}

void WS_WAIT(void) {
    fightMainWaitFrame(((WsArg16Cmd*)fightSeq_GetWazaSeq())->arg);
    fightSeq_NextWazaSeq(3);
}

void WS_RESET32BIT(void) {
    WsBit32Cmd* cmd = (WsBit32Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr &= cmd->value ^ 0xFFFFFFFF;
    fightSeq_NextWazaSeq(9);
}

void WS_RESET16BIT(void) {
    WsBit16Cmd* cmd = (WsBit16Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr &= cmd->value ^ 0xFFFF;
    fightSeq_NextWazaSeq(7);
}

void WS_RESET8BIT(void) {
    WsBit8Cmd* cmd = (WsBit8Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr &= cmd->value ^ 0xFF;
    fightSeq_NextWazaSeq(6);
}

void WS_SET32BIT(void) {
    WsBit32Cmd* cmd = (WsBit32Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr |= cmd->value;
    fightSeq_NextWazaSeq(9);
}

void WS_SET16BIT(void) {
    WsBit16Cmd* cmd = (WsBit16Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr |= cmd->value;
    fightSeq_NextWazaSeq(7);
}

void WS_SET8BIT(void) {
    WsBit8Cmd* cmd = (WsBit8Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr |= cmd->value;
    fightSeq_NextWazaSeq(6);
}

void WS_SETWORKOFS(void) {
    WsSetWorkOfsCmd* cmd = (WsSetWorkOfsCmd*)fightSeq_GetWazaSeq();
    int count = cmd->count;
    u8* dst = cmd->dst;
    int i;
    u8* table = cmd->table;
    u8* ofs = cmd->ofs;
    for (i = 0; i < count; i++) {
        *dst++ = table[i + *ofs];
    }
    fightSeq_NextWazaSeq(14);
}

void WS_SETWORK(void) {
    WsSetWorkCmd* cmd = (WsSetWorkCmd*)fightSeq_GetWazaSeq();
    u8* dst = cmd->dst;
    u8* src = cmd->src;
    u8 count = cmd->count;
    int i;
    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
    fightSeq_NextWazaSeq(10);
}

void WS_SUBVALUE(void) {
    WsBit8Cmd* cmd = (WsBit8Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr -= cmd->value;
    fightSeq_NextWazaSeq(6);
}

void WS_ADDVALUE(void) {
    WsBit8Cmd* cmd = (WsBit8Cmd*)fightSeq_GetWazaSeq();
    *cmd->addr += cmd->value;
    fightSeq_NextWazaSeq(6);
}

void WS_SETVALUE(void) {
    WsBit8Cmd* cmd = (WsBit8Cmd*)fightSeq_GetWazaSeq();
#ifdef __MWERKS__
    u8* addr = cmd->addr;
    u8* p;
    if (((u32)addr & 0xFF000000) == 0xFF000000) {
        p = UserWork + ((u32)addr & 0xFFFFFF);
    } else {
        p = addr;
    }
#else
    u8* p = (u8*)wsResolve(cmd->addr);
#endif
    *p = cmd->value;
    fightSeq_NextWazaSeq(6);
}

void WS_IFWNE(void) {
    u8 same = 0;
    WsIfwCmd* cmd = (WsIfwCmd*)fightSeq_GetWazaSeq();
    u8* a;
    u8* b;
    u8 count;
    u8 i;
    a = cmd->a;
    i = 0;
    b = cmd->b;
    count = cmd->count;
    void* jump = cmd->jump;
    for (; i < count; a++, b++, i++) {
        if (*a == *b) same++;
    }
    if (same != count) {
        fightSeq_JumpWazaSeq(jump);
        return;
    }
    fightSeq_NextWazaSeq(14);
}

void WS_IFWEQ(void) {
    WsIfwCmd* cmd = (WsIfwCmd*)fightSeq_GetWazaSeq();
    void* jump;
    u8 count;
    u8 i;
    u8* a = cmd->a;
    i = 0;
    u8* b = cmd->b;
    count = cmd->count;
    jump = cmd->jump;
    for (; i < count; a++, b++, i++) {
        if (*a != *b) {
            fightSeq_NextWazaSeq(14);
            break;
        }
    }
    if (i == count) {
        fightSeq_JumpWazaSeq(jump);
    }
}

void WS_IF32(void) {
    WsIf32Cmd* cmd = (WsIf32Cmd*)fightSeq_GetWazaSeq();
    void* jump;
    u32 value;
    u8 kind;
    u32* addr = (u32*)wsResolve(cmd->addr);
    kind = cmd->kind;
    value = cmd->value;
    jump = cmd->jump;
    fightSeq_NextWazaSeq(14);
    switch (kind) {
    case 0:
        if (*addr == value) fightSeq_JumpWazaSeq(jump);
        break;
    case 1:
        if (*addr != value) fightSeq_JumpWazaSeq(jump);
        break;
    case 2:
        if (*addr > value) fightSeq_JumpWazaSeq(jump);
        break;
    case 3:
        if (*addr < value) fightSeq_JumpWazaSeq(jump);
        break;
    case 4:
        if (*addr & value) fightSeq_JumpWazaSeq(jump);
        break;
    case 5:
        if (!(*addr & value)) fightSeq_JumpWazaSeq(jump);
        break;
    }
}

void WS_IF16(void) {
    WsIf16Cmd* cmd = (WsIf16Cmd*)fightSeq_GetWazaSeq();
    void* jump;
    u16 value;
    u8 kind;
    u16* addr = (u16*)wsResolve(cmd->addr);
    kind = cmd->kind;
    value = cmd->value;
    jump = cmd->jump;
    fightSeq_NextWazaSeq(12);
    switch (kind) {
    case 0:
        if (*addr == value) fightSeq_JumpWazaSeq(jump);
        break;
    case 1:
        if (*addr != value) fightSeq_JumpWazaSeq(jump);
        break;
    case 2:
        if (*addr > value) fightSeq_JumpWazaSeq(jump);
        break;
    case 3:
        if (*addr < value) fightSeq_JumpWazaSeq(jump);
        break;
    case 4:
        if (*addr & value) fightSeq_JumpWazaSeq(jump);
        break;
    case 5:
        if (!(*addr & value)) fightSeq_JumpWazaSeq(jump);
        break;
    }
}

void WS_IF8(void) {
    WsIf8Cmd* cmd = (WsIf8Cmd*)fightSeq_GetWazaSeq();
    void* jump;
    u8 value;
    u8 kind;
    u8* addr = (u8*)wsResolve(cmd->addr);
    kind = cmd->kind;
    value = cmd->value;
    jump = cmd->jump;
    fightSeq_NextWazaSeq(11);
    switch (kind) {
    case 0:
        if (*addr == value) fightSeq_JumpWazaSeq(jump);
        break;
    case 1:
        if (*addr != value) fightSeq_JumpWazaSeq(jump);
        break;
    case 2:
        if (*addr > value) fightSeq_JumpWazaSeq(jump);
        break;
    case 3:
        if (*addr < value) fightSeq_JumpWazaSeq(jump);
        break;
    case 4:
        if (*addr & value) fightSeq_JumpWazaSeq(jump);
        break;
    case 5:
        if (!(*addr & value)) fightSeq_JumpWazaSeq(jump);
        break;
    }
}

void WS_JUMP(void) {
    fightSeq_JumpWazaSeq((void*)((WsArg32Cmd*)fightSeq_GetWazaSeq())->arg);
}

void WS_LOOP(void) {
    FightOutPokemon* attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    void* waza = fightOutPokemon_GetFightWazaPtr(attacker);
    WsLoopCmd* cmd = (WsLoopCmd*)fightSeq_GetWazaSeq();
    s16 n;
    n = fightWaza_GetKaisuu(waza);
    n--;
    if (n < 0) n = 0;
    if (n == 0) {
        fightSeq_NextWazaSeq(5);
    } else {
        fightSeq_JumpWazaSeq(cmd->jump);
    }
    fightWaza_SetKaisuu(waza, n);
}

void WS_LOOPCNT(void) {
    void* waza = fightOutPokemon_GetFightWazaPtr(fightTargetGetPtrAsNowFightType(0x11, 0));
    u8* cmd = (u8*)fightSeq_GetWazaSeq();
    fightWaza_SetKaisuu(waza, cmd[1]);
    fightSeq_NextWazaSeq(2);
}

void WS_LOOP_INIT(void) {
    void* waza = fightOutPokemon_GetFightWazaPtr(fightTargetGetPtrAsNowFightType(0x11, 0));
    fightSeq_GetWazaSeq();
    fightSeqLoopInitAct(waza);
    fightSeq_NextWazaSeq(1);
}

void fightSeqLoopInitAct(void* waza) {
    fightWazaInitLoop(waza);
    ServerWork[3] = 0;
    ServerStatusFlag &= ~0x40;
    ServerWork[6] = 0;
    ServerStatusFlag &= ~0x4000;
}

void WS_ZENMETSU_CHECK(void) {
    bool flag = ((WsZenmetuCheckCmd*)fightSeq_GetWazaSeq())->flag;
    FightOutPokemon* attacker;
    void* side;
    u32 trainerNum;
    u32 entryNum;
    u16 wazaId;
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    wazaId = fightOutPokemon_GetUseWazaDataId(attacker);
    trainerNum = fightFloor_GetFightTypeTrainerNum(0);
    entryNum = fightFloor_GetFightTypeEntryPokemonNum(0);
    side = fightTargetGetPtrAsNowFightType(5, 0);
    if (fightSideGetFightPokemonNokoriHp(side, trainerNum, entryNum) == 0) {
        fightFloorSetFightResultId(0, 2);
    }
    side = fightTargetGetPtrAsNowFightType(4, 0);
    if (fightSideGetFightPokemonNokoriHp(side, trainerNum, entryNum) == 0) {
        fightFloorSetFightResultId(0, 3);
    }
    if (fightGetFightResultId() != 0) {
        if (fightSeqRegulationZenmetuCheck(wazaId) == 1 && fightGetFightResultId() == 7) {
            void* mine;
            fightFloorSetFightResultId(0, 0);
            mine = fightTargetGetPtrAsNowFightType(2, attacker);
            if (fightTargetGetPtrAsNowFightType(4, 0) == mine) {
                fightFloorSetFightResultId(0, 3);
            } else {
                fightFloorSetFightResultId(0, 2);
            }
        }
    } else if (flag == 1) {
        if (fightFloorIsIrekaeFightOutPokemon(0) != 0) {
            fightMainDebugMenu();
            if (fightGetFightResultId() != 0) {
                fightSeq_NextWazaSeq(5);
                return;
            }
            if (fightFloorIsUseFightTimerCommand(0) == 1) {
                fightTimerCommandInit();
                fightTimerCommandStart();
            }
            fightMainAllCamera(0, 0);
            fightFloorLoopValidFightTrainer(0, (void*)_fightSeqZenmetuCheckSubFightTrainer, 0, 1);
            fightMenuCloseInfoMenu(0);
            if (fightFloorIsUseFightTimerCommand(0) == 1) {
                fightTimerCommandBlock();
                fightTimerCommandTerminate();
            }
            if (fightGetFightResultId() != 0) {
                fightSeq_NextWazaSeq(5);
                return;
            }
        }
        fightFloorLoopValidFightOutPokemon(0, (void*)_fightSeqZenmetuCheckSubFightOutPokemon, 0, 0);
    }
    fightSeq_NextWazaSeq(5);
}
extern "C++" {

static s32 _fightSeqZenmetuCheckSubFightOutPokemon(void* p, u16 idx, void* data) {
    FightOutPokemon* pokemon = (FightOutPokemon*)p;
    void* motoFight;
    void* fight;
    void* motoPoke;
    void* buff;
    u8 kizetu;
    u8 hokaku;
    fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, pokemon);
    fightFloorGetFightOutPokemonPtrToHeroPtr(0, pokemon);
    motoFight = fightOutPokemon_GetMotoFightPokemonPtr(pokemon);
    fight = fightOutPokemon_GetFightPokemonPtr(pokemon);
    motoPoke = fightPokemon_GetMotoPokemonPtr(motoFight);
    buff = fightPokemon_GetPokemonBuffPtr(motoFight);
    kizetu = fightOutPokemon_GetKizetuFlag(pokemon);
    hokaku = fightPokemon_GetHokakuFlag(fight);
    if (fightOutPokemonCheckFightOut(pokemon) == 0) {
        if (fightOutPokemon_GetIrekaeTargetEntryId(pokemon) < 0) {
            if (kizetu == 1) {
                fightOutPokemonInit(pokemon);
            }
            if (hokaku == 1) {
                pokemonInit(motoPoke);
                pokemonInit(buff);
                fightPokemonInit(motoFight);
                fightPokemonInit(fight);
                fightOutPokemonInit(pokemon);
            }
        } else {
            fightFloor_SetIrekaePokemonPtr(0, pokemon);
            fightFloor_SetKizetuPokemonPtr(0, pokemon);
            if (hokaku == 1) {
                pokemonInit(motoPoke);
                pokemonInit(buff);
                fightPokemonInit(motoFight);
                fightPokemonInit(fight);
            }
            fightSeq_CallWazaSeq(WAZA_MineReshuffleStart);
        }
    }
    return 1;
}

static s32 _fightSeqZenmetuCheckSubFightTrainer(void* p, u16 idx, void* data) {
    u16 i;
    u8* trainer = (u8*)p;
    FightOutPokemon* fop;
    u32 num;
    void* cand;
    void* fp;
    if ((u16)fightGetFightResultId() != 0) {
        return 1;
    }
    if ((u16)fightTrainerCheckValid(trainer) == 0) {
        return 1;
    }
    num = (fightFloor_GetFightTypeFightoutPokemonNum(0));
    for (i = 0; i < num; i++) {
        fop = (FightOutPokemon*)fightTrainer_GetFightoutPokemonPtr(trainer, i);
        if (fop != 0 && fightOutPokemonCheckFightOut(fop) != 1 && fightOutPokemon_GetIrekaetaFlag(fop) != 1) {
            u16 found = 0;
            s16 entry;
            if (fightTrainerSearchIrekaeFightPokemon(trainer, &found) == 0) {
                break;
            }
            entry = -1;
            fp = 0;
            if (fightOutPokemonCheckValid(fop) == 0) {
                s16 banme = fightTrainerGetFightOutPokemonToTemotiBanme(trainer, fop);
                cand = fightTrainer_GetFightPokemonPtr(trainer, banme);
                if (fightPokemonCheckFightOut(cand) == 1) {
                    fp = cand;
                    entry = fightPokemon_GetEntryId(cand);
                }
            }
            if (fp == 0) {
                entry = fightTrainerSelectIrekaeFightPokemon(trainer, idx, 0, (GCuptr)fop);
                if (entry < 0) {
                    if (entry == -2) {
                        fightFloorSetTuusinErrorFightResult(0);
                    }
                    break;
                }
                fightTrainerGetEntryIdToFightPokemonPtr(trainer, entry);
            }
            if (fightOutPokemonCheckValid(fop) == 0) {
                s16 banme = fightTrainerGetFightOutPokemonToTemotiBanme(trainer, fop);
                fightOutPokemonCreate(fop, fightTrainer_GetFightPokemonPtr(trainer, banme), 0);
                fightOutPokemon_SetKizetuFlag(fop, 1);
            }
            fightOutPokemon_SetIrekaeTargetEntryId(fop, entry);
            fightOutPokemon_SetIrekaetaFlag(fop, 1);
        }
    }
    return 1;
}
extern "C" {

extern "C" {
void soundPlayWait(u32 id);
}
extern u8 old_menu_lvup_status[];
extern void* get_exp_fight_pokemon_ptr;
#ifdef __MWERKS__
extern u8 WAZA_LevelUp[];
#endif
#ifndef __MWERKS__
extern "C" { unsigned char xdExpLevelLimit = 100; }
extern "C" int PortXD_ExpAllOn(void);
extern "C" unsigned PortXD_ExpAllBench(unsigned base, int metCount);
#define EXP_MET_DIV(n) ((n) != 0 ? (n) : 1)
#define EXP_GATE_ALL || PortXD_ExpAllOn()
#else
#define EXP_MET_DIV(n) (n)
#define EXP_GATE_ALL
#endif
#pragma opt_dead_assignments off
void WS_GET_EXP(void) {
    void* side = 0;
    u16 giveExp;
    FightOutPokemon* target = 0;
    s32 trainerNum = 0;
    u8 fightType = 0;
    s32 metCount;
    u32 opened = 0;
    u8 cameraSet = 0;
    u8* status = 0;
    s32 shareCount;
    u32 total = 0;
    s32 i = 0;
    void* trainer = 0;
    void* hero = 0;
    u32 pool;
    s32 j = 0;
    FightOutPokemon* fop2;
    void* fp = 0;
    u32 exp = 0;
    FightOutPokemon* last;
    u16 expMet;
    void* hero1;
    FightOutPokemon* fop5 = 0;
    s32 menu2 = 0;
    u8 level;
    u32 msg;
    u16 expShare;
    s32 i1;
    s32 j1;
    u32 next;
    void* fp1;
    u16 base;
    void* trainer1;
    u32 bgm;
    void* pokemon;
    fightType = fightFloor_GetFightType(0);
    cameraSet = 0;
    target = fightTargetGetPtrAsNowFightType(((u8*)fightSeq_GetWazaSeq())[1], 0);
    u16 monsId = figthOutPokemonGetPokemonDataId(target);
    giveExp = pokemonDB_GetGiveExp(monsId);
    level = figthOutPokemonGetLevel(target);

    if ((u16)fightOutPokemonIsGcHeroFightOutPokemon(target) != 1 && (u16)fightFloor_GetFightKindGetExpFlag(0) != 0) {
        side = fightTargetGetPtrAsNowFightType(3, target);
        if (fightSideCheckValid(side) && (u16)fn_80148688(target) != 1) {
            metCount = 0;
            shareCount = 0;
            trainerNum = fightFloor_GetFightTypeTrainerNum(0);
            for (i1 = 0; i1 < trainerNum; i1++) {
                trainer1 = fightSideGetValidFightTrainerPtr(side, i1);
                if (trainer1 != 0 && fightTrainerCheckCanGetExp(trainer1)) {
                    hero1 = fightTrainer_GetHeroPtr((u8*)trainer1);
                    j1 = 0;
                    do {
                        fp1 = fightTrainerCheckTemotiPokemonFightEntry(trainer1, (void*)heroGetStatus(hero1, 3, j1));
                        if (fp1 != 0 && fightPokemonCheckFightOut(fp1)) {
                            if ((u16)fightOutPokemonCheckMeetEnemyFightPokemon(target, fp1) == 1) {
                                metCount++;
                            }
                            if ((u16)fightPokemonGetSoubiItemSoubiDataId(fp1) == 0x19) {
                                shareCount++;
                            }
                        }
                        j1++;
                    } while (j1 < 6);
                }
            }

            if (metCount != 0 || shareCount != 0 EXP_GATE_ALL) {
                base = (giveExp * level) / 7;
                if (shareCount != 0) {
                    u16 half = base >> 1;
                    expMet = half / EXP_MET_DIV(metCount);
                    if (expMet == 0) {
                        expMet = 1;
                    }
                    expShare = half / shareCount;
                    if (expShare == 0) {
                        expShare = 1;
                    }
                } else {
                    expMet = base / EXP_MET_DIV(metCount);
                    if (expMet == 0) {
                        expMet = 1;
                    }
                    expShare = 0;
                }
                if ((u8)fightFloor_GetFightKind(0) == 0xC || (u8)fightFloor_GetFightKind(0) == 0xD) {
                    bgm = soundPauseBGMEX(0x32, 1);
                    GSsndPlayVolume(0x36A, 0, 0xFF, 0);
                    soundPlayWait(0x36A);
                    if (bgm) {
                        soundContinueBGMEX(bgm, 0x1F4, 1);
                    }
                }
                fn_8014718C(target, 1);

                for (i = 0; i < trainerNum; i++) {
                    trainer = fightSide_GetFightTrainerPtr(side, i);
                    if (fightTrainerCheckCanGetExp(trainer)) {
                        hero = fightTrainer_GetHeroPtr((u8*)trainer);
                        j = 0;
                        do {
                            exp = 0;
                            fp = fightTrainerCheckTemotiPokemonFightEntry(trainer, (void*)heroGetStatus(hero, 3, j));
                            if (fp != 0 && fightPokemonCheckFightOut(fp) && (u16)figthPokemonGetLevel(fp) < EXP_LEVEL_LIMIT) {
                                if ((u16)fightOutPokemonCheckMeetEnemyFightPokemon(target, fp) == 1) {
                                    exp += expMet;
#ifndef __MWERKS__
                                    if (PortXD_IsXG()) {
                                        s32 ownLv = figthPokemonGetLevel(fp);
                                        s32 enemyLv = figthOutPokemonGetLevel(target);
                                        s32 sum = ownLv + enemyLv;
                                        s32 twice = enemyLv * 2;
                                        s32 e = (s32)expMet;
                                        e = (s32)((u32)e * (u32)twice) / sum;
                                        e = (s32)((u32)e * (u32)twice) / sum;
                                        e = (s32)((u32)e * (u32)twice) / sum;
                                        if (e == 0) {
                                            e = 1;
                                        }
                                        exp = e;
                                    }
#endif
                                }
                                if ((u16)fightPokemonGetSoubiItemSoubiDataId(fp) == 0x19) {
                                    exp += expShare;
                                }
#ifndef __MWERKS__
                                if (PortXD_ExpAllOn() && fightOutPokemonCheckMeetEnemyFightPokemon(target, fp) != 1) {
                                    u32 bench = PortXD_ExpAllBench(base, metCount);
                                    if (bench > exp) {
                                        exp = bench;
                                    }
                                }
#endif
                                if (exp != 0) {
                                    if ((u16)fightPokemonGetSoubiItemSoubiDataId(fp) == 0x28) {
                                        exp = (exp * 150) / 100;
                                    }
                                    if ((u16)fightFloor_GetFightKindKeikentihueruFlag(0) == 1) {
                                        exp = (exp * 150) / 100;
                                    }
                                    if ((u16)fightTrainerIsMineFightPokemon(trainer, fp) == 0) {
                                        exp = (exp * 150) / 100;
                                        msg = 0x4E25;
                                    } else {
                                        msg = 0x4E24;
                                    }
#ifndef __MWERKS__
                                    if (PortXD_BattleExp != 0) {
                                        exp = PortXD_BattleExp(target, fp, exp, giveExp, metCount, shareCount);
                                    }
#endif
                                    pokemon = fightPokemonGetPokemonPtr(fp);
                                    if ((u16)pokemonIsDarkPokemon(pokemon) == 1) {
                                        pokemonGetDarkPokemonLevel(pokemon);
                                        pool = pokemon_GetPoolExp(pokemon);
                                        pool += XG((exp * 80) / 100, exp);
                                        pokemon_SetPoolExp(pokemon, pool);
                                        FightOutPokemon* fop1 = fightTrainerCheckFightPokemonFightOut(trainer, fp);
                                        if (fop1) {
                                            fightSeqCheckSetHensinBuffToMotoPokemon(fop1, 0xC6);
                                        }
                                    } else {
                                        if (cameraSet == 0) {
                                            fightMainAllCamera(1, 0);
                                            cameraSet = 1;
                                        }
                                        fop2 = fightTrainerCheckFightPokemonFightOut(trainer, fp);
                                        if (fop2) {
                                            fightMenuFightOutPokemonOpenStatusMenu(fop2, fightType, 1);
                                            fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, fop2, fightType, 0, 1);
                                        }
                                        fightMsgctrlSetValue(0xD, (GCuptr)fightPokemonGetNicknamePtr(fp));
                                        fightMsgctrlSetValue(0xE, (GCuptr)GSmsgGetGSchar(msg));
                                        fightMsgctrlSetValue(0x2F, exp);
                                        opened = fightMenuOpenMsg(0x4E23);
                                        fightMenuCloseMsg();
                                        fightPokemonGetEffortFromPokemon(fp, pokemonCheckInfectPokerus(fightPokemonGetPokemonPtr(fp), 0), monsId);
                                        status = old_menu_lvup_status;
                                        while (1) {
                                            if (!(exp != 0 && fightPokemonCheckFightOut(fp))) {
                                                break;
                                            }
                                            u8 lv;
                                            lv = figthPokemonGetLevel(fp);
                                            if (lv >= EXP_LEVEL_LIMIT) {
                                                break;
                                            }
                                            fightPokemonToMenuLvupStatus(fp, status);
                                            get_exp_fight_pokemon_ptr = fp;
                                            total = figthPokemonGetExp(fp);
                                            next = fightPokemonGetLevelToExp(fp, lv + 1);
                                            total += exp;
                                            if (total >= next) {
                                                exp = total - next;
                                                fightPokemonGrowBasisStatus(fp, next);
                                                fightMsgctrlSetValue(0xD, (GCuptr)fightPokemonGetNicknamePtr(fp));
                                                fightMsgctrlSetValue(0x2F, figthPokemonGetLevel(fp));
                                                if ((u16)fightFloor_GetFightKindGetFriendFlag(0) == 1 && (u16)fightTrainerIsGcHero(trainer) == 1) {
                                                    fightPokemonGetFriendFormPokemonFriendFilterId(fp, 0);
                                                }
                                                fightPokemon_SetLevelUpFlag(fp, 1);
                                                FightOutPokemon* fop3 = fightTrainerCheckFightPokemonFightOut(trainer, fp);
                                                if (fop3) {
                                                    if ((u16)fightOutPokemonIsUseHensinBuff(fop3) == 1) {
                                                        fightOutPokemonSetHensinStatusAfterLevelUp(fop3);
                                                    }
                                                    fightSeqCheckSetHensinBuffToMotoFightPokemon(fop3, 0xD0);
                                                }
                                                FightOutPokemon* fop4 = fightTrainerCheckFightPokemonFightOut(trainer, fp);
                                                if (fop4) {
                                                    s32 menu = fightMenuGetFightOutPokemonPtrToStatusMenuId(fop4, fightType, 0);
                                                    menuFightStatusStartAnimEXP(menu, next - fightPokemonGetLevelToExp(fp, lv));
                                                    menuFightStatusWaitAnimeEXP(menu, 1);
                                                    fightMenuFightOutPokemonRenewStatusMenu(fop4, fightType, 1);
                                                }
                                                fightSeq_CallWazaSeq(WAZA_LevelUp);
                                                opened = 0;
                                            } else {
                                                exp = 0;
                                                figthPokemonSetExp(fp, total);
                                                fop5 = fightTrainerCheckFightPokemonFightOut(trainer, fp);
                                                if (fop5) {
                                                    menu2 = fightMenuGetFightOutPokemonPtrToStatusMenuId(fop5, fightType, 0);
                                                    menuFightStatusStartAnimEXP(menu2, total - fightPokemonGetLevelToExp(fp, lv));
                                                    fightMainWaitFrame(0x40);
                                                    menuFightStatusWaitAnimeEXP(menu2, 1);
                                                    fightMenuFightOutPokemonRenewStatusMenu(fop5, fightType, 1);
                                                }
                                            }
                                            get_exp_fight_pokemon_ptr = 0;
                                        }
                                        if ((u8)opened == 1) {
                                            fightMenuCloseMsg();
                                        }
                                        last = fightTrainerCheckFightPokemonFightOut(trainer, fp);
                                        if (last) {
                                            fightMenuFightOutPokemonCloseStatusMenu(last, fightType, 0);
                                        }
                                    }
                                }
                            }
                            j++;
                        } while (j < 6);
                    }
                }
            }
        }
    }
    fightSeq_NextWazaSeq(2);
}
#pragma opt_dead_assignments reset

void WS_CHECK_TYPE(void) {
    WsCheckTypeCmd* cmd = (WsCheckTypeCmd*)fightSeq_GetWazaSeq();
    FightOutPokemon* pokemon = fightTargetGetPtrAsNowFightType(cmd->side, 0);
    void* jump = cmd->jump;
    if (fightOutPokemonIsZokuseiDataId(pokemon, cmd->type) == 1) {
        fightSeq_JumpWazaSeq(jump);
    } else {
        fightSeq_NextWazaSeq(7);
    }
}

void WS_WAZAKOUKA_CHECK(void) {
    WsWazaKoukaCmd* cmd = (WsWazaKoukaCmd*)fightSeq_GetWazaSeq();
    FightOutPokemon* pokemon = fightTargetGetPtrAsNowFightType(cmd->side, 0);
    void* jump = cmd->jump;
    u8 has = fightOutPokemonIsJoutaiDataId(pokemon, (u16)cmd->id);
    if (cmd->expect == has) {
        fightSeq_JumpWazaSeq(jump);
    } else {
        fightSeq_NextWazaSeq(11);
    }
}

void WS_CONDCHG_CHECK(void) {
    WsCondChgCmd* cmd;
    FightOutPokemon* pokemon;
    u8 kind;
    u8 result;
    u8 status;
    result = 0;
    cmd = (WsCondChgCmd*)fightSeq_GetWazaSeq();
    pokemon = fightTargetGetPtrAsNowFightType(cmd->side, 0);
    kind = cmd->kind;
    s32 tmp2 = fightSeqCondChgActTypeToPokemonStatusId(cmd->type);
    status = pokemonGetStatus(pokemon, 0, tmp2, 0);
    {
    s8 rf_t = cmd->value;
    u8 value = rf_t;
    switch (kind) {
    case 0:
        if (status == value) result = 1;
        break;
    case 1:
        if (status != value) result = 1;
        break;
    case 2:
        if (status > value) result = 1;
        break;
    case 3:
        if (status < value) result = 1;
        break;
    case 4:
        if (status & value) result = 1;
        break;
    case 5:
        if (!(status & value)) result = 1;
        break;
    }
    }
    if (result != 0) {
        fightSeq_JumpWazaSeq(cmd->jump);
        return;
    }
    fightSeq_NextWazaSeq(9);
}

void WS_SIDECONDITION_CHECK(void) {
    WsSideCondCmd* cmd = (WsSideCondCmd*)fightSeq_GetWazaSeq();
    FightOutPokemon* pokemon = fightTargetGetPtrAsNowFightType(cmd->side, 0);
    void* side = fightTargetGetPtrAsNowFightType(2, pokemon);
    void* jump = cmd->jump;
    if ((!XG_ON() || cmd->id != 0x4B) && fightSideIsJoutaiDataId(side, cmd->id) == 1) {
        fightSeq_JumpWazaSeq(jump);
    } else {
        fightSeq_NextWazaSeq(8);
    }
}

static inline WsSpeabiCmd* _wsSpeabiCmd() { return (WsSpeabiCmd*)fightSeq_GetWazaSeq(); }
void WS_SPEABI_CHECK(void) {
    u32 tokusei;
    WsSpeabiCmd* cmd = (WsSpeabiCmd*)fightSeq_GetWazaSeq();
    FightOutPokemon* pokemon = fightTargetGetPtrAsNowFightType(cmd->side, 0);
    void* jump;
    tokusei = fightOutPokemonGetTokuseiDataId(pokemon);
    u8 t = _wsSpeabiCmd()->tokusei;
    jump = cmd->jump;
    if ((u16)tokusei == t && fightFloorIsNowEncountOpeningVirtualBattle(0) == 0) {
        fightFloor_SetTokuseiPokemonPtr(0, pokemon);
        fightSeq_JumpWazaSeq(jump);
        return;
    }
    fightSeq_NextWazaSeq(7);
}

void WS_CONDITION2_CHECK(void) {
    WS_CONDITION_CHECK();
}

#ifndef __MWERKS__
extern "C" u8 fightOutPokemonBiosGetMahiNoAttackFlag(u8* p);
static u32 xg_rel_80B9B300(void) {
    FightOutPokemon* attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    if (fightOutPokemonIsJoutaiDataId(attacker, 7) == 1) {
        return 0;
    }
    if (fightOutPokemonIsJoutaiDataId(attacker, 8) == 1) {
        return 0;
    }
    if (fightOutPokemonIsJoutaiDataId(attacker, 0x11) == 1) {
        return 0;
    }
    if (fightOutPokemonIsJoutaiDataId(attacker, 0x12) == 1) {
        return 0;
    }
    if (fightOutPokemonBiosGetMahiNoAttackFlag((u8*)attacker) == 1) {
        return 0;
    }
    return fightWazaIsHit(fightOutPokemon_GetFightWazaPtr(attacker));
}
#endif
void WS_CONDITION_CHECK(void) {
    WsConditionCmd* cmd = (WsConditionCmd*)fightSeq_GetWazaSeq();
    FightOutPokemon* pokemon = fightTargetGetPtrAsNowFightType(cmd->side, 0);
    u16 kind = cmd->kind;
    void* jump = cmd->jump;
#ifndef __MWERKS__
    if (PortXD_IsXG() && kind >= 0x80) {
        if (kind == 0xFF) {
            if (xg_rel_80B9B300() == 1 && fightOutPokemonCheckFightOut(pokemon) == 1) {
                fightSeq_NextWazaSeq(10);
            } else {
                fightSeq_JumpWazaSeq(jump);
            }
        } else {
            fightSeq_NextWazaSeq(10);
        }
        return;
    }
#endif
    if (kind == 1) {
        if (!fightOutPokemonIsJoutaiNormal(pokemon)) {
            fightSeq_JumpWazaSeq(jump);
        } else {
            fightSeq_NextWazaSeq(10);
        }
    } else if (kind == 2) {
        if (fightOutPokemonIsJoutaiKaragenki(pokemon) == 1) {
            fightSeq_JumpWazaSeq(jump);
        } else {
            fightSeq_NextWazaSeq(10);
        }
    } else {
        if (fightOutPokemonIsJoutaiDataId(pokemon, kind) == 1 && fightOutPokemonCheckFightOut(pokemon) == 1) {
            fightSeq_JumpWazaSeq(jump);
        } else {
            fightSeq_NextWazaSeq(10);
        }
    }
}

void WS_KIZETSU_WAIT(void) {
    FightOutPokemon* pokemon;
    u8 type = fightFloor_GetFightType(0);
    pokemon = fightTargetGetPtrAsNowFightType(((WsSideCmd*)fightSeq_GetWazaSeq())->side, 0);
    fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, pokemon);
    fightOutPokemonKizetuEffect(pokemon, 2);
    fightMenuFightOutPokemonCloseStatusMenu(pokemon, type, 0);
    fightOutPokemonKizetuEffect(pokemon, 3);
    fightSeqKizetuInit(pokemon);
    fightSeq_NextWazaSeq(2);
}

void WS_KIZETSU(void) {
    FightOutPokemon* pokemon;
    u8 type = fightFloor_GetFightType(0);
    pokemon = fightTargetGetPtrAsNowFightType(((WsSideCmd*)fightSeq_GetWazaSeq())->side, 0);
    if (fightOutPokemonIsJoutaiDataId(pokemon, 0x14) == 1 && fightOutPokemonGetJoutaiMigawariHp(pokemon) > 0) {
        fightOutPokemonInitJoutaiDataId(pokemon, 0x14);
        fightOutPokemonFreeAllSequenceWaza(pokemon);
        fightWazaWzxTypeFuncMigawari(0xA4, pokemon, pokemon, 0, 0);
        while (1) {
            if (wazaSequenceSysLastWazaIsImpactPoint(4) == 1) break;
            GSthreadSwitch();
        }
    }
    fightOutPokemonFreeAllSequenceWaza(pokemon);
    fightOutPokemonKizetuEffect(pokemon, 0);
    fightOutPokemonKizetuEffect(pokemon, 1);
    fightMenuFightOutPokemonOpenStatusMenu(pokemon, type, 1);
    fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, pokemon, type, 0, 1);
    fightSeq_NextWazaSeq(2);
}

extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_KizetsuA[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_KizetsuD[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_KizetsuK[];
#endif
}
extern "C++" {
static void _fightSeqHinshiFriendCalc(FightOutPokemon* p);
}
extern "C" {
void fightSeqPpdecMonomane(FightOutPokemon* p, u8 bit, u8 arg);
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Onnen[];
#endif
}
extern "C" {
struct FightWazaJoutaiCopy {
    u8 data[0x10];
};
}
extern "C" {
struct FightWazaCopy {
    u8 wazaBanme;
    u16 motoWazaDataId;
    u16 useWazaDataId;
    u16 targetDataId;
    FightWazaJoutaiCopy joutai[9];
    u8 critical;
    u8 damageValue;
    s32 damage;
    s32 hitDamage;
    u16 iryoku;
    u16 zokusei;
    u8 kaisuu;
    u8 autoMakeFlag;
};
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Michidure[];
#endif
}
extern "C" {
void WS_KIZETSU_CHECK(void) {
    FightOutPokemon* appoint;
    void* side;
    FightOutPokemon* p;
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    void* fw;
    FightOutPokemon* fainted;
    u8* kizetsuSeq;
    FightOutPokemon* other;
    u8* seq = (u8*)fightSeq_GetWazaSeq();
    void* pokemon;
    fightMenuAllFightTrainerCloseStatusMenu(0);
    fightMenuAllFightOutPokemonCloseStatusMenu(0);
    fightMenuCloseMsg();
    if (seq[2] != 0) {
        p = fightTargetGetPtrAsNowFightType(seq[1], 0);
        side = fightTargetGetPtrAsNowFightType(2, p);
        if (fightOutPokemonIsHinsi(p) == 1) {
            fightSide_SetMakibisiCheckFlag(side, 0);
            fightSeq_JumpWazaSeq(WS_RDPTR(seq + 3));
            return;
        }
    } else {
        if (seq[1] == 0x11) {
            fainted = fightTargetGetPtrAsNowFightType(0x11, 0);
            fightOutPokemon_GetMotoFightPokemonPtr(fainted);
            other = fightTargetGetPtrAsNowFightType(0x12, 0);
            kizetsuSeq = WAZA_KizetsuA;
        } else if (seq[1] == 0x12) {
            fainted = fightTargetGetPtrAsNowFightType(0x12, 0);
            fightOutPokemon_GetMotoFightPokemonPtr(fainted);
            other = fightTargetGetPtrAsNowFightType(0x11, 0);
            kizetsuSeq = WAZA_KizetsuD;
        } else if (seq[1] == 0x15) {
            fainted = fightTargetGetPtrAsNowFightType(0x15, 0);
            fightOutPokemon_GetMotoFightPokemonPtr(fainted);
            other = fightTargetGetPtrAsNowFightType(0x11, 0);
            kizetsuSeq = WAZA_KizetsuK;
        } else {
            fainted = 0;
            other = 0;
            kizetsuSeq = WAZA_KizetsuD;
        }
        if (fightOutPokemonIsHinsi(fainted) == 1) {
            fightOutPokemon_SetKizetuFlag(fainted, 1);
            if (fightOutPokemonIsGcHeroFightOutPokemon(fainted) == 1) {
                ServerStatusFlag |= 0x400000;
                if (fightFloor_GetFightKindGetFriendFlag(0) == 1) {
                    _fightSeqHinshiFriendCalc(fainted);
                }
            }
            if (!(ServerStatusFlag & 0x01000000)) {
                defender = fightTargetGetPtrAsNowFightType(0x12, 0);
                if (fightOutPokemonCheckWriteJoutaiDataId(defender, 0x28) == 1) {
                    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
                    pokemon = fightOutPokemonGetPokemonPtr(attacker);
                    fw = fightOutPokemon_GetFightWazaPtr(attacker);
                    u16 use;
                    u16 moto;
                    moto = fightOutPokemon_GetMotoWazaDataId(attacker);
                    use = fightOutPokemon_GetUseWazaDataId(attacker);
                    if (fightOutPokemonIsAlly(attacker, defender) == 0 && fightOutPokemonCheckFightOut(attacker) == 1 &&
                        use != 0xA5 && wazaCheckDarkWaza(use) == 0) {
                        s8 slot = pokemonSearchWazaDataId(pokemon, moto);
                        if (slot < 0) {
                            slot = fightWaza_GetWazaBanme(fw);
                        }
                        pokemon_SetPokemonWazaPp(pokemon, slot, 0);
                        fightSeqPpdecMonomane(attacker, slot, 0);
                        fightSeqCheckSetHensinBuffToMotoPokemon2(attacker, 0x80, slot, 0);
                        fightMsgctrlSetValue(0xD, (GCuptr)GSmsgGetGSchar(wazaDB_GetName(pokemon_GetPokemonWazaDataId(pokemon, slot))));
                        fightSeq_CallWazaSeq(WAZA_Onnen);
                    }
                }
            }
            if (ServerStatusFlag & 0x40) {
                attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
                if (fightOutPokemonCheckFightOut(attacker) == 1) {
                    FightWazaCopy backup;
                    fw = fightOutPokemon_GetFightWazaPtr(attacker);
                    fightWazaBiosCopy(&backup, fw);
                    fightWaza_SetDamage(fw, pokemon_GetHp(fightOutPokemonGetPokemonPtr(other)));
                    fightWazaInitJoutai(fw);
                    fightSeq_CallWazaSeq(WAZA_Michidure);
                    fightWazaBiosCopy(fw, &backup);
                }
                ServerStatusFlag &= ~0x40;
            }
            appoint = (FightOutPokemon*)fightFloor_GetAppointPokemonPtr(0);
            fightFloor_SetAppointPokemonPtr(0, fainted);
            fightSeq_CallWazaSeq(kizetsuSeq);
            fightFloor_SetAppointPokemonPtr(0, appoint);
        }
    }
    fightSeq_NextWazaSeq(7);
}
}
extern "C++" {

extern "C++" {
static void _fightSeqHinshiFriendCalc(FightOutPokemon* p) {
    u16 i;
    u8 level;
    u16 count;
    u8 maxLevel;
    void* moto;
    FightOutPokemon* ary[8];
    if (p != 0) {
        moto = fightOutPokemon_GetMotoFightPokemonPtr(p);
        level = figthOutPokemonGetLevel(p);
        count = fightFloorGetFightOutPokemonPtrAry(0, 0, 2, p, ary);
        maxLevel = 0;
        for (i = 0; i < count; i++) {
            if (ary[i] != 0 && maxLevel < figthOutPokemonGetLevel(ary[i])) {
                maxLevel = figthOutPokemonGetLevel(ary[i]);
            }
        }
        if (maxLevel > level) {
            if ((s32)(maxLevel - level) >= 30) {
                fightPokemonGetFriendFormPokemonFriendFilterId(moto, (void*)8);
                return;
            }
            fightPokemonGetFriendFormPokemonFriendFilterId(moto, (void*)6);
            return;
        }
        fightPokemonGetFriendFormPokemonFriendFilterId(moto, (void*)6);
    }
}
}
extern "C" {

void WS_SAKUJO(void) {
    FightOutPokemon* pokemon;
    u32 id;
    pokemon = fightTargetGetPtrAsNowFightType(((WsSideCmd*)fightSeq_GetWazaSeq())->side, 0);
    id = TSUIKATbl[ServerWork[3]];
    if (id != 0 && fightOutPokemonIsJoutaiDataId(pokemon, id) == 1) {
        fightOutPokemonInitJoutaiDataId(pokemon, id);
    }
    ServerWork[3] = 0;
    fight_seq_server_work3_temp = 0;
    fightSeq_NextWazaSeq(2);
}

void WS_TSUIKA_INDIRECT_ACT(void) { fightSeqTuikaAct(0, 0); }

void WS_TSUIKA_DIRECT_ACT(void) { fightSeqTuikaAct(1, 0); }

void WS_TSUIKA_CHECK(void) {
#ifdef __MWERKS__
    extern u32 wazaDB_GetAddFightKoukaAvg(u16 id);
#else
    auto wazaDB_GetAddFightKoukaAvg = [](u16 id) -> u32 { return (u32)::wazaDB_GetAddFightKoukaAvg(id); };
#endif
#ifdef __MWERKS__
    extern u16 HSD_Rand(void);
#else
    auto HSD_Rand = []() -> u16 { return (u16)::HSD_Rand(); };
#endif
    FightOutPokemon* attacker;
    void* waza;
    u16 wazaId;
    int chance;
    u32 base;
    fightSeq_GetWazaSeq();
    fightMenuAllFightTrainerCloseStatusMenu(0);
    fightMenuAllFightOutPokemonCloseStatusMenu(0);
    fightMenuCloseMsg();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    wazaId = fightOutPokemon_GetUseWazaDataId(attacker);
    if ((u16)fightOutPokemonGetTokuseiDataId(attacker) == 0x20) {
        base = (u8)wazaDB_GetAddFightKoukaAvg(wazaId) * 2;
    } else {
        base = (u8)wazaDB_GetAddFightKoukaAvg(wazaId);
    }
#ifndef __MWERKS__
    if (PortXD_IsXG() && (u16)fightOutPokemonGetTokuseiDataId(attacker) == 0x23) {
        base = 0;
    }
#endif
    chance = (base);
    if ((u16)dbgMenuFightGetTuikakoukaFlag() == 1) {
        chance = (0x63);
    }
#ifndef __MWERKS__
    if (PortXD_IsXG() && ServerWork[3] == 5 &&
        fightOutPokemonIsZokuseiDataId(fightTargetGetPtrAsNowFightType(0x12, 0), 0xd) == 1) {
        chance = 0;
    }
#endif
    if ((ServerWork[3] & 0x80) && (u16)fightWazaIsHit(waza) == 1) {
        ServerWork[3] &= 0x7F;
        fightSeqTuikaAct(0, 0x80);
    } else if ((ServerWork[3] & 0x80) && wazaId == 0x175 && lbl_804EB918 != 0) {
        ServerWork[3] &= 0x7F;
        fightSeqTuikaAct(0, 0x80);
    } else if ((s32)(HSD_Rand() % 100) < (s32)(u16)chance && ServerWork[3] != 0 && (u16)fightWazaIsHit(waza) == 1) {
        if ((u16)chance >= 100) {
            fightSeqTuikaAct(0, 0x80);
        } else {
            fightSeqTuikaAct(0, 0);
        }
    } else {
        fightSeq_NextWazaSeq(1);
    }
    ServerWork[3] = 0;
    fight_seq_server_work3_temp = 0;
}
extern "C++" {

extern "C" {
void fightFloor_SetTuikakoukaPokemonPtr(void* floor, FightOutPokemon* pokemon);
}
extern "C" {
void* fightOutPokemon_GetKeepFightWazaPtr(FightOutPokemon* fop);
}
extern "C" {
u16 fightFloorCheckFightOutPokemonPtrAryJoutaiDataId(void* floor, u16 joutaiId);
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Meneki[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Mizunobeeru[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Juunan[];
#endif
}
extern "C" {
extern u8 fight_seq_tuika_param;
}
extern "C" {
#ifdef __MWERKS__
extern u8* TSUIKASeqTbl[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Seisinryoku[];
#endif
}
extern "C" {
u8 fightOutPokemon_GetFightActionFlag(FightOutPokemon* fop);
}
extern "C" {
u32 fightTrainer_GetKoban(u8* t);
}
extern "C" {
void fightTrainer_SetKoban(u8* t, u32 v);
}
extern "C" {
void fightOutPokemon_SetTameWazaFlag(FightOutPokemon* fop, u8 value);
}
extern "C" {
extern u16 ShimeWazaNo[];
}
extern "C" {
u16 fightOutPokemonNowHpWaruValue(FightOutPokemon* fop, u8 waru);
}
extern "C" {
u8 fightSeqCondChgAct(u8 paraId, u8 type, s32 flags, void* jump);
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_CondUpTsuikaMsg[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_CondDownTsuikaMsg[];
#endif
}
extern "C" {
u8 fightSeqIsDoItemGetWaza(FightOutPokemon* p);
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Nentyaku2[];
#endif
}
extern "C" {
bool itemDataCheckValid(u16 id);
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_AddDorobou[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Genshinochikara[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Kousokuspin[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_NoMahi[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Bakadikara[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Nentyaku[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Hatakiotosu[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_OverHeat[];
#endif
}
#ifndef __MWERKS__
extern "C" int PortXD_StatusBlockedByAbility(FightOutPokemon* p, u8 effect);
#endif
static void _fightSeqTuikaActSub(u8 direct, u8 flag, u8* out) {
    FightOutPokemon* other;
    u32 tokusei;
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    FightOutPokemon* p;
    u16 targetId;
    u16 item;
    void* side;
    void* keep;
    u16 waza;
    u8 ok;
    u8 self;
    void* fw;
    u8 type;
    u8 tenkou;
    ok = 0;
    self = 0;
    type = fightFloor_GetFightType(0);
    *out = 1;
    tenkou = fightFloorGetNowTenkouDataId(0, 1);
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    waza = fightOutPokemon_GetUseWazaDataId(attacker);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    if (ServerWork[3] & 0x40) {
        p = attacker;
        fightFloor_SetTuikakoukaPokemonPtr(0, attacker);
        fightFloor_SetAppointPokemonPtr(0, defender);
        other = defender;
        self = 0x40;
        ServerWork[3] &= 0xBF;
    } else {
        p = defender;
        fightFloor_SetTuikakoukaPokemonPtr(0, defender);
        fightFloor_SetAppointPokemonPtr(0, attacker);
        other = attacker;
    }
    targetId = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(other, (u8)type);
    tokusei = fightOutPokemonGetTokuseiDataId(p);
    item = fightOutPokemonGetSoubiItemDataId(p);
    side = fightTargetGetPtrAsNowFightType(2, p);
    fw = fightOutPokemon_GetFightWazaPtr(p);
    keep = fightOutPokemon_GetKeepFightWazaPtr(p);

    if (!XG_ON() && (u16)tokusei == 0x13 && !(ServerStatusFlag & 0x2000) && direct == 0 && ServerWork[3] < 10) {
        ServerWork[3] = 0;
        return;
    }
#ifndef __MWERKS__
    if (PortXD_StatusBlockedByAbility(p, ServerWork[3])) {
        ServerWork[3] = 0;
        return;
    }
#endif
    if (XG_CONST(0, fightSideIsJoutaiDataId(side, 0x4B)) == 1 && !(ServerStatusFlag & 0x2000) && direct == 0 && ServerWork[3] < 8) {
        return;
    }
    if (fightOutPokemonCheckFightOut(p) == 0 && ServerWork[3] != 0xB && ServerWork[3] != 0x1F) {
        ServerWork[3] = 0;
        return;
    }
    if (fightOutPokemonIsJoutaiDataId(p, 0x14) == 1 && self != 0x40) {
        ServerWork[3] = 0;
        return;
    }

    if (ServerWork[3] < 7) {
        switch (TSUIKATbl[ServerWork[3]]) {
        case 8: {
            u8 sleepOk = 1;
            if ((u16)tokusei != 0x2B && fightFloorCheckFightOutPokemonPtrAryJoutaiDataId(0, 0xB) != 0) {
                sleepOk = 0;
            }
            if (fightOutPokemonIsJoutaiNormal(p) == 1 && fightOutPokemonCheckWriteJoutaiDataId(p, TSUIKATbl[ServerWork[3]]) == 2 &&
                sleepOk == 1 && (u16)tokusei != 0x48 && (u16)tokusei != 0xF && fightSeqRegulationOverTwoCheck(8, (u32)p) != 1) {
                fightOutPokemonInitJoutaiKeep(p);
                ok = 1;
            }
            break;
        }
        case 3:
            if ((u16)tokusei == 0x11 && (direct == 1 || flag == 0x80)) {
                if (ServerStatusFlag & 0x2000) {
                    ServerWork[5] = 1;
                    ServerStatusFlag &= ~0x2000;
                } else {
                    ServerWork[5] = 0;
                }
                fightSeq_CallWazaSeq(WAZA_Meneki);
                ServerWork[3] = 0;
                return;
            }
            if ((fightOutPokemonIsZokuseiDataId(p, 3) == 1 || fightOutPokemonIsZokuseiDataId(p, 8) == 1) &&
                (ServerStatusFlag & 0x2000) && (direct == 1 || flag == 0x80)) {
                ServerWork[5] = 2;
                fightSeq_CallWazaSeq(WAZA_Meneki);
                ServerWork[3] = 0;
                return;
            }
            if (fightOutPokemonIsZokuseiDataId(p, 3) == 0 && fightOutPokemonIsZokuseiDataId(p, 8) == 0 &&
                fightOutPokemonIsJoutaiNormal(p) == 1 && (u16)tokusei != 0x11) {
                ok = 1;
            }
            break;
        case 6:
            if (!XG_ON() && (u16)tokusei == 0x29 && (direct == 1 || flag == 0x80)) {
                if (ServerStatusFlag & 0x2000) {
                    ServerWork[5] = 1;
                    ServerStatusFlag &= ~0x2000;
                } else {
                    ServerWork[5] = 0;
                }
                fightSeq_CallWazaSeq(WAZA_Mizunobeeru);
                ServerWork[3] = 0;
                return;
            }
            if (fightOutPokemonIsZokuseiDataId(p, 0xA) == 1 && (ServerStatusFlag & 0x2000) && (direct == 1 || flag == 0x80)) {
                ServerWork[5] = 2;
                fightSeq_CallWazaSeq(WAZA_Mizunobeeru);
                ServerWork[3] = 0;
                return;
            }
            if (fightOutPokemonIsZokuseiDataId(p, 0xA) == 0 && (u16)tokusei != 0x29 && fightOutPokemonIsJoutaiNormal(p) == 1) {
                ok = 1;
            }
            break;
        case 7:
            if (fightOutPokemonIsZokuseiDataId(p, 0xF) == 0 && fightOutPokemonIsJoutaiNormal(p) == 1 && tenkou != 1 &&
                (XG_ON() || (u16)tokusei != 0x28) && fightSeqRegulationOverTwoCheck(7, (u32)p) != 1) {
                fightOutPokemonInitJoutaiKeep(p);
                ok = 1;
            }
            break;
        case 5:
            if ((u16)tokusei == 7 && (direct == 1 || flag == 0x80)) {
                if (ServerStatusFlag & 0x2000) {
                    ServerWork[5] = 1;
                    ServerStatusFlag &= ~0x2000;
                } else {
                    ServerWork[5] = 0;
                }
                fightSeq_CallWazaSeq(WAZA_Juunan);
                ServerWork[3] = 0;
                return;
            }
            if ((u16)tokusei != 7 && (!XG_ON() || fightOutPokemonIsZokuseiDataId(p, 0xD) != 1) &&
                fightOutPokemonIsJoutaiNormal(p) == 1) {
                ok = 1;
            }
            break;
        case 4:
            if ((u16)tokusei == 0x11 && (direct == 1 || flag == 0x80)) {
                if (ServerStatusFlag & 0x2000) {
                    ServerWork[5] = 1;
                    ServerStatusFlag &= ~0x2000;
                } else {
                    ServerWork[5] = 0;
                }
                fightSeq_CallWazaSeq(WAZA_Meneki);
                ServerWork[3] = 0;
                return;
            }
            if ((fightOutPokemonIsZokuseiDataId(p, 3) == 1 || fightOutPokemonIsZokuseiDataId(p, 8) == 1) &&
                (ServerStatusFlag & 0x2000) && (direct == 1 || flag == 0x80)) {
                ServerWork[5] = 2;
                fightSeq_CallWazaSeq(WAZA_Meneki);
                ServerWork[3] = 0;
                return;
            }
            if (fightOutPokemonIsJoutaiNormal(p) == 1) {
                if (fightOutPokemonIsZokuseiDataId(p, 3) == 0 && fightOutPokemonIsZokuseiDataId(p, 8) == 0) {
                    if ((u16)tokusei != 0x11) {
                        ok = 1;
                    }
                } else if (fightWazaCheckWriteJoutaiDataId(fw, 0x43) == 2) {
                    fightWazaWriteJoutaiDataId(fw, 0x43, 0);
                }
            }
            break;
        }
        if (ok) {
            if (fightOutPokemonCheckWriteJoutaiDataId(p, TSUIKATbl[ServerWork[3]]) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, TSUIKATbl[ServerWork[3]], 0);
            }
            fightSeqCheckSetHensinBuffToMotoPokemon(p, 0x7C);
            if (ServerStatusFlag & 0x2000) {
                ServerStatusFlag &= ~0x2000;
                ServerWork[5] = 1;
            } else {
                ServerWork[5] = 0;
            }
            if (ServerWork[3] == 2 || (u8)(ServerWork[3] - 5) <= 1 || ServerWork[3] == 3) {
                fight_seq_tuika_param = ServerWork[3];
                ServerStatusFlag |= 0x4000;
            }
            fightSeq_CallWazaSeq(TSUIKASeqTbl[ServerWork[3]]);
            return;
        }
        ServerWork[3] = 0;
        return;
    }

    if (TSUIKATbl[ServerWork[3]] == 0 || fightOutPokemonIsJoutaiDataId(p, TSUIKATbl[ServerWork[3]]) != 1) {
        switch (ServerWork[3]) {
        case 7:
            if ((XG_ON() || (u16)tokusei != 0x14) && fightOutPokemonIsJoutaiDataId(p, 9) == 0) {
                if (fightOutPokemonCheckWriteJoutaiDataId(p, 9) == 2) {
                    fightOutPokemonWriteJoutaiDataId(p, 9, 0);
                }
                fightSeq_CallWazaSeq(TSUIKASeqTbl[ServerWork[3]]);
            }
            break;
        case 8:
            if ((u16)tokusei == 0x27 && (direct == 1 || flag == 0x80)) {
                fightSeq_JumpWazaSeq(WAZA_Seisinryoku);
                ServerWork[3] = 0;
                *out = 0;
                return;
            }
            if ((u16)tokusei != 0x27 && fightOutPokemon_GetFightActionFlag(p) == 0 &&
                fightOutPokemonCheckWriteJoutaiDataId(p, TSUIKATbl[ServerWork[3]]) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, TSUIKATbl[ServerWork[3]], 0);
            }
            break;
        case 0xA:
            if (fightOutPokemonCheckWriteJoutaiDataId(p, 0xB) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, 0xB, 0);
                fightOutPokemonWriteJoutaiDataId(attacker, 0x22, 0);
                fightWazaBiosCopy(keep, fw);
                fightSeq_CallWazaSeq(TSUIKASeqTbl[ServerWork[3]]);
            }
            break;
        case 0xB: {
            u8* trainer = (u8*)fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, attacker);
            if (trainer) {
                u32 value;
                u32 koban = fightTrainer_GetKoban(trainer);
                koban += figthOutPokemonGetLevel(attacker) * 5;
                value = 0xFFFF;
                if (koban <= 0xFFFF) {
                    value = koban;
                }
                fightTrainer_SetKoban(trainer, value);
                fightSeq_CallWazaSeq(TSUIKASeqTbl[ServerWork[3]]);
            }
            break;
        }
        case 9:
            if (fightOutPokemonIsJoutaiNormal(p) == 1) {
                ServerWork[3] = (int)(u16)HSD_Rand() % 3 + 3;
                fightSeqTuikaAct(0, 0);
                fightSeq_NextWazaSeq(-1);
            }
            break;
        case 0xC:
            fightOutPokemonWriteJoutaiDataId(p, 0x22, 0);
            fightWazaBiosCopy(keep, fw);
            fightOutPokemon_SetTameWazaFlag(p, 1);
            break;
        case 0xD:
            if (fightOutPokemonCheckWriteJoutaiDataId(p, 0xE) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, 0xE, targetId);
                fightOutPokemonSetIdBuffJoutaiDataId(p, 0xE, waza);
                for (ServerWork[5] = 0; ServerWork[5] < 5; ServerWork[5]++) {
                    if (waza == ShimeWazaNo[ServerWork[5]]) {
                        break;
                    }
                }
                fightSeq_CallWazaSeq(TSUIKASeqTbl[ServerWork[3]]);
            }
            break;
        case 0xE: {
            int damage;
            if (waza == 0x167) {
                u16 half = fightOutPokemonNowHpWaruValue(p, 1);
                damage = fightOutPokemonNowHpWaruValue(p, 2);
                if (half == damage) {
                    damage = 0;
                }
            } else {
                damage = fightWaza_GetHitDamage(fw) / 4;
            }
            if (waza != 0x167 && damage == 0) {
                damage = 1;
            }
            fightWaza_SetDamage(fw, damage);
            fightSeq_CallWazaSeq(TSUIKASeqTbl[ServerWork[3]]);
            break;
        }
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
            if (fightSeqCondChgAct(0x10, ServerWork[3] - 0xE, (u16)self, 0) == 0) {
                UserWork[0x160A4] = ServerWork[3] & 0x3F;
                UserWork[0x160A5] = 0;
                fightSeq_CallWazaSeq(WAZA_CondUpTsuikaMsg);
            }
            break;
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
            if (fightSeqCondChgAct(0x90, ServerWork[3] - 0x15, (u16)self, 0) == 0) {
                UserWork[0x160A4] = ServerWork[3] & 0x3F;
                UserWork[0x160A5] = 0;
                fightSeq_CallWazaSeq(WAZA_CondDownTsuikaMsg);
            }
            break;
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
            if (fightSeqCondChgAct(0x20, ServerWork[3] - 0x26, (u16)self, 0) == 0) {
                UserWork[0x160A4] = ServerWork[3] & 0x3F;
                UserWork[0x160A5] = 0;
                fightSeq_CallWazaSeq(WAZA_CondUpTsuikaMsg);
            }
            break;
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
            if (fightSeqCondChgAct(0xA0, ServerWork[3] - 0x2D, (u16)self, 0) == 0) {
                UserWork[0x160A4] = ServerWork[3] & 0x3F;
                UserWork[0x160A5] = 0;
                fightSeq_CallWazaSeq(WAZA_CondDownTsuikaMsg);
            }
            break;
        case 0x1D:
            if (fightOutPokemonCheckWriteJoutaiDataId(p, 0x12) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, 0x12, 0);
            }
            fightWazaBiosCopy(keep, fw);
            break;
        case 0x1E:
            if (fightOutPokemonCheckWriteJoutaiDataId(attacker, 0x13) == 2) {
                fightOutPokemonWriteJoutaiDataId(attacker, 0x13, 0);
            }
            break;
        case 0x1F:
            if (fightSeqIsDoItemGetWaza(attacker) != 0) {
                u16 atkItem = fightOutPokemonGetSoubiItemDataId(attacker);
                u32 defTokusei = fightOutPokemonGetTokuseiDataId(defender);
                u16 defItem = fightOutPokemonGetSoubiItemDataId(defender);
                if ((u16)defTokusei == 0x3C && defItem != 0) {
                    fightSeq_CallWazaSeq(WAZA_Nentyaku2);
                } else if (atkItem == 0 && defItem != 0xAF && defItem != 0 && itemDataCheckValid(defItem) == 1) {
                    fightOutPokemonDoItemSoubi(defender, 0, 0, 0);
                    fightOutPokemon_SetStockItemDataId(attacker, defItem);
                    fightSeqCheckSetHensinBuffToMotoPokemon(attacker, 0x82);
                    fightSeqCheckSetHensinBuffToMotoPokemon(defender, 0x82);
                    fightOutPokemonInitJoutaiDataId(defender, 0x36);
                    fightFloor_SetAppointItemDataId(0, defItem);
                    fightSeq_CallWazaSeq(WAZA_AddDorobou);
                }
            }
            break;
        case 0x20:
            if (fightOutPokemonCheckWriteJoutaiDataId(p, 0x16) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, 0x16, fightTargetGetTragetPtrToRelativeHostSideFightTargetId(attacker, type));
            }
            break;
        case 0x21:
            if (fightOutPokemonCheckWriteJoutaiDataId(p, 0x17) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, 0x17, 0);
            }
            break;
        case 0x22:
            fightMsgctrlSetValue(0x10, (GCuptr)p);
            fightSeq_CallWazaSeq(WAZA_Genshinochikara);
            fightMsgctrlSetValue(0x10, (GCuptr)defender);
            break;
        case 0x23:
            fightSeq_CallWazaSeq(WAZA_Kousokuspin);
            break;
        case 0x24:
            if (fightOutPokemonIsJoutaiDataId(defender, 5) == 1) {
                fightOutPokemonInitJoutaiDataId(defender, 5);
                fightSeqCheckSetHensinBuffToMotoPokemon(defender, 0x7C);
                fightSeq_CallWazaSeq(WAZA_NoMahi);
            }
            break;
        case 0x25:
            fightSeq_CallWazaSeq(WAZA_Bakadikara);
            break;
        case 0x26: {
            s32 damage = fightWaza_GetHitDamage(fw) / 3;
            if (damage == 0) {
                damage = 1;
            }
            fightWaza_SetDamage(fw, damage);
            fightSeq_CallWazaSeq(TSUIKASeqTbl[ServerWork[3]]);
            break;
        }
        case 0x35:
            if (fightOutPokemonCheckWriteJoutaiDataId(p, 0xD) == 2) {
                fightOutPokemonWriteJoutaiDataId(p, 0xD, 0);
                fightOutPokemonWriteJoutaiDataId(p, 0x22, 0);
                fightWazaBiosCopy(keep, fw);
                *out = 0;
            }
            break;
        case 0x36:
            if (!XG_ON() && (u16)tokusei == 0x3C && item != 0) {
                fightSeq_JumpWazaSeq(WAZA_Nentyaku);
                *out = 0;
            } else if (item != 0 && fightOutPokemonCheckWriteJoutaiDataId(p, 0x3D) == 2) {
                fightFloor_SetAppointItemDataId(0, item);
                fightOutPokemonWriteJoutaiDataId(p, 0x3D, 0);
                fightSeqCheckSetHensinBuffToMotoFightPokemon(p, 0xCD);
                fightOutPokemonInitJoutaiDataId(p, 0x36);
                fightSeq_CallWazaSeq(WAZA_Hatakiotosu);
            }
            break;
        case 0x3B:
            fightSeq_CallWazaSeq(WAZA_OverHeat);
            break;
        }
    }
    ServerWork[3] = 0;
}
extern "C" {

void fightSeqTuikaAct(u8 a, u8 b) {
    u8 out;
    _fightSeqTuikaActSub(a, b, &out);
    fightSeq_NextWazaSeq(out);
}

void WS_ALERT_MESSAGE_TBL(void) {
    u32* tbl = (u32*)((WsArg32Cmd*)fightSeq_GetWazaSeq())->arg;
    u32 msg;
    if (tbl != 0) {
        msg = tbl[ServerWork[5]];
    } else {
        msg = fightFloor_GetAppointMsgId(0);
    }
    fightSeqOpenMsg(msg);
    fightSeq_NextWazaSeq(5);
}

void WS_MESSAGE_TBL(void) {
    u32* tbl = (u32*)((WsArg32Cmd*)fightSeq_GetWazaSeq())->arg;
    u32 msg;
    if (tbl != 0) {
        msg = tbl[ServerWork[5]];
    } else {
        msg = fightFloor_GetAppointMsgId(0);
    }
    fightSeqOpenMsg(msg);
    fightSeq_NextWazaSeq(5);
}

void WS_MESSAGE_WAIT(void) {
    WsArg16Cmd* cmd = (WsArg16Cmd*)fightSeq_GetWazaSeq();
    if (ServerWork[7] == 1) {
        fightMainWaitFrame(cmd->arg);
        fightMenuCloseMsg();
        ServerWork[7] = 0;
    }
    fightSeq_NextWazaSeq(3);
}
}
}
}
}
}
}

void WS_ALERT_MESSAGE(void) {
    fightSeqOpenMsg(((WsArg16Cmd*)fightSeq_GetWazaSeq())->arg);
    fightSeq_NextWazaSeq(3);
}

void WS_MESSAGE(void) {
    fightSeqOpenMsg(((WsArg32Cmd*)fightSeq_GetWazaSeq())->arg);
    fightSeq_NextWazaSeq(5);
}

extern u32 NoHitMsgTbl[];
#ifdef __MWERKS__
extern u8 WAZA_ItemKoraeta[];
extern u8 WAZA_Ichigeki[];
extern u8 WAZA_Koraeta[];
#endif

#ifndef __MWERKS__
extern "C" void* fightOutPokemon_GetMotoFightPokemonPtr(FightOutPokemon*);
extern "C" void* fightPokemonGetPokemonPtr(void*);
extern "C" void pokemonBiosSetItemDataId(void*, u16);
static void xg_clearHeldItem(FightOutPokemon* defender) {
    pokemonBiosSetItemDataId(fightPokemonGetPokemonPtr(fightOutPokemon_GetMotoFightPokemonPtr(defender)), 0);
}
#endif
void WS_WAZAKOUKA_MESSAGE(void) {
    FightOutPokemon* defender;
    void* fw;
    u32 msg;
    u16 item;

    fightSeq_GetWazaSeq();
    fw = fightOutPokemon_GetFightWazaPtr(fightTargetGetPtrAsNowFightType(0x11, 0));
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    fightOutPokemonGetNicknamePtr(defender);
    item = fightOutPokemonGetSoubiItemDataId(defender);
    ServerWork[7] = 0;
    msg = 0;
    if ((fightWazaIsJoutaiDataId(fw, 0x40) == 1 && fightWazaIsJoutaiDataId(fw, 0x43) == 0) ||
        (fightWazaIsJoutaiDataId(fw, 0x40) == 1 && ServerWork[6] >= 3)) {
        msg = NoHitMsgTbl[ServerWork[6]];
    } else if (fightWazaIsMix(fw) == 0) {
        if (fightWazaIsJoutaiDataId(fw, 0x41) == 1) {
            msg = 0x4F20;
        } else if (fightWazaIsJoutaiDataId(fw, 0x42) == 1) {
            msg = 0x4F1F;
        } else if (fightWazaIsJoutaiDataId(fw, 0x43) == 1) {
            msg = 0x4E34;
        } else if (fightWazaIsJoutaiDataId(fw, 0x44) == 1) {
            msg = 0x4F1B;
        } else if (fightWazaIsJoutaiDataId(fw, 0x45) == 1) {
            msg = 0x4F29;
        } else if (fightWazaIsJoutaiDataId(fw, 0x46) == 1) {
            msg = 0x4EB4;
#ifndef __MWERKS__
            if (PortXD_IsXG()) {
                xg_clearHeldItem(defender);
            }
#endif
        } else if (fightWazaIsJoutaiDataId(fw, 0x47) == 1) {
            fightWazaInitJoutaiDataId(fw, 0x46);
            fightWazaInitJoutaiDataId(fw, 0x47);
            fightFloor_SetAppointItemDataId(0, item);
            fightFloor_SetItemPokemonPtr(0, defender);
            fightSeq_CallWazaSeq(WAZA_ItemKoraeta);
            return;
        }
    } else if (fightWazaIsJoutaiDataId(fw, 0x43) == 1) {
        msg = 0x4E34;
    } else if (fightWazaIsJoutaiDataId(fw, 0x44) == 1) {
        fightWazaInitJoutaiDataId(fw, 0x44);
        fightWazaInitJoutaiDataId(fw, 0x41);
        fightWazaInitJoutaiDataId(fw, 0x42);
        fightSeq_CallWazaSeq(WAZA_Ichigeki);
        return;
    } else if (fightWazaIsJoutaiDataId(fw, 0x46) == 1) {
        fightWazaInitJoutaiDataId(fw, 0x46);
        fightWazaInitJoutaiDataId(fw, 0x47);
#ifndef __MWERKS__
        if (PortXD_IsXG()) {
            msg = 0x4EB4;
            xg_clearHeldItem(defender);
        } else {
#endif
        fightSeq_CallWazaSeq(WAZA_Koraeta);
        return;
#ifndef __MWERKS__
        }
#endif
    } else if (fightWazaIsJoutaiDataId(fw, 0x47) == 1) {
        fightWazaInitJoutaiDataId(fw, 0x46);
        fightWazaInitJoutaiDataId(fw, 0x47);
        fightFloor_SetAppointItemDataId(0, item);
        fightFloor_SetItemPokemonPtr(0, defender);
        fightSeq_CallWazaSeq(WAZA_ItemKoraeta);
        return;
    } else if (fightWazaIsJoutaiDataId(fw, 0x45) == 1) {
        msg = 0x4F29;
    }
    if (msg) {
        fightFloor_SetWazakoukaMsgId(0, msg);
        if (fightMenuWazaKoukaMsg(msg, (GCuptr)defender, item) == 1) {
            ServerWork[7] = 1;
        }
    }
    fightSeq_NextWazaSeq(1);
}

void WS_WAZAKOUKA_SE(void) {
    void* waza;
    FightOutPokemon* attacker;
    u16 se = 0;
    fightSeq_GetWazaSeq();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    if (fightWazaIsJoutaiDataId(waza, 0x40) == 0) {
        if (fightFloor_GetEnvSndId(0) != 0) {
            if (fightWazaIsJoutaiDataId(waza, 0x41) == 1) {
                se = 0x540;
            } else if (fightWazaIsJoutaiDataId(waza, 0x42) == 1) {
                se = 0x541;
            } else if (fightWazaIsJoutaiDataId(waza, 0x43) == 1) {
                se = 0x542;
            } else if (fightWazaIsJoutaiDataId(waza, 0x45) == 1) {
                se = 0x543;
            } else {
                se = 0x544;
            }
        }
        if (se != 0) {
            GSsndPlayVolume(se, 0, 0xFF, 0);
        }
    }
    fightSeq_NextWazaSeq(1);
}

void WS_CRITICAL_MESSAGE(void) {
    FightOutPokemon* attacker;
    void* waza;
    fightSeq_GetWazaSeq();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    if (fightWaza_GetCritical(waza) == XG(2, 3) && fightWazaIsHit(waza) == 1) {
        fightFloor_SetCriticakMsgId(0, 0x4F1A);
        fightSeqOpenMsg(0x4F1A);
    }
    fightSeq_NextWazaSeq(1);
}

void WS_HP_DEC_WAIT(void) {
    s32 menu;
    FightOutPokemon* pokemon;
    u8 type = fightFloor_GetFightType(0);
    pokemon = fightTargetGetPtrAsNowFightType(((WsSideCmd*)fightSeq_GetWazaSeq())->side, 0);
    menu = fightMenuGetFightOutPokemonPtrToStatusMenuId(pokemon, type, 1);
    if (menuIsCheck(menu) == 1) {
        menuFightStatusWaitAnimeHP(menu, 1);
    }
    if (fightOutPokemonIsHinsi(pokemon) == 1) {
        fightOutPokemonSetWazaEffectDownFlag(pokemon, 1);
    }
    if (fightOutPokemonIsJoutaiDataId(pokemon, 0x14) == 1 && fightOutPokemonGetJoutaiMigawariHp(pokemon) <= 0) {
        while (1) {
            if (wazaSequenceSysLastWazaIsImpactPoint(4) == 1) break;
            GSthreadSwitch();
        }
        fightOutPokemonInitJoutaiDataId(pokemon, 0x14);
        fightSeq_CallWazaSeq(WAZA_MigawariKizetsu);
        fightOutPokemonWriteJoutaiDataId(pokemon, 0x14, 0);
        fightOutPokemonSetBuffJoutaiDataId(pokemon, 0x14, 0);
    }
    fightSeq_NextWazaSeq(2);
}

#ifndef __MWERKS__
extern "C" int (*PortXD_IgnoresSubstitute)(FightOutPokemon* attacker, FightOutPokemon* target, u16 waza);
int (*PortXD_IgnoresSubstitute)(FightOutPokemon* attacker, FightOutPokemon* target, u16 waza) = 0;
#endif
extern "C" {
void WS_HP_DEC(void) {
    u8* seq;
    u32 hitDamage;
    u8 type;
    FightOutPokemon* attacker;
    u16 waza;
    void* fw;
    u8 kind;
    int damage;
    s32 hp;
    u16 zokusei;
    FightOutPokemon* defender;
    FightOutPokemon* p;
    u16 id;

    seq = (u8*)fightSeq_GetWazaSeq();
    type = fightFloor_GetFightType(0);
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    waza = fightOutPokemon_GetUseWazaDataId(attacker);
    fw = fightOutPokemon_GetFightWazaPtr(attacker);
    damage = fightWaza_GetDamage(fw);
    hitDamage = fightWaza_GetHitDamage(fw);
    zokusei = fightWaza_GetZokusei(fw);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    if (XG_ON() || wazaCheckDarkWaza(waza) == 1) {
        kind = waza_GetZokuseiKindData(waza);
    } else {
        kind = zokuseiBiosGetWazaKind(zokusei);
        if (waza == 0xED) {
            kind = 1;
        }
    }
    if (fightWazaIsHit(fw) == 1) {
        p = fightTargetGetPtrAsNowFightType(seq[1], 0);
        u32 maxHp;
        u32 menu;
        s16 animHp;
        void* pokemon = fightOutPokemonGetPokemonPtr(p);
#ifndef __MWERKS__
        int pcIllusionBreak = 0;
#endif
        hp = pokemon_GetHp(pokemon);
        maxHp = pokemon_GetMaxHp(pokemon);
        s32 migawari = fightOutPokemonGetJoutaiMigawariHp(p);
#ifndef __MWERKS__
        if (PortXD_IsXG() && migawari != 0 && wazaDB_GetBouon(waza) == 1) {
            migawari = 0;
        }
        if (migawari != 0 && PortXD_IgnoresSubstitute != 0 && PortXD_IgnoresSubstitute(attacker, p, waza) != 0) {
            migawari = 0;
        }
#endif
        if (migawari != 0 && !(ServerStatusFlag & 0x100)) {
            if (migawari >= damage) {
                hitDamage = damage;
                migawari -= damage;
            } else {
                hitDamage = migawari;
                migawari = 0;
            }
            s32 cmpv = fightOutPokemon_GetKaigaraDamageValue(p);
            if (cmpv == 0) {
                fightOutPokemon_SetKaigaraDamageValue(p, hitDamage);
            }
            fightWaza_SetHitDamage(fw, hitDamage);
            fightOutPokemonSetJoutaiMigawariHp(p, migawari);
            fightMenuOpenMsg(0x4E9C);
            fightMainWaitFrame(0x40);
            fightMenuCloseMsg();
        } else {
            ServerStatusFlag &= ~0x100;
            if (damage < 0) {
                hp = hp - damage;
                if (hp > (s32)maxHp) {
                    hp = maxHp;
                }
            } else {
                if (hp > damage) {
                    hitDamage = damage;
                    hp = hp - damage;
                } else {
                    hitDamage = hp;
                    hp = 0;
                }
#ifndef __MWERKS__
                pcIllusionBreak = damage > 0 && p != attacker && PortXD_GetShownAs(p) != 0;
#endif
                if (ServerStatusFlag & 0x20) {
                    ServerStatusFlag &= ~0x20;
                } else {
                    s16 gaman = fightOutPokemon_GetGamanDamageValue(p);
                    gaman += damage;
                    fightOutPokemon_SetGamanDamageValue(p, gaman);
                    if (seq[1] == 0x12) {
                        id = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(attacker, type);
                        fightOutPokemon_SetGamanDamageTargetId(p, id);
                    } else {
                        fightOutPokemon_SetGamanDamageTargetId(p, fightTargetGetTragetPtrToRelativeHostSideFightTargetId(defender, type));
                    }
                    fightOutPokemonAddFightOutPokemonEnemyDamage(p, attacker, hitDamage);
                }
                if (fightOutPokemon_GetKaigaraDamageValue(p) == 0 && !(ServerStatusFlag & 0x100000)) {
                    fightOutPokemon_SetKaigaraDamageValue(p, hitDamage);
                }
                switch (kind) {
                case 1:
                    if (!(ServerStatusFlag & 0x100000) && waza != 0xDC) {
                        fightOutPokemon_SetDamageAtkValue(p, hitDamage);
                        fightOutPokemon_SetMyselfDamageAtkValue(p, hitDamage);
                        if (seq[1] == 0x12) {
                            id = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(attacker, type);
                            fightOutPokemon_SetDamageAtkTargetId(p, id);
                            fightOutPokemon_SetMyselfDamageAtkTargetId(p, id);
                        } else {
                            id = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(defender, type);
                            fightOutPokemon_SetDamageAtkTargetId(p, id);
                            fightOutPokemon_SetMyselfDamageAtkTargetId(p, id);
                        }
                    }
                    break;
                case 2:
                    if (!(ServerStatusFlag & 0x100000)) {
                        fightOutPokemon_SetDamageSpeValue(p, hitDamage);
                        fightOutPokemon_SetMyselfDamageSpeValue(p, hitDamage);
                        if (seq[1] == 0x12) {
                            id = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(attacker, type);
                            fightOutPokemon_SetDamageSpeTargetId(p, id);
                            fightOutPokemon_SetMyselfDamageSpeTargetId(p, id);
                        } else {
                            id = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(defender, type);
                            fightOutPokemon_SetDamageSpeTargetId(p, id);
                            fightOutPokemon_SetMyselfDamageSpeTargetId(p, id);
                        }
                    }
                    break;
                }
            }
            ServerStatusFlag &= ~0x100000;
            fightWaza_SetHitDamage(fw, hitDamage);
            pokemon_SetHp(pokemon, hp);
            fightSeqCheckSetHensinBuffToMotoPokemon(p, 0x83);
            menu = fightMenuGetFightOutPokemonPtrToStatusMenuId(p, type, 1);
            animHp = hp;
            if (menuIsCheck(menu) == 0) {
                fightMenuFightOutPokemonOpenStatusMenu(p, type, 1);
                fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, p, type, 0, 1);
            }
            fightMenuFightStatusStartAnimHP(menu, animHp);
#ifndef __MWERKS__
            if (pcIllusionBreak) {
                PortXD_SetShownAs(p, 0);
                PortXD_RebuildBattlerModel(p);
                fightMenuFightOutPokemonRenewStatusMenu(p, type, 1);
                if (PortXD_IllusionBroken != 0) {
                    PortXD_IllusionBroken(p);
                }
            }
#endif
        }
    } else {
        p = fightTargetGetPtrAsNowFightType(seq[1], 0);
        s32 cmpv = fightOutPokemon_GetKaigaraDamageValue(p);
        if (cmpv == 0) {
            fightOutPokemon_SetKaigaraDamageValue(p, 0xFFFF);
        }
    }
    fightSeq_NextWazaSeq(2);
}
}

void WS_EFFECT_WAIT(void) {
    FightOutPokemon* attacker;
    void* waza;
    u32 impact;
    void* cmd;
    u16 wazaId;
    FightOutPokemon* defender;
    GCuptr defTrainer;
    u8* seqTrainer;
    Sequence* seq;
    cmd = fightSeq_GetWazaSeq();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    if (cmd == 0) {
        cmd = 0;
    }
    if (attacker == 0) {
        attacker = 0;
    }
    wazaId = fightOutPokemon_GetUseWazaDataId(attacker);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    defTrainer = (GCuptr)fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, defender);
    seqTrainer = (u8*)fightTrainer_GetSequencePtr((u8*)defTrainer);
    seq = fightOutPokemon_GetSequencePtr(defender);
    if (!(ServerStatusFlag & 0x80) || wazaId == 0x90 || wazaId == 0xA4) {
        impact = ((u8*)cmd)[1];
        while (1) {
            if (wazaSequenceSysLastWazaIsImpactPoint(impact) == 1) break;
            GSthreadSwitch();
        }
        if (impact == 0 && fightWaza_GetDamage(waza) > 0 && fightWazaIsHit(waza) == 1 &&
            defTrainer != (GCuptr)fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, attacker) && seqTrainer != 0) {
            if (SEQ_LOOKFLAG(seqTrainer) != 0) {
                SEQ_LOOKSEQ(seqTrainer) = seq;
            }
            ((ModelSequence*)seqTrainer)->DoModelAnimation(4);
        }
    }
    if (impact == 3 || impact == 4) {
        fightMenuAllFightOutPokemonCloseStatusMenu(0);
        if (seqTrainer != 0 && SEQ_LOOKFLAG(seqTrainer) != 0) {
            SEQ_LOOKSEQ(seqTrainer) = 0;
        }
    }
    if (fightOutPokemon_GetUseWazaDataId(attacker) == 0xE2 && fightFloorIsUseFightTimerCommand(0) == 1) {
        fightTimerCommandInit();
        fightTimerCommandStart();
    }
    fightSeq_NextWazaSeq(2);
}

void WS_WAZA_EFFECT(void) {
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    void* waza;
    u16 wazaId;
    u8 counter;
    fightSeq_GetWazaSeq();
    fightFloor_GetFightType(0);
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    wazaId = fightOutPokemon_GetUseWazaDataId(attacker);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    if (fightWazaIsHit(waza) == 1) {
#ifndef __MWERKS__
        u32 xgFlags = ServerStatusFlag;
        if (PortXD_IsXG()) {
            xgFlags = PortXD_XG_fightSeqWazaDamageCalcHikaePokemon_1BC();
        }
        if ((xgFlags & 0x80) && wazaId != 0x90 && wazaId != 0xA4) {
#else
        if ((ServerStatusFlag & 0x80) && wazaId != 0x90 && wazaId != 0xA4) {
#endif
            fightSeq_CallWazaSeq(WAZA_Wait);
        } else {
            fightWazaDoEffectFunc(wazaId, (u32)attacker, (u32)defender, UserWork[0x160a1]);
        }
        UserWork[0x16002] = UserWork[0x16002] + 1;
        counter = UserWork[0x160a1];
        UserWork[0x160a1] = counter + 1;
        fightSeq_NextWazaSeq(1);
        return;
    }
    fightMenuAllFightOutPokemonCloseStatusMenu(0);
    fightSeqFightOutPokemonEffect(0x57, defender, 0, 1);
    fightSeq_NextWazaSeq(1);
}

void WS_DAMAGE_LOSS_ONLY(void) {
    fightSeq_GetWazaSeq();
    fightSeqDamageLoss(0, 1);
    fightSeq_NextWazaSeq(1);
}

void WS_DAMAGE_LOSS(void) {
    fightSeq_GetWazaSeq();
    fightSeqDamageLoss(1, 1);
    fightSeq_NextWazaSeq(1);
}

void fightSeqDamageLoss(u8 kind, u8 randomize) {
#ifdef __MWERKS__
    extern u16 HSD_Rand(void);
#else
    auto HSD_Rand = []() -> u16 { return (u16)::HSD_Rand(); };
#endif
    FightOutPokemon* defender;
    u16 wazaId;
    u16 item;
    void* waza;
    FightOutPokemon* attacker;
    s32 damage;
    u32 itemSoubi;
    s32 buff;
    u16 hp;
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    wazaId = fightOutPokemon_GetUseWazaDataId(attacker);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    damage = fightWaza_GetDamage(waza);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    item = fightOutPokemonGetSoubiItemDataId(defender);
    itemSoubi = fightOutPokemonGetSoubiItemSoubiDataId(defender);
    buff = figthOutPokemonGetSoubiItemBuff(defender);
    hp = pokemon_GetHp(fightOutPokemonGetPokemonPtr(defender));
#ifndef __MWERKS__
    if (PortXD_IsXG()) {
        if (randomize == 1) {
            u16 r = HSD_Rand();
            u16 mult = 100 - r % 16;
            if (damage != 0) {
                damage *= mult;
                damage /= 100;
                if (itemSoubi == 0x51) {
                    bool half = false;
                    if (wazaCheckDarkWaza(wazaId) == 1) {
                        if (buff == 0xFF) {
                            half = true;
                        }
                    } else if ((s32)fightWaza_GetZokusei(waza) == buff) {
                        if (buff == 0 || fightWazaIsJoutaiDataId(waza, 0x41) == 1) {
                            half = true;
                        }
                    }
                    if (half && fightWazaCheckWriteJoutaiDataId(waza, 0x46) == 2) {
                        fightWazaWriteJoutaiDataId(waza, 0x46, 0);
                        damage = damage / 2;
                    }
                }
                if (damage == 0) {
                    damage = 1;
                }
                fightWaza_SetDamage(waza, damage);
            }
        }
        if (hp != 1 && (itemSoubi == 0x27 || fightOutPokemonGetTokuseiDataId(defender) == 5) &&
            fightOutPokemonIsHpMantan(defender) != 0) {
            u32 seq = wazaDB_GetSeqId(wazaId);
            if (!(seq == 0x1D || seq == 0x2C || seq == 0x4D || seq == 0x68 || seq == 0x9A)) {
                fightOutPokemon_SetItemKoraetaFlag(defender, 1);
            }
        }
        if (fightOutPokemonIsJoutaiDataId(defender, 0x14) != 1 || wazaDB_GetBouon(1) == 1) {
            if ((wazaDB_GetSeqId(wazaId) == 0x65 && kind == 1) || fightOutPokemon_GetItemKoraetaFlag(defender) != 0) {
                if (!((s32)pokemon_GetHp(fightOutPokemonGetPokemonPtr(defender)) > damage)) {
                    fightWaza_SetDamage(waza, hp - 1);
                    if (fightOutPokemon_GetItemKoraetaFlag(defender) != 0) {
                        if (fightWazaCheckWriteJoutaiDataId(waza, 0x47) == 2) {
                            fightWazaWriteJoutaiDataId(waza, 0x47, 0);
                        }
                        fightFloor_SetAppointItemDataId(0, 0xC4);
                    }
                }
            }
        }
        return;
    }
#endif
    if (randomize == 1) {
        u16 r = HSD_Rand();
        u16 mult = 100 - r % 16;
        if (damage != 0) {
            damage *= mult;
            damage /= 100;
            if (damage == 0) {
                damage = 1;
            }
            fightWaza_SetDamage(waza, damage);
        }
    }
    if ((u16)itemSoubi == 0x27 && (s32)(HSD_Rand() % 100) < buff) {
        fightOutPokemon_SetItemKoraetaFlag(defender, 1);
    }
    if (fightOutPokemonIsJoutaiDataId(defender, 0x14) == 0 &&
        ((wazaDB_GetSeqId(wazaId) == 0x65 && kind == 1) || fightOutPokemonIsJoutaiDataId(defender, 0x2C) != 0 ||
         fightOutPokemon_GetItemKoraetaFlag(defender) != 0) &&
        !((s32)pokemon_GetHp(fightOutPokemonGetPokemonPtr(defender)) > damage)) {
        fightWaza_SetDamage(waza, hp - 1);
        if (fightOutPokemonIsJoutaiDataId(defender, 0x2C) != 0) {
            if (fightWazaCheckWriteJoutaiDataId(waza, 0x46) == 2) {
                fightWazaWriteJoutaiDataId(waza, 0x46, 0);
            }
        } else if (fightOutPokemon_GetItemKoraetaFlag(defender) != 0) {
            if (fightWazaCheckWriteJoutaiDataId(waza, 0x47) == 2) {
                fightWazaWriteJoutaiDataId(waza, 0x47, 0);
            }
            fightFloor_SetAppointItemDataId(0, item);
        }
    }
}

void WS_TYPE_CHECK(void) {
    fightSeq_GetWazaSeq();
    fightSeqTypeCheck(1, 1, 1, 0, 1);
}

u16 zokuseiGetWazaJoutai(u16 wazaZokusei, u16 defZokusei);
u8 fightSeqTameWazaTurnCheck(FightOutPokemon* p, u16 waza);

static inline u16 fightSeqGetMonsZokusei(u16 mons, u8 i) {
    return pokemonDB_GetZokuseiDataId(mons, i);
}

void fightSeqTypeCheckHikaePokemon(void* fp, u8 apply, u8 setFlags, u8 needPower) {
    u16 defType2;
    u16 defType1;
    FightOutPokemon* attacker;
    u16 atkType1;
    u16 atkType2;
    u16 waza;
    u16 wazaType;
    u16 iryoku;
    void* buff;
    FightWazaCopy* fw;
    u8 noHit;
    u8 noEffect;
    u16 tokusei;
    u16 mons;
    FightWazaCopy backup;

    noHit = 0;
    noEffect = 0;
    buff = fightPokemon_GetPokemonBuffPtr(fp);
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    atkType1 = fightOutPokemonGetZokuseiDataId(attacker, 0);
    atkType2 = fightOutPokemonGetZokuseiDataId(attacker, 1);
    fightOutPokemonGetTokuseiDataId(attacker);
    waza = fightOutPokemon_GetUseWazaDataId(attacker);
    iryoku = wazaDB_GetIryoku(waza);
    fw = (FightWazaCopy*)fightOutPokemon_GetFightWazaPtr(attacker);
    wazaType = fightWaza_GetZokusei(fw);
    mons = pokemon_GetPokemonDataId(buff);
    defType1 = fightSeqGetMonsZokusei(mons, 0);
    defType2 = fightSeqGetMonsZokusei(mons, 1);
    tokusei = pokemonDB_GetTokuseiDataId(mons, pokemon_GetTokuseiFlag(buff));

    if (fw) {
        backup = *fw;
    }
    if (waza != 0xA5 && wazaCheckDarkWaza(waza) != 1 && (needPower != 1 || iryoku != 0)) {
        if (apply == 1 && (atkType1 == wazaType || atkType2 == wazaType)) {
            fightWaza_SetDamage(fw, (fightWaza_GetDamage(fw) * 15) / 10);
        }
        if (tokusei == 0x1A && wazaType == 4) {
            if (setFlags == 1) {
                fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x43);
                fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
            }
            ServerWork[6] = 4;
        } else {
            figthSeqZokuseiCheckCalc(fw, zokuseiGetWazaJoutai(wazaType, defType1), waza, apply);
            if (defType1 != defType2) {
                u16 tmp1 = zokuseiGetWazaJoutai(wazaType, defType2);
                figthSeqZokuseiCheckCalc(fw, tmp1, waza, apply);
            }
        }
        if (tokusei == 0x19 && fightSeqTameWazaTurnCheck(attacker, waza) == 2 &&
            (fightWazaIsJoutaiDataId(fw, 0x41) == 0 || fightWazaIsJoutaiSousai(fw) == 1) && iryoku != 0) {
            if (setFlags == 1) {
                fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
            }
            ServerWork[6] = 3;
        }
        if (fightWazaIsJoutaiDataId(fw, 0x43) == 1) {
            fightOutPokemon_SetOutWazaKoukanaiFlag(attacker, 1);
        }
    }
    if (apply == 0) {
        if (fightWazaIsJoutaiDataId(fw, 0x40) == 1) {
            noHit = 1;
        }
        if (fightWazaIsJoutaiDataId(fw, 0x43) == 1) {
            noEffect = 1;
        }
        if (fw) {
            *fw = backup;
        }
        if (noHit == 1) {
            fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
        }
        if (noEffect == 1) {
            fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x43);
        }
    }
}
#ifndef __MWERKS__
static u32 xg_rel_80B99F00(FightOutPokemon* attacker, u16 waza, u16 wazaType, u16 defType) {
    if (waza == 0xC6 && defType == 0xB) {
        return 0x41;
    }
    if (defType == 7 && fightOutPokemonGetTokuseiDataId(attacker) == 0x5C && wazaType < 2) {
        return 0x3F;
    }
    return zokuseiGetWazaJoutai(wazaType, defType);
}
static u32 xg_WS_HAKIDASU_80(u16 waza, u16 wazaType, u16 defType) {
    if (waza == 0xC6 && defType == 0xB) {
        return 0x41;
    }
    return zokuseiGetWazaJoutai(wazaType, defType);
}
static void xg_HikaePokemon_80(void* fw) {
    s32 damage = fightWaza_GetDamage(fw);
    if (fightOutPokemonGetTokuseiDataId(fightTargetGetPtrAsNowFightType(0x12, 0)) == 0x65) {
        damage = damage * 0x4B / 100;
    }
    if (fightOutPokemonGetSoubiItemSoubiDataId(fightTargetGetPtrAsNowFightType(0x11, 0)) == 0x47) {
        damage = damage * 0x78 / 100;
    }
    fightWaza_SetDamage(fw, damage);
}
static void xg_WS_WEATHER_BALL_88(void* fw) {
    s32 damage = fightWaza_GetDamage(fw);
    if (fightOutPokemonGetTokuseiDataId(fightTargetGetPtrAsNowFightType(0x11, 0)) == 0x6A) {
        damage = damage * 0x14 / 10;
    }
    fightWaza_SetDamage(fw, damage);
}
static void xg_typeCombo(void* fw, u16 waza, u16 wazaType, u16 defType1, u16 defType2) {
    u32 t = xg_WS_HAKIDASU_80(waza, wazaType, defType1);
    if (t == 0x43) {
        return;
    }
    if (t == 0x41) {
        if (xg_WS_HAKIDASU_80(waza, wazaType, defType2) == 0x42) {
            return;
        }
        xg_HikaePokemon_80(fw);
        return;
    }
    if (t == 0x42) {
        if (xg_WS_HAKIDASU_80(waza, wazaType, defType2) != 0x41) {
            xg_WS_WEATHER_BALL_88(fw);
            return;
        }
        if (xg_WS_HAKIDASU_80(waza, wazaType, defType2) == 0x42) {
            return;
        }
        xg_HikaePokemon_80(fw);
        return;
    }
    u32 t2 = xg_WS_HAKIDASU_80(waza, wazaType, defType2);
    if (t2 == 0x41) {
        xg_HikaePokemon_80(fw);
    } else if (t2 == 0x42) {
        xg_WS_WEATHER_BALL_88(fw);
    }
}
#endif
static inline u16 fightSeqGetZokusei(FightOutPokemon* p, u8 i) {
    return fightOutPokemonGetZokuseiDataId(p, i);
}

void fightSeqTypeCheck(u8 apply, u8 next, u8 setFlags, u8 needPower, u8 size) {
    u16 defType1;
    u16 defType2;
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    u16 atkType1;
    u16 atkType2;
    u16 waza;
    u16 wazaType;
    u16 iryoku;
    FightWazaCopy* fw;
    u8 noHit;
    u8 noEffect;
    u32 tokusei;
    FightWazaCopy backup;

    noHit = 0;
    noEffect = 0;
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    atkType1 = fightOutPokemonGetZokuseiDataId(attacker, 0);
    atkType2 = fightOutPokemonGetZokuseiDataId(attacker, 1);
    fightOutPokemonGetTokuseiDataId(attacker);
    waza = fightOutPokemon_GetUseWazaDataId(attacker);
    iryoku = wazaDB_GetIryoku(waza);
    fw = (FightWazaCopy*)fightOutPokemon_GetFightWazaPtr(attacker);
    wazaType = fightWaza_GetZokusei(fw);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    defType1 = fightSeqGetZokusei(defender, 0);
    defType2 = fightSeqGetZokusei(defender, 1);
    tokusei = fightOutPokemonGetTokuseiDataId(defender);

    if (fw) {
        backup = *fw;
    }
    if (waza != 0xA5 && wazaCheckDarkWaza(waza) != 1 &&
        XG((waza != 0x137 || fightFloorGetNowTenkouDataId(0, 1) != 5),
           ((wazaDB_GetSeqId(waza) == 0x16 ? (fightOutPokemonInitJoutaiDataId(defender, 0x2B), 0) : 0), 1)) &&
        (needPower != 1 || iryoku != 0)) {
        if (apply == 1 && (atkType1 == wazaType || atkType2 == wazaType)) {
            fightWaza_SetDamage(fw, (fightWaza_GetDamage(fw) * 15) / 10);
        }
        if ((u16)tokusei == 0x1A && wazaType == 4) {
            if (setFlags == 1) {
                fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x43);
                fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
                fightOutPokemon_SetHitWazaDataId(defender, 0);
                fightOutPokemon_SetHitWazaZokuseiDataId(defender, 9);
            }
            ServerWork[6] = 4;
        } else if (fightOutPokemonIsJoutaiDataId(defender, 0x19) != 1 || (defType1 != 7 && defType2 != 7) || wazaType > 1) {
#ifndef __MWERKS__
            if (PortXD_IsXG()) {
                figthSeqZokuseiCheckCalc(fw, xg_rel_80B99F00(attacker, waza, wazaType, defType1), waza, apply);
                xg_typeCombo(fw, waza, wazaType, defType1, defType2);
                if (defType1 != defType2) {
                    figthSeqZokuseiCheckCalc(fw, xg_rel_80B99F00(attacker, waza, wazaType, defType2), waza, apply);
                }
            } else {
#endif
            u16 tmp1 = zokuseiGetWazaJoutai(wazaType, defType1);
            figthSeqZokuseiCheckCalc(fw, tmp1, waza, apply);
            if (defType1 != defType2) {
                figthSeqZokuseiCheckCalc(fw, zokuseiGetWazaJoutai(wazaType, defType2), waza, apply);
            }
#ifndef __MWERKS__
            }
#endif
        }
        if ((u16)tokusei == 0x19 && fightSeqTameWazaTurnCheck(attacker, waza) == 2 &&
            (fightWazaIsJoutaiDataId(fw, 0x41) == 0 || fightWazaIsJoutaiSousai(fw) == 1) && iryoku != 0) {
            if (setFlags == 1) {
                fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
                fightOutPokemon_SetHitWazaDataId(defender, 0);
                fightOutPokemon_SetHitWazaZokuseiDataId(defender, 9);
            }
            ServerWork[6] = 3;
        }
        if (fightWazaIsJoutaiDataId(fw, 0x43) == 1) {
            fightOutPokemon_SetOutWazaKoukanaiFlag(attacker, 1);
        }
    }
    if (apply == 0) {
        if (fightWazaIsJoutaiDataId(fw, 0x40) == 1) {
            noHit = 1;
        }
        if (fightWazaIsJoutaiDataId(fw, 0x43) == 1) {
            noEffect = 1;
        }
        if (fw) {
            *fw = backup;
        }
        if (noHit == 1) {
            fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
        }
        if (noEffect == 1) {
            fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x43);
        }
    }
    if (next == 1) {
        fightSeq_NextWazaSeq(size);
    }
}

void figthSeqZokuseiCheckCalc(void* waza, u16 type, u16 wazaId, u8 apply) {
    s32 damage;
    u8 rate;
    u16 power;
    damage = fightWaza_GetDamage(waza);
    power = wazaDB_GetIryoku(wazaId);
    if ((fightWazaIsJoutaiDataId(waza, 0x43) != 1 || apply != 0) && type != 0x3F) {
        if (type == 0x43) {
            rate = 0;
        } else if (type == 0x42) {
            rate = 5;
        } else if (type == 0x41) {
            rate = 0x14;
        } else {
            return;
        }
        if (apply == 1) {
            s32 v = damage * rate / 10;
            if (v == 0 && rate != 0) {
                v = 1;
            }
            fightWaza_SetDamage(waza, v);
        }
        switch (rate) {
        case 0:
            if (fightWazaCheckWriteJoutaiDataId(waza, type) == 2) {
                fightWazaWriteJoutaiDataId(waza, type, 0);
            }
            fightWazaInitJoutaiDataId(waza, 0x42);
            fightWazaInitJoutaiDataId(waza, 0x41);
            break;
        case 5:
            if (power != 0 && fightWazaIsHit(waza) == 1) {
                if (fightWazaIsJoutaiDataId(waza, 0x41) == 1) {
                    fightWazaInitJoutaiDataId(waza, 0x41);
                } else if (fightWazaCheckWriteJoutaiDataId(waza, type) == 2) {
                    fightWazaWriteJoutaiDataId(waza, type, 0);
                }
            }
            break;
        case 20:
            if (power != 0 && fightWazaIsHit(waza) == 1) {
                if (fightWazaIsJoutaiDataId(waza, 0x42) == 1) {
                    fightWazaInitJoutaiDataId(waza, 0x42);
                } else if (fightWazaCheckWriteJoutaiDataId(waza, type) == 2) {
                    fightWazaWriteJoutaiDataId(waza, type, 0);
                }
            }
            break;
        }
    }
}

void WS_DAMAGE_CALC(void) {
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    void* side;
    u16 wazaId;
    void* waza;
    u16 power;
    u16 type;
    s32 damage;
    fightFloorBiosGetFightFloorPtr();
    fightSeq_GetWazaSeq();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    side = fightTargetGetPtrAsNowFightType(2, defender);
    wazaId = fightOutPokemon_GetUseWazaDataId(attacker);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    power = fightWaza_GetIryoku(waza);
    type = fightWaza_GetZokusei(waza);
    damage = fightSeqWazaDamageCalc(attacker, defender, (FightOutPokemon*)side, wazaId, power, (u16)type);
    damage = damage * fightWaza_GetCritical(waza);
#ifndef __MWERKS__
    if (PortXD_IsXG()) {
        damage = (s32)((u32)damage >> 1);
    }
#endif
    damage = damage * fightWaza_GetDamageValue(waza);
    if (fightOutPokemonIsJoutaiDataId(attacker, 0x24) == 1 && type == 0xD) {
        damage *= 2;
    }
    if (fightOutPokemonIsJoutaiDataId(attacker, 0x32) == 1) {
        damage = damage * 15 / 10;
    }
#ifndef __MWERKS__
    if (PortXD_IsXG()) {
        u8 fightFloorCmpfightOutPokemonNimbleness(void* floor, FightOutPokemon* a, FightOutPokemon* b, u8 useAction);
        if (wazaDB_GetSeqId(wazaId) == 0xCB) {
            if (fightWazaCheckWriteJoutaiDataId(waza, 0x3F) == 2) {
                fightWazaWriteJoutaiDataId(waza, 0x3F, 0);
            }
        } else if (wazaCheckDarkWaza(wazaId) == 1) {
            if (wazaId == 0x84 &&
                (fightOutPokemonGetTokuseiDataId(defender) == 0x1A || fightOutPokemonIsZokuseiDataId(defender, 2) == 1)) {
                fightWazaWriteJoutaiDataId(waza, 0x43, 0);
            } else if (pokemonIsDarkPokemon(fightOutPokemonGetPokemonPtr(defender)) != 0 && wazaDB_GetSeqId(wazaId) != 0x15) {
                damage = damage * 5 / 10;
                if (fightWazaCheckWriteJoutaiDataId(waza, 0x42) == 2) {
                    if (fightOutPokemonGetTokuseiDataId(attacker) == 0x6A) {
                        damage *= 2;
                    }
                    fightWazaWriteJoutaiDataId(waza, 0x42, 0);
                }
            } else {
                damage *= 2;
                if (fightWazaCheckWriteJoutaiDataId(waza, 0x41) == 2) {
                    if (fightOutPokemonGetTokuseiDataId(defender) == 0x65) {
                        damage = damage * 0x4B / 100;
                    }
                    if (fightOutPokemonGetSoubiItemSoubiDataId(attacker) == 0x47) {
                        damage = damage * 0x78 / 100;
                    }
                    fightWazaWriteJoutaiDataId(waza, 0x41, 0);
                }
            }
        }
        if (wazaId == 0x15) {
            if (wazaDB_GetIryoku(fightOutPokemon_GetUseWazaDataId(defender)) == 0 ||
                fightFloorCmpfightOutPokemonNimbleness(0, defender, attacker, 0) == 1) {
                fightWazaWriteJoutaiDataId(waza, 0x45, 0);
            }
        }
        fightWaza_SetDamage(waza, damage);
        fightSeq_NextWazaSeq(1);
        return;
    }
#endif
    if (wazaCheckDarkWaza(wazaId) == 1) {
        if (pokemonIsDarkPokemon(fightOutPokemonGetPokemonPtr(defender)) == 1) {
            damage = damage * 5 / 10;
            if (fightWazaCheckWriteJoutaiDataId(waza, 0x42) == 2) {
                fightWazaWriteJoutaiDataId(waza, 0x42, 0);
            }
        } else {
            damage *= 2;
            if (fightWazaCheckWriteJoutaiDataId(waza, 0x41) == 2) {
                fightWazaWriteJoutaiDataId(waza, 0x41, 0);
            }
        }
    }
    fightWaza_SetDamage(waza, damage);
    fightSeq_NextWazaSeq(1);
}

void WS_CRITICAL_CHECK(void) {
    u16 species;
    FightOutPokemon* attacker;
    FightOutPokemon* target;
    void* waza;
    u16 move;
    u8 bonus2;
    u8 bonus1;
    u32 item;
    u16 rnd;
    u16 score;

    fightSeq_GetWazaSeq();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    fightOutPokemonGetTokuseiDataId(attacker);
    item = fightOutPokemonGetSoubiItemSoubiDataId(attacker);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    move = fightOutPokemon_GetUseWazaDataId(attacker);
    species = figthOutPokemonGetPokemonDataId(attacker);
    target = fightTargetGetPtrAsNowFightType(0x12, 0);
    bonus1 = 0;
    if ((u16)item == 0x3f && PC_BASE_SPECIES(species) == 0x71) {
        bonus1 = 1;
    }
    bonus2 = 0;
    if ((u16)item == 0x42 && PC_BASE_SPECIES(species) == 0x53) {
        bonus2 = 1;
    }
    score = ((u8)fightOutPokemonIsJoutaiDataId(attacker, 0xf) == 1) * 2 + (wazaDB_GetSeqId(move) == 0x2b) + (wazaDB_GetSeqId(move) == 0x4b) + (wazaDB_GetSeqId(move) == 200) + (wazaDB_GetSeqId(move) == 0xd1) + ((u16)item == 0x29) + bonus1 * 2 + bonus2 * 2;
#ifndef __MWERKS__
    if (PortXD_IsXG() && fightOutPokemonGetTokuseiDataId(attacker) == 0xC) {
        score += 1;
    }
#endif
    if (score > fight_waza_critical_data_number - 1) {
        score = fight_waza_critical_data_number - 1;
    }
    if ((u16)fightOutPokemonGetTokuseiDataId(target) != 4 && (u16)fightOutPokemonGetTokuseiDataId(target) != 0x4b &&
        fightFloor_GetFightKindDoCriticalAttackFlag(0) == 1) {
        rnd = HSD_Rand();
        if (GC_MODS(rnd, (u8)fightWazaCriticalDataBiosGetBunbo(fightWazaCriticalDataBiosGetPtr(score))) == 0) {
            fightWaza_SetCritical(waza, XG(2, 3));
        } else {
            fightWaza_SetCritical(waza, XG(1, 2));
        }
    } else {
        fightWaza_SetCritical(waza, XG(1, 2));
    }
    fightSeq_NextWazaSeq(1);
}

void WS_PP_DEC(void) {
    void* waza;
    u8 pp;
    u8 dec = 1;
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    u32 tokusei;
    u8 range;
    s8 slot;
    s8 banme;
    void* pokemon;
    fightSeq_GetWazaSeq();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    waza = fightOutPokemon_GetFightWazaPtr(attacker);
    pokemon = fightOutPokemonGetPokemonPtr(attacker);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    tokusei = (fightOutPokemonGetTokuseiDataId(defender));
    if (!(ServerStatusFlag & 0xA00)) {
        range = wazaDB_GetRangeId(fightOutPokemon_GetUseWazaDataId(attacker));
        banme = fightWaza_GetWazaBanme(waza);
        slot = banme;
        pp = pokemon_GetPokemonWazaPp(pokemon, slot);
        if (fightOutPokemon_GetNoPressureFlag(attacker) == 0) {
            switch (range) {
            case 6:
                dec = fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(0, 0x2E, 0, attacker) + 1;
                break;
            case 7:
            case 4:
                dec = fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(0, 0x2E, 2, attacker) + 1;
                break;
            default:
                if (attacker != defender && (u16)tokusei == 0x2E) {
                    dec = 2;
                }
                break;
            }
        }
        if (pp != 0) {
            fightOutPokemon_SetPassPpdecFlag(attacker, 1);
            if (pp > dec) {
                pp -= dec;
            } else {
                pp = 0;
            }
            pokemon_SetPokemonWazaPp(pokemon, slot, pp);
            fightSeqPpdecMonomane(attacker, (u8)banme, 0);
        }
    }
    ServerStatusFlag &= 0xFFFFF7FF;
    fightSeq_NextWazaSeq(1);
}

void fightSeqPpdecMonomane(FightOutPokemon* p, u8 bit, u8 arg) {
    if (fightOutPokemonIsJoutaiDataId(p, 0x10) == 0 && fightOutPokemonIsJoutaiDataId(p, 0x31) == 1) {
        u32 buff = fightOutPokemonGetBuffJoutaiDataId(p, 0x31);
        if (!(buff & (1 << bit))) {
            fightSeqCheckSetHensinBuffToMotoPokemon2(p, 0x80, bit, arg);
        }
    }
}

extern "C" {
extern s16 msgFrame;
}
#ifndef __MWERKS__
extern "C" void* fightOutPokemon_GetFightPokemonHensinBuffPtr(FightOutPokemon*);
extern "C" void pokemonBiosSetPokemonDataId(void*, u16);
static void xg_WS_KIAIDAME_64(FightOutPokemon* attacker) {
    pokemonBiosSetPokemonDataId(fightPokemonGetPokemonPtr(fightOutPokemon_GetFightPokemonHensinBuffPtr(attacker)), 0);
}
#endif
void WS_ATTACK_MESSAGE(void) {
    FightOutPokemon* p;
    u8 type = fightFloor_GetFightType(0);
    fightSeq_GetWazaSeq();
#ifndef __MWERKS__
    u32 xgFlags = ServerStatusFlag;
    if (PortXD_IsXG()) {
        xgFlags = PortXD_XG_fightSeqWazaDamageCalcHikaePokemon_1BC();
    }
    if (!(xgFlags & 0x600)) {
#else
    if (!(ServerStatusFlag & 0x600)) {
#endif
        p = fightTargetGetPtrAsNowFightType(0x11, 0);
#ifndef __MWERKS__
        if (PortXD_IsXG()) {
            xg_WS_KIAIDAME_64(p);
        }
#endif
        u8* trainer = (u8*)fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, p);
        u8* ai1 = (u8*)fightTargetGetPtr(9, trainer, fightFloor_GetFightType(0));
        u8* ai2 = (u8*)fightTargetGetPtr(0xA, trainer, fightFloor_GetFightType(0));
        u16 waza;
        Sequence* seq;
        fightOutPokemonGetNicknamePtr(p);
        waza = fightOutPokemon_GetUseWazaDataId(p);
        seq = fightOutPokemon_GetSequencePtr(p);
        fightOutPokemon_GetFightPokemonPtr(p);
        fightSeqFightOutPokemonEffect(0x9E, p, 0, 1);
        fightMenuFightOutPokemonOpenStatusMenu(p, type, 1);
        fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, p, type, 0, 1);
        if (fightMenuWazaOutMsg((GCuptr)p, waza) == 1) {
            ServerWork[7] = 2;
            msgFrame = 0x50;
        }
        if (ai1) {
            if (fightTrainerAiDB_GetParamStoreFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(ai1))) == 1) {
                fightAi_AddStoreWaza(p, ai1, waza);
                fightAi_DereteExpectWaza(p, ai1, waza);
            }
        }
        if (ai2) {
            if (fightTrainerAiDB_GetParamStoreFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(ai2))) == 1) {
                fightAi_AddStoreWaza(p, ai1, waza);
                fightAi_DereteExpectWaza(p, ai1, waza);
            }
        }
        if (seq) {
            WazaSequence* ws = (WazaSequence*)Sequence_GetWaza(seq, 0x9E, 4);
            s16 timeout = 0x120;
            while (WazaSequence_IsActive(ws)) {
                GSthreadSwitch();
                if (timeout-- <= 0) {
                    GSprint(dbgMenuGetLayerID(), 0x1E, 0x1E, 0xA000FF, "Attack Msg Eff Play");
                    timeout = 0;
                }
            }
            WazaSequence_Free(ws);
        } else {
            fightSeq_CallWazaSeq(WAZA_Wait);
        }
        fightMenuFightOutPokemonCloseStatusMenu(p, type, 0);
        ServerStatusFlag |= 0x400;
    }
    fightSeq_NextWazaSeq(1);
}

void WS_ATTACK_MESSAGE2(void) {
    void fightMenuFightOutPokemonOpenStatusMenu(FightOutPokemon* fop, u16 type, s32 flag);
    void fightMenuFightOutPokemonCloseStatusMenuAnotherMine(s32 menuId, FightOutPokemon* fop, u16 type, s32 a, s32 b);
    void fightMenuFightOutPokemonCloseStatusMenu(FightOutPokemon* fop, u16 type, s32 flag);
    FightOutPokemon* attacker;
    u32 seq;
    u16 waza;
    u16 type = (fightFloorGetStatus(0, 0, 0x14, 0));
    void* active;
    u8 msg;
    fightSeq_GetWazaSeq();
    if (!(ServerStatusFlag & 0x600)) {
        attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
        fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, attacker);
        fightOutPokemonGetNicknamePtr(attacker);
        waza = fightOutPokemonGetUseWazaDataId(attacker);
        seq = pokemonGetStatus(attacker, 0, 0xEE, 0);
        fightSeqFightOutPokemonEffect(0x9E, attacker, 0, 1);
        fightMenuFightOutPokemonOpenStatusMenu(attacker, type, 1);
        fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, attacker, type, 0, 1);
        msg = fightMenuWazaOutMsg((GCuptr)attacker, waza);
        if (seq != 0) {
            active = Sequence_GetWaza(PC_PTR(void*, seq), 0x9E, 4);
            while (WazaSequence_IsActive((WazaSequence*)active) != 0) {
                GSthreadSwitch();
            }
            WazaSequence_Free((WazaSequence*)active);
        } else {
            fightSeq_CallWazaSeq(WAZA_Wait);
        }
        if (msg == 1) {
            fightMenuCloseMsg();
        }
        fightMenuFightOutPokemonCloseStatusMenu(attacker, type, 0);
        ServerStatusFlag |= 0x400;
    }
    fightSeq_NextWazaSeq(1);
    ServerWork[7] = 0;
}

extern "C" {
u8 fightSeqGuardCheck(u8 arg, s32 flag);
}
extern "C" {
void WS_HITCHECK(void) {
#ifdef __MWERKS__
    u8 fightSeqGuardCheck(u8 arg, u16 flag);
    void fightSeqWazaSeqSet(u8 arg, u16 flag);
#endif
    u8 type = fightFloor_GetFightType(0);
    u8* seq = (u8*)fightSeq_GetWazaSeq();
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    void* fw;
    u16 waza;
    waza = WS_RD16(seq + 5);
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    u16 targetId = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(attacker, type);
    fw = fightOutPokemon_GetFightWazaPtr(attacker);
    u32 atkTokusei = fightOutPokemonGetTokuseiDataId(attacker);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    u32 defTokusei = fightOutPokemonGetTokuseiDataId(defender);
    u32 soubi = fightOutPokemonGetSoubiItemSoubiDataId(defender);
    s32 buff = figthOutPokemonGetSoubiItemBuff(defender);
    u8 tenkou = fightFloorGetNowTenkouDataId(0, 1);
    if (waza == 0xFFFF || waza == 0xFFFE) {
        if (waza == 0xFFFF && fightOutPokemonIsJoutaiDataId(defender, 0x1D) == 1 &&
            targetId == fightOutPokemonGetUserFightTargetIdJoutaiDataId(defender, 0x1D)) {
            fightSeq_NextWazaSeq(7);
        } else if (fightOutPokemonIsJoutaiKie(defender) != 0) {
            fightSeq_JumpWazaSeq(WS_RDPTR(seq + 1));
        } else if (fightSeqGuardCheck(7, 0) == 0) {
            fightSeq_NextWazaSeq(7);
        }
    } else {
        u16 zokusei;
        u8 kind;
        u8 range;
        if (waza == 0) {
            waza = fightOutPokemon_GetUseWazaDataId(attacker);
            zokusei = fightOutPokemonGetWazaZokuseiDataId(attacker);
        } else {
            zokusei = wazaDB_GetZokuseiDataId(waza);
        }
        if (XG_ON() ||
            wazaCheckDarkWaza(waza) == 1) {
            kind = waza_GetZokuseiKindData(waza);
        } else {
            kind = zokuseiBiosGetWazaKind(zokusei);
        }
        range = wazaDB_GetRangeId(waza);
        if (fightSeqRegulationCheck(waza, (u32)attacker, (u32)defender) == 1) {
            fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x45);
            fightSeq_JumpWazaSeq(WS_RDPTR(seq + 1));
        } else if (fightSeqGuardCheck(7, waza) == 0 && fightSeqWazaFloorJoutaiCheck(attacker, defender, waza) == 0) {
            u8 average = fightOutPokemon_GetAbicntAverage(attacker);
            u8 avoid = fightOutPokemon_GetAbicntAvoid(defender);
            u32 cmpv = fightOutPokemonIsJoutaiDataId(defender, 0x19);
            s8 cnt = average - 6 + (12 - avoid);
            s8 abicnt;
            u16 hit;
            u16 avg;
            if (cmpv == 1) {
                cnt = (u32)average;
            }
            abicnt = fightAbicntFitMinMax(cnt);
            avg = wazaDB_GetAvg(waza);
#ifndef __MWERKS__
            if (PortXD_IsXG()) {
                if ((u16)atkTokusei == 0x5D || (u16)defTokusei == 0x5D) {
                    hit = 100;
                } else {
                    hit = avg * fightWazaHitKakurituDataBiosGetKake(fightWazaHitKakurituDataBiosGetPtr(abicnt));
                    hit /= fightWazaHitKakurituDataBiosGetWaru(fightWazaHitKakurituDataBiosGetPtr(abicnt));
                    if ((u16)atkTokusei == 0xE) {
                        hit = (hit * 130) / 100;
                    }
                    if ((tenkou == 4 && defTokusei == 0x69) || (tenkou == 3 && (u16)defTokusei == 8)) {
                        hit = (hit * 80) / 100;
                    }
                    {
                        u32 itemDB_GetBuff(u16 id);
                        FightOutPokemon* atk = fightTargetGetPtrAsNowFightType(0x11, 0);
                        u32 atkItem = fightOutPokemonGetSoubiItemSoubiDataId(atk);
                        if (atkItem == 0x53 || (atkItem == 0x52 && wazaCheckDarkWaza(waza) == 1)) {
                            hit = ((s32)hit * (s32)itemDB_GetBuff(fightOutPokemonGetSoubiItemDataId(fightTargetGetPtrAsNowFightType(0x11, 0)))) / 100;
                        }
                    }
                    if ((u16)atkTokusei == 0x37 && kind == 1) {
                        hit = (hit * 80) / 100;
                    }
                    if ((u16)soubi == 0x16) {
                        hit = (hit * (100 - buff)) / 100;
                    }
                }
            } else
#endif
            {
            if (tenkou == 1 && wazaDB_GetSeqId(waza) == 0x98) {
                avg = 50;
            }
            hit = avg * fightWazaHitKakurituDataBiosGetKake(fightWazaHitKakurituDataBiosGetPtr(abicnt));
            hit /= fightWazaHitKakurituDataBiosGetWaru(fightWazaHitKakurituDataBiosGetPtr(abicnt));
            if ((u16)atkTokusei == 0xE) {
                hit = (hit * 130) / 100;
            }
            if (tenkou == 3 && (u16)defTokusei == 8) {
                hit = (hit * 80) / 100;
            }
            if ((u16)atkTokusei == 0x37 && kind == 1) {
                hit = (hit * 80) / 100;
            }
            if ((u16)soubi == 0x16) {
                hit = (hit * (100 - buff)) / 100;
            }
            }
            if ((s32)((u16)HSD_Rand() % 100 + 1) > (s32)hit) {
                u8 prev;
                if (fightWazaCheckWriteJoutaiDataId(fw, 0x40) == 2) {
                    fightWazaWriteJoutaiDataId(fw, 0x40, 0);
                }
                if (fightFloor_GetFightSideFightOutPokemonSideMax(0) >= 2 && (range == 4 || range == 6 || range == 2)) {
                    ServerWork[6] = 2;
                } else {
                    ServerWork[6] = 0;
                }
                prev = ServerWork[6];
                fightSeqTypeCheck(0, 0, 0, 1, 7);
                if (ServerWork[6] == 3 && (prev == 2 || prev == 0) && fightWazaIsJoutaiDataId(fw, 0x43) == 0) {
                    ServerWork[6] = prev;
                }
            } else if (waza == 0x175) {
                lbl_804EB918 = 1;
            }
            fightSeqWazaSeqSet(7, waza);
        }
    }
}
}

extern "C" {
u8 fightSeqIsAllwaysHit(u16 waza);
}
extern "C" {
u8 fightSeqWazaFloorJoutaiCheck(void* side, FightOutPokemon* target, u16 waza) {
#ifdef __MWERKS__
    void fightSeqWazaSeqSet(u8, u16);
#endif
    u8 type = fightFloor_GetFightType(0);
    u16 id;
    wazaDB_GetSeqId(waza);
    fightFloorGetNowTenkouDataId(0, 1);
    id = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(side, type);
    if (fightOutPokemonIsJoutaiDataId(target, 0x1D) == 1) {
        u16 user = fightOutPokemonGetUserFightTargetIdJoutaiDataId(target, 0x1D);
        if (user == id) {
            fightSeqWazaSeqSet(7, waza);
            return 1;
        }
    }
#ifndef __MWERKS__
    if (fightOutPokemonIsJoutaiDataId(target, PC_JOUTAI_UNTOUCHABLE) == 1 ||
        (fightOutPokemonIsJoutaiDataId(target, PC_JOUTAI_CARRIED) == 1 && !(ServerStatusFlag & 0x10000) &&
         fightOutPokemonGetUserFightTargetIdJoutaiDataId(target, PC_JOUTAI_CARRIED) != id)) {
        fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
        fightSeqWazaSeqSet(7, waza);
        return 1;
    }
#endif
    if (!(ServerStatusFlag & 0x10000) && fightOutPokemonIsJoutaiDataId(target, 0x1F) == 1) {
        fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
        fightSeqWazaSeqSet(7, waza);
        return 1;
    }
    {
        ServerStatusFlag &= 0xFFFEFFFF;
        u32 set = ServerStatusFlag & 0x20000;
        if (!set && fightOutPokemonIsJoutaiDataId(target, 0x20) == 1) {
            fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
            fightSeqWazaSeqSet(7, waza);
            return 1;
        }
    }
    {
        ServerStatusFlag &= 0xFFFDFFFF;
        u32 set = ServerStatusFlag & 0x40000;
        if (!set && fightOutPokemonIsJoutaiDataId(target, 0x21) == 1) {
            fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
            fightSeqWazaSeqSet(7, waza);
            return 1;
        }
    }
    ServerStatusFlag &= 0xFFFBFFFF;
    if (fightSeqIsTenkouHit(waza) == 1) {
        fightSeqWazaSeqSet(7, waza);
        return 1;
    }
    if (fightSeqIsAllwaysHit(waza) == 1) {
        fightSeqWazaSeqSet(7, waza);
        return 1;
    }
    return 0;
}
}

u8 fightSeqRegulationZenmetuCheck(u16 waza) {
    u8 flag = fightFloor_GetFightKindRegulationFlag(0);
    u8 suicide = menuCBRule_ProhibitionSuicide();
    u16 seq = wazaDB_GetSeqId(waza);
    if (flag == 1 && suicide == 1 && seq == 7) {
        return 1;
    }
    return 0;
}

u16 fightSeqRegulationGetJoutaiCount(u16 id, u32 arg) {
    void* pokemon;
    void* side;
    u32 trainerNum;
    u16 count;
    void* trainer;
    u16 i;
    u16 j;

    count = 0;
    side = fightTargetGetPtrAsNowFightType(2, (void*)PC_PTRV(arg));
    trainerNum = fightFloor_GetFightTypeTrainerNum(0);
    fightFloor_GetFightTypeEntryPokemonNum(0);
    for (i = 0; i < trainerNum; i++) {
        trainer = fightSideGetValidFightTrainerPtr(side, i);
        if (trainer != 0) {
            for (j = 0; j < 6; j++) {
                pokemon = fightTrainerGetValidFightPokemonPtr(trainer, j);
                if (pokemon != 0 && fightPokemonCheckFightOut(pokemon) != 0 && fightPokemonIsJoutaiDataId(pokemon, id) == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

u8 fightSeqRegulationOverTwoCheck(u16 type, u32 arg) {
    u8 flag = fightFloor_GetFightKindRegulationFlag(0);
    u8 sleep = menuCBRule_EnableSbToSleep();
    u8 ice = menuCBRule_EnableSbToIceed();
    if (flag == 1) {
        if (type == 8) {
            if (sleep != 1 && fightSeqRegulationGetJoutaiCount(type, arg) >= 1) {
                return 1;
            }
        } else if (type == 7 && ice != 1 && fightSeqRegulationGetJoutaiCount(7, arg) >= 1) {
            return 1;
        }
    }
    return 0;
}

u8 fightSeqRegulationCheck(u16 waza, u32 arg1, u32 arg2) {
    u8 flag = fightFloor_GetFightKindRegulationFlag(0);
    u8 swap = menuCBRule_EnableSkillSwap();
    u8 michidure = menuCBRule_EnableSkill_Michidure();
    u8 sonic = menuCBRule_EnableSkill_SonicBoom();
    u8 sleep = menuCBRule_EnableSbToSleep();
    menuCBRule_EnableSbToIceed();
    if (flag == 1) {
        if (waza == 0x11D) {
            if (swap != 1) {
                return 1;
            }
        } else if (waza == 0xC3 || waza == 0xC2) {
            void* side = fightTargetGetPtrAsNowFightType(2, (void*)PC_PTRV(arg1));
            s16 trainerNum = fightFloor_GetFightTypeTrainerNum(0);
            u16 nokori = fightSideGetNokoriFightPokemonNum(side, trainerNum, fightFloor_GetFightTypeEntryPokemonNum(0));
            if (nokori <= 1 && michidure != 1) {
                return 1;
            }
        } else if (waza == 0x52 || waza == 0x31) {
            if (sonic != 1) {
                return 1;
            }
        } else if (wazaDB_GetSeqId(waza) == 1) {
            u16 count = fightSeqRegulationGetJoutaiCount(8, arg2);
            if (sleep != 1 && count >= 1) {
                return 1;
            }
        }
    }
    return 0;
}

u8 fightSeqGuardCheck(u8 arg, s32 flag) {
    FightOutPokemon* attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    u16 waza = fightOutPokemon_GetUseWazaDataId(attacker);
    FightOutPokemon* defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    u8 result = 0;
    if (fightSeqIsGuard(defender, waza) == 1) {
        fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
        fightSeqWazaSeqSet(arg, flag);
        ServerWork[6] = 1;
        result = 1;
    }
    return result;
}

u8 fightSeqIsTenkouHit(u16 waza) {
#ifndef __MWERKS__
    if (PortXD_IsXG()) {
        u8 weather = fightFloorGetNowTenkouDataId(0, 1);
        if (weather == 2) {
            return waza == 0x57 || waza == 0xEF;
        }
        if (weather == 4) {
            return waza == 0x3B;
        }
        if (weather == 5) {
            return waza == 0x16A;
        }
        return 0;
    }
#endif
    u16 seq = wazaDB_GetSeqId(waza);
    if (fightFloorGetNowTenkouDataId(0, 1) == 2 && seq == 0x98) {
        return 1;
    }
    return 0;
}

u8 fightSeqIsAllwaysHit(u16 waza) {
    u16 seq = wazaDB_GetSeqId(waza);
    if (seq == 0x11 || seq == 0x4E) {
        return 1;
    }
    return 0;
}

#ifndef __MWERKS__
static u32 xg_rel_80B99DE4(FightOutPokemon* p, u32 joutai) {
    if (joutai == 1) {
        return 1;
    }
    void* side = fightTargetGetPtrAsNowFightType(2, p);
    if (fightSideIsJoutaiDataId(side, 0x4D) != 1) {
        return 0;
    }
    FightOutPokemon* attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    u32 range = wazaDB_GetRangeId(fightOutPokemon_GetUseWazaDataId(attacker));
    return (range == 6 || range == 4) ? 1 : 0;
}
#endif
u8 fightSeqIsGuard(FightOutPokemon* p, u16 waza) {
    u8 mamoru = wazaDB_GetMamoru(waza);
#ifndef __MWERKS__
    if (PortXD_IsXG()) {
        return xg_rel_80B99DE4(p, fightOutPokemonIsJoutaiDataId(p, 0x2B)) == 1 && mamoru == 1;
    }
#endif
    if (fightOutPokemonIsJoutaiDataId(p, 0x2B) == 1 && mamoru == 1) {
        return 1;
    }
    return 0;
}

void WS_GUARDCHECK(void) {
    FightOutPokemon* attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    u8 mamoru = wazaDB_GetMamoru(fightOutPokemon_GetUseWazaDataId(attacker));
    FightOutPokemon* defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    fightSeq_GetWazaSeq();
    if (XG(fightOutPokemonIsJoutaiDataId(defender, 0x2B) == 1,
           xg_rel_80B99DE4(defender, fightOutPokemonIsJoutaiDataId(defender, 0x2B)) == 1) && mamoru == 1) {
        fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
        fightSeqWazaSeqSet(5, 0);
        ServerWork[6] = 1;
        return;
    }
    fightSeq_NextWazaSeq(5);
}

void fightSeqWazaSeqSet(u8 arg, s32 flag) {
    FightOutPokemon* attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    void* waza = fightOutPokemon_GetFightWazaPtr(attacker);
    FightOutPokemon* defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    if (fightWazaIsHit(waza) == 0) {
        fightOutPokemon_SetHitWazaDataId(defender, 0);
        fightOutPokemon_SetHitWazaZokuseiDataId(defender, 9);
#ifndef __MWERKS__
        if (arg != 0)
#endif
        fightSeq_JumpWazaSeq(fightSeq_GetWazaSeqPtr_u8(1));
        return;
    }
    fightSeqMichidureCheckAct();
    if (fightSeqFightOutPokemonTokuseiCheckWazaHit(attacker, defender, flag) == 0) {
        fightSeq_NextWazaSeq(arg);
    }
}

extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_WazaEnd[];
#endif
}
extern "C" {
u8 fightSeqAttackPokemonJoutaiCheck(void);
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_PPNoneAttack[];
#endif
}
extern "C" {
u8 fightSeqBadgeCheck(FightOutPokemon* p);
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_MagicCort[];
#endif
}
extern "C" {
#ifdef __MWERKS__
extern u8 WAZA_Hiraishin[];
#endif
}
void WS_BADGECHECK(void) {
    FightOutPokemon* attacker;
    FightOutPokemon* defender;
    void* pokemon;
    fightSeq_GetWazaSeq();
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    pokemon = fightOutPokemonGetPokemonPtr(attacker);
    defender = fightTargetGetPtrAsNowFightType(0x12, 0);
    if (fightGetFightResultId() != 0) {
        ActionSeqNo = 2;
        return;
    }
    if (XG((fightOutPokemonCheckFightOut(attacker) == 0),
           (fightOutPokemonCheckFightOut(defender) != 1 || fightOutPokemonCheckFightOut(attacker) == 0)) &&
        !(ServerStatusFlag & 0x200)) {
        ServerStatusFlag |= 0x80000;
        fightSeq_JumpWazaSeq(WAZA_WazaEnd);
        return;
    }
    if (fightSeqAttackPokemonJoutaiCheck() == 0 && fightSeqFightOutPokemonTokuseiCheckWazaHitBefore(attacker, defender) == 0) {
        void* fw = fightOutPokemon_GetFightWazaPtr(attacker);
        u16 waza;
        waza = fightOutPokemon_GetUseWazaDataId(attacker);
#ifndef __MWERKS__
        if (PortXD_IsXG() && wazaDB_GetZokuseiDataId(waza) == 0) {
            u16 xgAbility = fightOutPokemonGetTokuseiDataId(attacker);
            u16 xgType = 0xFFFF;
            if (xgAbility == 0x56) {
                xgType = 0xF;
            } else if (xgAbility == 0x44) {
                xgType = 9;
            } else if (xgAbility == 1) {
                xgType = 2;
            }
            if (xgType != 0xFFFF) {
                fightWaza_SetZokusei(fw, xgType);
            }
        }
#endif
        u8 mamoru = wazaDB_GetMamoru(waza);
        u8 majikku = wazaDB_GetMajikku(waza);
        s8 banme = fightWaza_GetWazaBanme(fw);
        u8 pp;
        u32 done;
        if (banme < 0 || waza == 0xA5 || wazaCheckDarkWaza(waza) == 1) {
            pp = 0;
        } else {
            pp = pokemon_GetPokemonWazaPp(pokemon, banme);
        }
        if (pp == 0 && waza != 0xA5 && wazaCheckDarkWaza(waza) == 0 && fightOutPokemonIsJoutaiDataId(attacker, 0x22) == 0 &&
            !(ServerStatusFlag & 0x800200)) {
            if (fightWazaCheckWriteJoutaiDataId(fw, 0x40) == 2) {
                fightWazaWriteJoutaiDataId(fw, 0x40, 0);
            }
            ServerStatusFlag |= 0x80000;
            fightSeq_JumpWazaSeq(WAZA_PPNoneAttack);
            return;
        }
        ServerStatusFlag &= ~0x800000;
        done = ServerStatusFlag & 0x02000000;
        if (!done && fightOutPokemonIsJoutaiDataId(attacker, 0x22) == 0) {
            int badge = fightSeqBadgeCheck(attacker);
            if (badge != 0) {
                if (badge == 2) {
                    ServerStatusFlag |= 0x02000000;
                    return;
                }
                if (fightWazaCheckWriteJoutaiDataId(fw, 0x40) == 2) {
                    fightWazaWriteJoutaiDataId(fw, 0x40, 0);
                }
                return;
            }
        }
        ServerStatusFlag |= 0x02000000;
        if (XG(fightOutPokemonIsJoutaiDataId(defender, 0x37) == 1,
               ((PC_ABIL(u8))fightOutPokemonGetTokuseiDataId(defender) == 0x4F && fightOutPokemonGetTokuseiDataId(attacker) != 0x4F)) &&
            majikku == 1) {
            void* defFw;
            fightSeqPressurePpdecCheck(attacker, defender, 0x115);
#ifndef __MWERKS__
            if (PortXD_IsXG()) {
                fightOutPokemonWriteJoutaiDataId(defender, 0x37, 0);
                PortXD_XG_SetSavedWaza(defender, fightOutPokemon_GetUseWazaDataId(defender));
            } else
#endif
            fightOutPokemonInitJoutaiDataId(defender, 0x37);
            defFw = fightOutPokemon_GetFightWazaPtr(defender);
            fightSeq_CallWazaSeq(WAZA_MagicCort);
            if (fw && defFw) {
                fightWazaBiosCopy(defFw, fw);
                fightWaza_SetMotoWazaDataId(defFw, waza);
            }
            return;
        } else {
            fightSeqWsBadgeCheckYokodori(attacker);
            if (fightOutPokemon_GetReceivesWazaHiraishinFlag(defender) == 1) {
                fightOutPokemon_SetReceivesWazaHiraishinFlag(defender, 0);
                fightSeq_CallWazaSeq(WAZA_Hiraishin);
            }
            if (fightOutPokemonIsJoutaiDataId(defender, 0x2B) == 1 && mamoru == 1) {
                if (waza == 0xAE && fightOutPokemonIsZokuseiDataId(attacker, 7) == 0) {
                    fightSeq_NextWazaSeq(1);
                    return;
                }
                if (fightSeqTameWazaCheck(waza) == 0 || fightOutPokemonIsJoutaiDataId(attacker, 0x22) == 1) {
                    fightOutPokemonInitJoutaiKeep(attacker);
                    fightFloor_SetAttackPokemonFightWazaJoutaiDataId(0, 0x40);
                    fightOutPokemon_SetHitWazaDataId(defender, 0);
                    fightOutPokemon_SetHitWazaZokuseiDataId(defender, 9);
                    ServerWork[6] = 1;
                    fightSeq_NextWazaSeq(1);
                    return;
                }
            }
        }
        fightSeq_NextWazaSeq(1);
    }
}
extern "C++" {

static void fightSeqWsBadgeCheckYokodori(FightOutPokemon* p) {
    YokodoriData data;
    data.attacker = p;
    data.found = 0;
    fightFloorLoopValidFightOutPokemon(0, (void*)_fightSeqWsBadgecheckSubYokodori, &data, 1);
    FightOutPokemon* found = data.found;
    if (found != 0) {
        void* mine = fightOutPokemon_GetFightWazaPtr(p);
        void* theirs = fightOutPokemon_GetFightWazaPtr(found);
        if (theirs != 0 && mine != 0) {
            u16 moto = fightWaza_GetUseWazaDataId(theirs);
            fightWazaBiosCopy(theirs, mine);
            fightWaza_SetMotoWazaDataId(theirs, moto);
        }
    }
}

static s32 _fightSeqWsBadgecheckSubYokodori(void* p, u16 idx, void* data) {
    FightOutPokemon* target = (FightOutPokemon*)p;
    YokodoriData* d = (YokodoriData*)data;
    FightOutPokemon* attacker = d->attacker;
    u8 yokodori = XG_CONST(0, wazaDB_GetYokodori(fightOutPokemon_GetUseWazaDataId(attacker)));
    if (fightOutPokemonCheckFightOut(target) == 0) {
        return 1;
    }
    if (fightOutPokemonIsJoutaiDataId(target, 0x33) == 1 && yokodori == 1) {
        fightSeqPressurePpdecCheck(attacker, target, 0x121);
        fightOutPokemonInitJoutaiDataId(target, 0x33);
        fightFloor_SetAppointPokemonPtr(0, target);
        fightSeq_CallWazaSeq(WAZA_Yokodori);
        d->found = target;
    }
    return 1;
}
}

extern "C" {

}

extern "C++" { static u16 _fightSeqFightEffectStatusUpDown(u8 amount, u8 kind); }
extern "C" {
u16 fightOutPokemonGetIdBuffJoutaiDataId(FightOutPokemon* fop, u16 id);

}

extern "C++" { static void _fightSeqHinshiFriendCalc(FightOutPokemon* p); }

extern u8 lbl_804EB918;

u8 fightSeqBadgeCheck(FightOutPokemon* p) {
    void* trainer;
    fightFloor_GetFightType(0);
    fightOutPokemonGetPokemonPtr(p);
    fightTargetGetPtrAsNowFightType(2, p);
    fightOutPokemon_GetFightWazaPtr(p);
    figthOutPokemonGetLevel(p);
    trainer = fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, p);
    if (trainer == 0) {
        return 0;
    }
    fightTargetGetPtrAsNowFightType(9, trainer);
    fightTrainer_GetHeroPtr((u8*)trainer);
    fightOutPokemon_GetUseWazaDataId(p);
    fightOutPokemonGetSoubiItemDataId(p);
    fightOutPokemonGetSoubiItemSoubiDataId(p);
    pokemon_GetSeikaku(fightOutPokemonGetPokemonPtr(p));
    return 0;
}

extern "C" {
FightOutPokemon* fightSeqGetEnemyFightSideKonoyubitomareFightOutPokemonPtr(FightOutPokemon* p);
FightOutPokemon* fightSeqSelectDefensePokemonPtr(FightOutPokemon* p, u16 waza, u32 type,
                                                 FightOutPokemon* (*select)(FightOutPokemon*, u16, u32), u8 random,
                                                 u8 special, s8 rangeOverride) {
    u16 count;
    u8 range;
    u32 zokusei;
    FightOutPokemon* result = 0;
    u16 hiraishin;
    if (rangeOverride < 0) {
        range = wazaDB_GetRangeId(waza);
    } else {
        range = rangeOverride;
    }
    if (waza == 0xAE && fightOutPokemonIsZokuseiDataId(p, 7) == 0) {
        range = 5;
    }
    zokusei = wazaDB_GetZokuseiDataId(waza);
    count = fightFloorGetValidFightOutPokemonCount(0, 0, p, 1);
    hiraishin = fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(0, 0x1F, 2, p);
    switch (range) {
    case 0:
        if (count >= 2) {
            if (random == 1) {
                if (select) {
                    result = select(p, waza, type);
                } else {
                    result = fightFloorGetFightOutPokemonPtrRandom(0, 1, 2, p);
                }
            } else {
                result = fightTargetGetPtrAsNowFightType(0x12, 0);
            }
            if (special == 1) {
                u32 tokusei = fightOutPokemonGetTokuseiDataId(result);
                FightOutPokemon* konoyubi = fightSeqGetEnemyFightSideKonoyubitomareFightOutPokemonPtr(p);
                if (konoyubi) {
                    result = konoyubi;
                }
#ifndef __MWERKS__
                else if (PortXD_IsXG()) {
                    if (zokusei == 0xD) {
                        if ((u16)tokusei != 0x1F && hiraishin != 0) {
                            result = fightFloorGetFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(0, 0x1F, 1, 2, p);
                            fightOutPokemon_SetReceivesWazaHiraishinFlag(result, 1);
                        }
                    } else if (zokusei == 0xB) {
                        if ((u16)tokusei != 0x60) {
                            FightOutPokemon* drawer = fightFloorGetFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(0, 0x60, 1, 2, p);
                            if (drawer != 0) {
                                result = drawer;
                                fightOutPokemon_SetReceivesWazaHiraishinFlag(result, 1);
                            }
                        }
                    }
                }
#endif
                else if ((u16)tokusei != 0x1F && zokusei == 0xD && hiraishin != 0) {
                    result = fightFloorGetFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(0, 0x1F, 1, 2, p);
                    fightOutPokemon_SetReceivesWazaHiraishinFlag(result, 1);
                }
            }
        } else if (random == 1) {
            result = fightFloorGetFightOutPokemonPtrRandom(0, 1, 3, p);
        }
        break;
    case 1:
    case 4:
    case 6:
    case 7:
        if (random == 1) {
#ifdef __MWERKS__
            void* fightTargetGetPtr(u16, void*, u32);
#endif
            result = (FightOutPokemon*)fightTargetGetPtr(0xF, p, type);
            if (fightOutPokemonCheckFightOut(result) == 0) {
                result = fightTargetGetPtrAsNowFightType(0xE, result);
            }
        }
        break;
    case 2:
    case 3:
        if (random == 1) {
            result = fightFloorGetFightOutPokemonPtrRandom(0, 1, 2, p);
        }
        break;
    case 5:
        if (random == 1) {
            result = p;
        }
        break;
    }
    return result;
}
}

FightOutPokemon* fightSeqGetEnemyFightSideKonoyubitomareFightOutPokemonPtr(FightOutPokemon* p) {
    FightOutPokemon* t;
    void* side = fightTargetGetPtrAsNowFightType(3, p);
    FightOutPokemon* result;
    u8 type;
    u16 id;
    type = fightFloor_GetFightType(0);
    result = 0;
    if (!XG_ON() && fightSideIsJoutaiDataId(side, 0x4D) == 1 && (id = fightSideGetJoutaiUserFightTargetId(side, 0x4D)) != 0) {
        t = (FightOutPokemon*)fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(id, type);
        if (t != 0 && fightOutPokemonCheckFightOut(t) == 1) {
            result = t;
        }
    }
    return result;
}

}

extern "C" {

}

extern "C" {

}

extern "C" {

extern "C" {

extern "C" {

#pragma dont_inline on
#pragma dont_inline reset
}
}

}

static void _fightSeqStatusUpDownEffect(u16 kind, u8 target);

#pragma dont_inline on
#pragma dont_inline reset

extern "C" {
}
extern "C" {

}

extern "C" {

}
