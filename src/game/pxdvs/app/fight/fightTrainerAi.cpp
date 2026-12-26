#include <game/ppcops.h>
#include <game/pcabil.h>
#include "game/portxd_xg.h"
#include "game/gc_fused.h"
#include <dolphin/types.h>
#include <game/pcret.h>
#include <game/gcptr.h>
#include <game/statusval.h>
#ifndef M2C_MACROS_H
#define M2C_MACROS_H
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(u32)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#ifdef __cplusplus
template <int N> struct M2C_Blob { u8 b[N]; };
#define M2C_STRUCT_COPY(dst, src, size) (*(M2C_Blob<size>*)(dst) = *(M2C_Blob<size>*)(src))
#else
#define M2C_STRUCT_COPY(dst, src, size) (*(dst) = *(src))
#endif
#define M2C_CARRY 0
#define MULT_HI(a, b) ((s32)(((s64)(s32)(a) * (s64)(s32)(b)) >> 32))
#define MULTU_HI(a, b) ((u32)(((u64)(u32)(a) * (u64)(u32)(b)) >> 32))
#endif
struct FIGHT_FLOOR;
struct FightTrainer;
struct Hero;

struct FIGHT_TRAINER;
struct FightOutPokemon;
struct FightPokemon;
struct Pokemon;

extern "C" {
u16 HSD_Rand();
u16 fightTrainer_GetFightTrainerDataId(FIGHT_TRAINER*);
u8 fightTrainerDB_GetAiDataId(u16);
FightPokemon* fightOutPokemon_GetFightPokemonPtr(FightOutPokemon*);
Pokemon* fightPokemonGetPokemonPtr(FightPokemon*);
Pokemon* fightOutPokemonGetPokemonPtr(FightOutPokemon*);
u16 fightOutPokemonGetAllAbiCnt(FightOutPokemon*);
u32 fightOutPokemon_GetAbicntAverage(FightOutPokemon*);
u32 fightOutPokemon_GetAbicntNimbleness(FightOutPokemon*);
u32 fightOutPokemon_GetAbicntSpeDef(FightOutPokemon*);
u32 fightOutPokemon_GetAbicntSpeAtk(FightOutPokemon*);
u32 fightOutPokemon_GetAbicntPhyDef(FightOutPokemon*);
u32 fightOutPokemon_GetAbicntPhyAtk(FightOutPokemon*);
u16 fightOutPokemon_GetSketchWazaDataId(FightOutPokemon*);
u16 fightOutPokemon_GetLastSelectWazaDataId(FightOutPokemon*);
u16 fightOutPokemon_GetLastUseWazaDataId(FightOutPokemon*);
u16 fightOutPokemon_GetUsedItemDataId(FightOutPokemon*);
u8 fightTrainerAiGetFightPokemonPartDataId(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonBasisSubayasa(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonBasisSpeDef(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonBasisSpeAtk(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonBasisPhyDef(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonBasisPhyAtk(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonBasisMaxHp(FIGHT_TRAINER*, FightPokemon*);
u8 fightTrainerAiIsFightPokemonJoutaiNormal(FIGHT_TRAINER*, FightPokemon*);
u8 fightTrainerAiIsFightPokemonNokoriHpHikui(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonMaxHp(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonNowHp(FIGHT_TRAINER*, FightPokemon*);
PCRET(u8) fightTrainerAiGetFightPokemonLevel(FIGHT_TRAINER*, FightPokemon*);
PCRET(u16) fightTrainerAiGetFightPokemonPokemonDataId(FIGHT_TRAINER*, FightPokemon*);
u8 fightTrainerAiGetFightPokemonKeyPlayerFlag(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonSoubiItemSoubiDataId(FIGHT_TRAINER*, FightPokemon*);
u16 fightTrainerAiGetFightPokemonSoubiItemDataId(FIGHT_TRAINER*, FightPokemon*);
u8 fightTrainerAiGetFightPokemonFriend(FIGHT_TRAINER*, FightPokemon*);
u8 fightTrainerAiIsFightPokemonNokoriWazaPpHikui(FIGHT_TRAINER*, FightPokemon*, u32);
u8 fightTrainerAiGetFightPokemonWazaNowPp(FIGHT_TRAINER*, FightPokemon*, u32);
u16 fightTrainerAiGetFightPokemonWazaDataId(FIGHT_TRAINER*, FightPokemon*, u32);

u16 pokemon_GetPokemonDataId(Pokemon*);
u16 pokemonDB_GetBasisNimbleness(u16);
u16 pokemonDB_GetBasisSpeDef(u16);
u16 pokemonDB_GetBasisSpeAtk(u16);
u16 pokemonDB_GetBasisPhyDef(u16);
u16 pokemonDB_GetBasisPhyAtk(u16);
u16 pokemonDB_GetBasisMaxHp(u16);
u16 pokemon_GetNimbleness(Pokemon*);
u16 pokemon_GetSpeDef(Pokemon*);
u16 pokemon_GetSpeAtk(Pokemon*);
u16 pokemon_GetPhyDef(Pokemon*);
u16 pokemon_GetPhyAtk(Pokemon*);
s8 fightFloor_GetFightType(GCuptr);
u8 fightTrainerAiDB_GetPokemonJoutaiFlag(PCARG(u8, u16));
u8 pokemonIsJoutaiNormal(Pokemon*);
u8 fightTrainerAiDB_GetNokoriHpValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetWazaNokoriPpValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetWazaRiskFlag(PCARG(u8, u16));
u8 fightTrainerAiDB_GetWazaAvgValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetPartFlag(PCARG(u8, u16));
u8 fightTrainerAiDB_GetKeyPlayerFlag(PCARG(u8, u16));
u16 pokemon_GetFightTrainerPokemonDataId(Pokemon*);
u8 fightTrainerPokemonDB_GetPartDataId(u16);
u8 fightTrainerPokemonDB_GetKeyPlayerFlag(u16);
u8 fightPokemonIsJoutaiDataId(FightPokemon*, u16);
u16 fightPokemonGetSoubiItemSoubiDataId(FightPokemon*);
u16 fightPokemonGetSoubiItemDataId(FightPokemon*);
u8 pokemonWazaGetMaxPP(Pokemon*, PCARG(u8, u16));
u8 pokemon_GetPokemonWazaPp(Pokemon*, PCARG(u8, u32));
u16 pokemon_GetPokemonWazaDataId(Pokemon*, PCARG(u8, u32));
u16 fightTrainerAiGetFightPokemonZokuseiDataId(FIGHT_TRAINER*, FightPokemon*, u8);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataId(FIGHT_TRAINER*, FightOutPokemon*, u8);
u8 fightTrainerAiGetFightPokemonWazaMaxPp(FIGHT_TRAINER*, FightPokemon*, u32);
s32 zokuseiGetAisyouValue(u16, u16, u8);
u8 fightSeqIsTenkouHit(u16);
u8 fightSeqIsAllwaysHit(u16);
u8 wazaDB_GetRiskFlag(u16);
u8 wazaDB_GetAvg(u16);
u8 fightTrainerAiGetWazaAvg(FIGHT_TRAINER*, u16);
s32 fightTrainerAiValueAddsubDB_GetValue(u16);
s32 fightTrainerAiAddValue(s32, s32);
s32 fightTrainerAiReviseValue(s32, s32, s32);
s32 fightOutPokemonGetNowHpPercentage(FightOutPokemon*);
u8 figthPokemonGetLevel(FightPokemon*);
u16 figthPokemonGetPokemonDataId(FightPokemon*);
u8 pokemon_GetFriend(Pokemon*);
u16 pokemon_GetMaxHp(Pokemon*);
u16 pokemon_GetHp(Pokemon*);
u8 wazaDB_GetAddFightKoukaAvg(u16);
u16 wazaDB_GetIryoku(u16);
u8 wazaDB_GetPp(u16);
u8 wazaDB_GetRangeId(u16);
u8 wazaDB_GetTypeId(u16, PCARG(u8, u16));
u8 wazaIsWazaTypeId(u16, u8);
u8 fightTrainerAiIsFightPokemonNokoriHp(FIGHT_TRAINER*, FightPokemon*, s8, f32);
u16 fightOutPokemon_GetAbicntAvoid(FightOutPokemon*);
u8 fightTrainerAiDB_GetAvoidMinValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetAvoidMaxValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetNimblenessMaxValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetSpeDefMaxValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetSpeAtkMaxValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetPhyDefMaxValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetPhyAtkMaxValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetAbicntMinValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetAbicntMaxValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetItemValue(PCARG(u8, u16));
u8 fightTrainerAiDB_GetIrekaeValue(PCARG(u8, u16));
u8 fightOutPokemonIsJoutaiKaragenki(FightOutPokemon*);
u8 fightOutPokemonIsJoutaiDataId(FightOutPokemon*, u16);
u16 fightOutPokemonIsJoutaiKie(FightOutPokemon*);
u8 fightOutPokemonCheckCanOutOkWazaBanme(FightOutPokemon*, PCARG(u8, u16), u8, PCARG(u8, u16*));
PCARG(u16, u32) fightAbicntDoKakeWaru(PCARG(u8, u16), u32);
u16 pokemonDB_GetBasisPhyDef(u16);
u16 pokemonDB_GetBasisSpeDef(u16);
u8 fightTrainerAiIsFightOutPokemonJoutaiDataId(FIGHT_TRAINER*, FightOutPokemon*, u16);
u16 fightTrainerAiGetFightOutPokemonAllAbiCnt(FIGHT_TRAINER*, FightOutPokemon*);
s16 fightPokemon_GetEntryId(FightPokemon*);
u8 fightTrainerAiDB_GetTokuseiCheckFlag(PCARG(u8, u16));
u8 fightTrainerAiDB_GetZokuseiCheckFlag(PCARG(u8, u16));
GCuptr fightFloorGetFightPokemonPtrToFightTrainerPtr(GCuptr, FightPokemon*);
u16 fightTrainer_GetEnemyStoreTokuseiData(FIGHT_TRAINER*, s16);
u16 pokemonGetTokuseiDataId(Pokemon*);
PC_ABIL(s8) pokemonDB_GetTokuseiDataId(u16, PCARG(u8, u16));
u8 pokemonDB_GetZokuseiDataId(u16, u32);
u8 fightTrainerIsAllyFightTargetPtr(FIGHT_TRAINER*, void*, PCARG(u16, u32));
u16 fightOutPokemonGetTokuseiDataId(FightOutPokemon*);
u16 fightOutPokemon_GetTokuseiDataId(FightOutPokemon*);
u16 fightOutPokemonGetZokuseiDataId(FightOutPokemon*, u8);
u8 fightOutPokemonCheckFightOut(void*);
void* fightTargetGetPtrAsNowFightType(u32, void*);
u32 fightFloorLoopValidFightOutPokemon(GCuptr, s32 (*)(void*, u16, void*), void*, u8);
u8 fightTrainerAiIsFightOutPokemonTokuseiDataId(FIGHT_TRAINER*, FightOutPokemon*, u16);
u8 fightTrainerAiGetFightFloorNowTenkouDataId(FIGHT_TRAINER*, u32, u8);
PCRET(u16) fightTrainerAiGetWazaZokuseiDataId(FIGHT_TRAINER*, u16, FightOutPokemon*);
u8 wazaCheckDarkWaza(u16);
u8 wazaDB_GetZokuseiDataId(u16);
void pokemonGetMezamerupower(Pokemon*, u16*, u16*);
extern u16 expect_tokusei_data_0[];
extern u16 expect_tokusei_data_2[];
void fightOutPokemonCreateFightAction(FightOutPokemon*, u32, u32, u32, void*, s32);
extern u8 fight_action_data_turn[];
u8 fightSeqRendouWazaCheck(u32);
u16 fightTrainerAiGetFightOutPokemonWazaDataId(FIGHT_TRAINER*, FightOutPokemon*, u32);
u16 fightTrainer_GetEnemyStoreWazaData(FIGHT_TRAINER*, s16, u8);
u32 fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(FIGHT_TRAINER*, FightOutPokemon*, u32);
u16 fightTrainerAiGetFightOutPokemonWazaDataIdAry(FIGHT_TRAINER*, FightOutPokemon*, u16*, s16*, u8);
u16 fightTrainer_GetEnemyExpectWazaData(FIGHT_TRAINER*, s16, u8);
u8 fightTrainerAiGetFightPokemonWazaNowPp(FIGHT_TRAINER*, FightPokemon*, u32);
u16 fightTrainerAiGetFightPokemonWazaDataIdAry(FIGHT_TRAINER*, FightPokemon*, u16*, s16*, u8);
PCRET(u8) fightFloorGetNowTenkouDataId(GCuptr, u32);
FightOutPokemon* fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(FIGHT_TRAINER*, u32, u16, u8, u8, FightOutPokemon*);
u16 zokuseiGetWazaJoutaiAsDefenseZokuseiAry(u16, u16*, u16);
u16 fightTrainerAiGetFightPokemonZokuseiDataIdAry(FIGHT_TRAINER*, FightPokemon*, u16*);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdAry(FIGHT_TRAINER*, FightOutPokemon*, u16*);
u8 fightTrainerAiIsFightPokemonTokuseiDataId(FIGHT_TRAINER*, FightPokemon*, u16);
u16 fightTrainer_GetEnemyStoreWazaData2(FIGHT_TRAINER*, s16, u8);
u8 fightTrainer_GetEnemyTokuseiFlag(FIGHT_TRAINER*, s16);
void fightTrainer_SetEnemyTokuseiFlag(FIGHT_TRAINER*, s16, u8);
void fightTrainer_SetEnemyStoreTokuseiData(FIGHT_TRAINER*, s16, u16);
Pokemon* fightPokemon_GetPokemonBuffPtr(FightPokemon*);
u8 fightFloorCmpfightOutPokemonNimbleness(GCuptr, FightOutPokemon*, FightOutPokemon*, u8);
void* fightSeqSelectDefensePokemonPtr(FightOutPokemon*, u16, PCARG(u8, u32), void*, u32, u32, s32);
s32 fightTargetGetTragetPtrToRelativeHostSideFightTargetId(void*, PCARG(u8, u16));
void fightOutPokemonCreateFightActionAttackWaza(FightOutPokemon*, u32, u32, u32, void*, PCARG(u16, s32), s32, s8, u8);
extern u8 fightTrainerAiWazaSelectDefensePokemon[];
extern u8 fight_action_data_waza[];
u8 fightTrainer_GetEnemyStoreWazaNum(FIGHT_TRAINER*, s16);
void fightTrainer_SetEnemyStoreWazaData(FIGHT_TRAINER*, s16, u8, u16);
void fightTrainer_SetEnemyStoreWazaNum(FIGHT_TRAINER*, s16, u8);
void fightTrainer_SetEnemyExpectWazaData(FIGHT_TRAINER*, s16, u8, u16);
void* fightOutPokemon_GetFightActionBuffPtr(FightOutPokemon*);
u8 fightActionCheckValid(void*);
PCRET(s16) fightAi_ThreatEnemyValue(FIGHT_TRAINER*, FightOutPokemon*, FightOutPokemon*, s16, u32, PCARG(s8, s32), PCARG(s8, s32));
GCuptr fightFloorGetFightPokemonPtrToFightTrainerPtr(GCuptr, FightPokemon*);
u8 fightOutPokemonIsNokoriHpFollowing(FightOutPokemon*, u8);
u8 fightAi_GetTokuseiHaveFlag(GCuptr, FightOutPokemon*, u16);
StatusU32 fightFloorGetStatus(GCuptr, u32, u32, u32);
u32 fightPokemon_GetEntryId2(FightPokemon*);
u8 pokemonWazaCheckValid(Pokemon*, PCARG(u8, u16));
u16 zokuseiGetWazaJoutai(u16, u16);
u16 fightOutPokemon_GetZokuseiDataId(FightOutPokemon*, u8);
u8 fightTrainerIsAllyFightTargetPtr2(u32, FightOutPokemon*, u32);
u8 fightAi_CanMoveAppointWaza(FIGHT_TRAINER*, FightOutPokemon*, u16);
GCuptr fightFloorGetFightOutPokemonPtrToFightTrainerPtr(GCuptr, FightOutPokemon*);
u8 fightOutPokemon_GetNamakeFlag(FightOutPokemon*);
u16 fightFloorGetFightTrainerFightOutPokemonPtrAry(GCuptr, FIGHT_TRAINER*, FightOutPokemon**, u8, u8);
s16 fightOutPokemonGetFightEntryId(FightOutPokemon*);
u16 fightOutPokemonMaxHpWaruValue(FightOutPokemon*, u8);
void fightPokemon_SetAiDamage(FightPokemon*, u16, PCARG(u8, u16), s32);
s32 fightTrainerAiWazaDoWazaDamageFightPokemonFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightPokemon*, u8);
u8 fightOutPokemonCheckValid(FightOutPokemon*);
u8 fightTrainerAiIsFightOutPokemonZokuseiDataId(FIGHT_TRAINER*, FightOutPokemon*, u16);
u16 fightFloorGetFightTrainerFightPokemonPtrAry(GCuptr, FIGHT_TRAINER*, FightPokemon**, u8, u8);
}

struct TokuseiSearch {
    u32 tokusei;
    FightOutPokemon* result;
    s32 mode;
    FightOutPokemon* ref;
    FIGHT_TRAINER* trainer;
};

static u16 _fightTrainerAiGetFightPokemonTokuseiDataId(FIGHT_TRAINER*, FightPokemon*);
static u16 _fightTrainerAiGetFightOutPokemonTokuseiDataId(FIGHT_TRAINER*, FightOutPokemon*);
static s32 _fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirstSub(void*, u16, void*);

struct AllWazaValid {
    GCuptr a[2];
    GCuptr b[2];
    u16 c[2];
    s8 d[2];
    u8 e[2];
    u8 f[2];
    u8 g;
    u16 h[2][2];
    u8 k[2];
    u8 l;
    u16 m;
};
static AllWazaValid ai_allwaza_valid_tbl[0x40];
extern "C" {
struct AllWazaValidWork {
    u8 count;
    u8 unk1[3];
};
AllWazaValidWork ai_allwaza_valid_work;
}
extern "C" void fightAi_InitAllWazaValidSub(AllWazaValid*);
u8 _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza(u16);

struct ComboIdData {
    u8 kind;
    u8 flag;
    u8 pad[10];
};
class DeckTrainer {
public:
    static DeckTrainer* getDeckTrainerObj(u32 id);
    u16 getComboID(u8 index) const;
};
extern "C" {
extern ComboIdData comboid[];
u8 fightFloor_GetFightTypeFightoutPokemonNum(void* floor);
u8 pokemon_GetComboPartner(Pokemon* poke, u8 idx, u8 kind);

struct FIGHT_FLOOR {
    u8 _draft[1];
};
struct FightTrainer {
    u8 _draft[1];
};
struct Hero {
    u8 _draft[1];
};

extern "C" {
s32 fightAi_AttackResult(FIGHT_TRAINER* t, FightOutPokemon* def, u16 waza1, u16 waza2, u16 damage);
u8 fightAi_CreateAllWazaValid_GetDefense(u16 waza, u8 value);
u8 fightAi_GetWazaCombValue(FightOutPokemon** fops, u16 dmg[][2], u8* power);
void fightAi_InitAllWazaValid();
u8 fightAi_WazaSuccessProbability(FIGHT_TRAINER* t, FightOutPokemon* self, FightOutPokemon** ary, u16 waza);
s16 fightFloorGetFightPokemonEntryCntInc(FIGHT_FLOOR* floor);
void fightPokemonCreate(FightTrainer* trainer, FightPokemon* fp, Pokemon* p, s16 entry);
u8 fightTrainerAiDB_GetPokemonDataOrderAceBossFlag(PCARG(u8, u16) id);
u8 fightTrainerAiDB_GetPokemonDataOrderOutFlag(PCARG(u8, u16) id);
u8 fightTrainerAiDB_GetPokemonSelectRandomFlag(PCARG(u8, u16) id);
void fightTrainerAiSortFirstSelectPokemonAry(FIGHT_TRAINER* trainer, Hero* hero, Pokemon** list, u16 count, u16 limit);
u8 fightTrainerAi_SelComboPartner(Pokemon** party, Pokemon** out, u8 num, FIGHT_TRAINER* t);
void* fightTrainer_GetFightPokemonPtr(u8* t, u16 i);
StatusU32 heroGetStatus(Hero* hero, u32 selector, u16 index);
void* memcpy(void* dst, const void* src, size_t n);
bool pokemonCheckFightOut(Pokemon* pokemon);
bool pokemonCheckValid(Pokemon* pokemon);
void* wazaDB_GetFightTrainerAiWazaHitFuncPtr(u16 id);
extern s32 jtbl_3691;
extern s32 jtbl_3692;
extern s32 jtbl_3693;
extern "C" const u16 NemuraseWazaTbl[6] = {
    47, 79, 95, 142, 147, 320
};
extern "C" const u16 KonranWazaTbl[5] = {
    48, 109, 186, 298, 207
};
extern "C" const u16 joutaiIzyouWazaTbl[18] = {
    47, 79, 95, 142, 147, 320, 77, 139, 92, 48, 109, 186, 298, 207, 78, 86, 137, 261
};
extern "C" const u16 statusUpWazaTbl[42] = {
    96, 1, 1, 159, 1, 1, 336, 1, 1, 106, 2, 1, 110, 2, 1, 74, 4, 1, 104, 7, 1, 14, 1, 2, 112, 2, 2, 151, 2, 2, 334,
    2, 2, 97, 3, 2, 294, 4, 2, 133, 5, 2
};
extern "C" const u16 statusDownWazaTbl[54] = {
    45, 1, 1, 39, 2, 1, 43, 2, 1, 81, 3, 1, 28, 6, 1, 108, 6, 1, 134, 6, 1, 148, 6, 1, 230, 7, 1, 204, 1, 2, 297, 1,
    2, 103, 2, 2, 371, 2, 2, 178, 3, 2, 184, 3, 2, 313, 4, 2, 319, 5, 2, 369, 7, 2
};
extern "C" const u16 statusUpKinomiTbl[7] = {
    15, 16, 17, 18, 19, 20, 21
};
extern "C" const u16 DokuWazaTbl[3] = {
    77, 139, 92
};
extern "C" const u16 MahiWazaTbl[3] = {
    78, 86, 137
};
extern "C" const u16 YakedoWazaTbl[1] = {
    261
};
extern "C" const u16 moukakeiTbl[4] = {
    66, 65, 68, 67
};
}
extern "C++" {
static u16 _fightTrainerAiSortFirstSelectPokemonArySubSelect(FIGHT_TRAINER* p0, Hero* p1, Pokemon** p2, unsigned short p3, unsigned char p4, Pokemon** p5);
}

}

extern "C" {
extern "C" {
u32 fightTrainerAiGetFightOutPokemonAbiCntSubayasa(FIGHT_TRAINER* t, FightOutPokemon* a);
}
}

extern "C" {
#ifndef __MWERKS__
static inline u8 aiPickTied(const u8* buf, u32 rnd, u32 n, u32 limit) {
    u32 i;
    if (n == 0 || n > 0x40) {
        return 0;
    }
    i = buf[GC_MODS(rnd, n)];
    return i < limit ? (u8)i : 0;
}
#endif
}

extern "C" {
extern "C" {
u8 fightFloor_GetFightTypeTrainerNum(void* floor);
u8 fightFloor_GetFightTypeEntryPokemonNum(void* floor);
u8 pokemon_GetLevel(Pokemon* poke);
PCRET(u16) fightTrainerAiGetFightOutPokemonNowHp(FIGHT_TRAINER* t, FightOutPokemon* a);
u8 fightTrainerAiWazaDoWazaHitFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
u8 fightTrainerAiIsWazaTypeId(FIGHT_TRAINER* t, u16 waza, u8 type);
s32 fightTrainerAiWazaDoWazaDamageFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*, u8);
u32 fightSideGetHikaeFightPokemonNum(void* side, u16 trainerNum, u16 a, u16 b);
s32 fightAi_GetEnemyWazaAndFlag(FIGHT_TRAINER* t, FightPokemon* p, u16* out, u8 idx);
s32 fightTrainerAiAddValueByAddsubDataId(s32 value, FIGHT_TRAINER* t, u16 id);
}
}

extern "C" {
extern "C" {
extern "C" {
PCRET(u16) fightTrainerAiGetWazaIryoku(FIGHT_TRAINER* t, u16 waza);
s8 pokemonSearchWazaDataId(Pokemon* pokemon, u16 waza);
s32 fightOutPokemonGetBuffJoutaiDataId(FightOutPokemon* fop, u16 id);
u8 fightTrainerAiIsWazaTypeId(FIGHT_TRAINER* t, u16 waza, u8 type);
u8 fightFloorCheckHuuinWazaFightOutPokemon(void* floor, FightOutPokemon* pokemon, u16 wazaId);
u16 fightOutPokemon_GetMotoWazaDataId(FightOutPokemon* fop);
u16 fightOutPokemon_GetFightoutTurnCount(FightOutPokemon* fop);
u8 fightTrainerAiIsFightPokemonZokuseiDataId(FIGHT_TRAINER* t, FightPokemon* p, u16 z);
u16 fightOutPokemonNowHpWaruValue(FightOutPokemon* fop, u8 waru);
}
}
}

extern "C" {
#ifndef __MWERKS__
extern "C" u16 pc_metronome_first_mod_move;
extern "C" u32* waza_data_number;
static bool pcAiModMove(u32 id) {
    return pc_metronome_first_mod_move != 0 && id >= pc_metronome_first_mod_move && id < *waza_data_number;
}
#endif
}

extern "C" {
extern "C" {
void* fightTargetGetPtr(u16 slotType, void* ptr, u16 type);
u8 fightTrainerAiDB_GetStrokeValue(PCARG(u8, u16) id);
}
}

extern "C" {
#define AI_STROKE_ISSUE(v, n, type, res)                                                                      \
    {                                                                                                         \
        if ((v).a[n] != 0 && (v).c[n] != 0 && (v).c[n] != 0x176 && (v).c[n] != 0x163) {                       \
            FightOutPokemon* target_;                                                                         \
            s32 targetId_;                                                                                    \
            switch ((v).e[n]) {                                                                               \
            case 0:                                                                                           \
                target_ = (FightOutPokemon*)fightTargetGetPtr(0xF, (FightOutPokemon*)(v).a[n], type);         \
                break;                                                                                        \
            case 1:                                                                                           \
                target_ = (FightOutPokemon*)fightTargetGetPtr(0x10, (FightOutPokemon*)(v).a[n], type);        \
                break;                                                                                        \
            default:                                                                                          \
                target_ = (FightOutPokemon*)fightTargetGetPtr(0xF, (FightOutPokemon*)(v).a[n], type);         \
                break;                                                                                        \
            }                                                                                                 \
            targetId_ = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target_, type);                \
            fightOutPokemonCreateFightActionAttackWaza((FightOutPokemon*)(v).a[n], 0, 0x13, 0, fight_action_data_waza,\
                                                       (v).c[n], targetId_, (v).d[n], 0);                     \
            res;                                                                                              \
        }                                                                                                     \
    }
#define AI_STROKE_VALUE(v, value, j, n)                                                                       \
    value = n = 0;                                                                                            \
    for (j = 0; j < 2; j++) {                                                                                 \
        if ((v).a[j] != 0) {                                                                                  \
            n++;                                                                                              \
            value += (v).f[j];                                                                                \
        }                                                                                                     \
    }                                                                                                         \
    if (n == ai_allwaza_valid_work.count) {                                                                         \
        value = GC_DIVS(value, ai_allwaza_valid_work.count);                                \
    }
}

extern "C" {
extern "C++" {
struct PokemonSave {
    u8 data[0xC4];
    PokemonSave& operator=(const PokemonSave& o) {
        memcpy(this, &o, 0xC4);
        return *this;
    }
};
struct FightPokemonSaveC8 {
    s32 v[4];
};
struct FightPokemonSaveE0 {
    s32 v[8];
};
struct FightPokemonSave100 {
    s32 v[0x80];
};
struct FightPokemonSave {
    s32 unk00;
    PokemonSave pokemon;
    FightPokemonSaveC8 unkC8;
    s16 unkD8;
    u8 unkDA;
    u8 unkDB;
    u8 unkDC;
    u8 unkDD;
    u16 unkDE;
    FightPokemonSaveE0 unkE0;
    FightPokemonSave100 unk100;
};
}
}

extern "C" {
extern "C" {
static inline u16 randIndex(u16 num) {
    s32 r = HSD_Rand();
    return r % num;
}
}
}

extern "C" {
struct ExpectWazaData {
    u16 mons;
    u16 waza[8];
};
}

extern "C" {
extern "C" {
extern ExpectWazaData expect_waza_data[];
#ifndef __MWERKS__
extern "C" u16 pc_expect_waza_data_rows;
u16 pc_expect_waza_data_rows = 0x96;
#endif
void fightTrainerInitEnemyPokemonFightOutStatus(void* trainer, u8 mode);
s32 fightTrainerAiWazaDoWazaDamageFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*, u8);
void fightTrainer_SetEnemyExpectWazaNum(u8* t, s16 id, u8 v);
void fightTrainer_SetEnemyNowhp1banhikuiFlag(u8* t, s16 id, u8 v);
void fightTrainer_SetEnemyLv1banhikuiFlag(u8* t, s16 id, u8 v);
void fightTrainer_SetEnemyDefense1banhikuiFlag(u8* t, s16 id, u8 v);
void fightTrainer_SetEnemyBadwazaHaveFlag(u8* t, s16 id, u8 v);
void fightTrainer_SetEnemyParam1bantakaiFlag(u8* t, s16 id, u8 v);
void* fightTypeDataBiosGetPtr(u32 id);
u8 fightTypeDataBiosGetFightoutPokemonNum(void* data);
FightOutPokemon* fightTrainerGetValidFightOutPokemonPtr(void* trainer, u16 index);
u8 fightOutPokemonCheckFightActionSelect(FightOutPokemon* fop, u8 create);
void fightOutPokemonInitFightActionBuff(FightOutPokemon* fop);
FightOutPokemon* fightTrainerGetNoActionFightOutPokemonPtr(void* trainer, u16 index);
u8 fightFloorCheckFightActionFightOutPokemonIrekaeSelect(void* floor, FightOutPokemon* pokemon, FightOutPokemon** out);
s32 fightTrainerAiSelectFightActionIrekae(FIGHT_TRAINER* trainer, FightOutPokemon* pokemon, void* target);
u8 fightFloor_GetFightKindUseItemFlag(void* floor);
u8 fightTrainerAiSelectFightActionItem(FIGHT_TRAINER* trainer, FightOutPokemon* pokemon, void* target);
u8 fightOutPokemonCheckFightActionWazaSelect(FightOutPokemon* fop, u8 create);
void fightFloorSortFightOutPokemonPtrArySub(void* floor, FightOutPokemon** ary, u16 count, u8 useAction);
void fightTrainerAiSetEnemyPokemon(FIGHT_TRAINER* t);
void fightAi_FixedAct(FIGHT_TRAINER* trainer, void* target);
void fightAi_CreateAllWazaValid(FIGHT_TRAINER* trainer, FightOutPokemon** move, u8 count);
void fightAiCombo_ActContinue(FIGHT_TRAINER* trainer, FightOutPokemon* pokemon, void* target);
void fightAi_CheckDoFightActionStroke(FIGHT_TRAINER* trainer);
void fightAiCombo_Act(FIGHT_TRAINER* trainer, FightOutPokemon** ary, PCARG(u8, u16) count, void* target);
void fightTrainerAiSelectFightActionWaza(FIGHT_TRAINER* trainer, FightOutPokemon* pokemon, void* target);
}
}

extern "C" { void fightTrainerAiSetAllyPokemon(FIGHT_TRAINER* t); }
extern "C" { FightOutPokemon** fightAi_JudgeMoveFightOutPokemon(GCuptr t, FightOutPokemon** ary, u16* count); }
extern "C" { u8 fightTrainerAiCheckDoFightActionIrekae(FIGHT_TRAINER* t); }
extern "C" { u8 fightTrainerAiCheckDoFightActionItem(FIGHT_TRAINER* t); }
extern "C" { PCRET(u16) fightTrainerAiGetFightOutPokemonPokemonDataId(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { s32 fightTrainerAiGetFightOutPokemonNowHpPercentage(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { PCRET(u8) fightTrainerAiGetFightOutPokemonLevel(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { PCRET(u16) fightTrainerAiGetPokemonDataDefense(FIGHT_TRAINER* t, u16 id); }
extern "C" { u16 fightTrainerAiGetFightOutPokemonBasisMaxHp(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { u16 fightTrainerAiGetFightOutPokemonBasisPhyAtk(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { u16 fightTrainerAiGetFightOutPokemonBasisPhyDef(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { u16 fightTrainerAiGetFightOutPokemonBasisSpeAtk(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { u16 fightTrainerAiGetFightOutPokemonBasisSpeDef(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { u16 fightTrainerAiGetFightOutPokemonBasisSubayasa(FIGHT_TRAINER* t, FightOutPokemon* a); }
extern "C" { void fightAi_AddStoreTokusei(FightOutPokemon* a, FIGHT_TRAINER* t); }
extern "C" { s32 fightAi_CopyAllWazaValidTable(AllWazaValid* dst, AllWazaValid* src); }
extern "C" { u8 fightAi_LateDefPokeThanAllyPoke(FightOutPokemon** ary, FightOutPokemon* self); }
extern "C" { u16 fightAi_GetWazaZokuseiData_ThinkWeatherBall(u16 waza, u16 weather); }
extern "C" { u32 fightAi_AppointWazaKoukaFlag(FightOutPokemon* a, FightOutPokemon* b, u16 zokusei); }
extern "C" { u8 fightAi_DamageKizetsuFlag(FightOutPokemon** ary, s32 damage); }
extern "C" { u8 fightAi_PokemonTokuseiMoukaFlag(FightOutPokemon* a); }

extern "C" {
extern "C" {
void fightTrainerAiSelectFightAction(FIGHT_TRAINER* trainer, void* target) {
    FightOutPokemon* p;
    int num;
    u8 count = 0;
    u8 i;
    FightOutPokemon* list[8];
    u16 found;
    fightTrainerAiSetEnemyPokemon(trainer);
    fightTrainerAiSetAllyPokemon(trainer);
    num = fightTypeDataBiosGetFightoutPokemonNum(fightTypeDataBiosGetPtr((u32)target));
    for (i = 0; i < num; i++) {
        p = fightTrainerGetValidFightOutPokemonPtr(trainer, i);
        if (p && fightOutPokemonCheckFightActionSelect(p, 1) != 0) {
            fightOutPokemonInitFightActionBuff(p);
        }
    }
    fightAi_FixedAct(trainer, target);
    found = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, list, 1, 1);
#ifdef __MWERKS__
    fightAi_CreateAllWazaValid(trainer, fightAi_JudgeMoveFightOutPokemon((GCuptr)trainer, list, &found), found);
#else
    {
        FightOutPokemon** moved_ = fightAi_JudgeMoveFightOutPokemon((GCuptr)trainer, list, &found);
        fightAi_CreateAllWazaValid(trainer, moved_, found);
    }
#endif
    for (i = 0; i < num; i++) {
        FightOutPokemon* p = fightTrainerGetNoActionFightOutPokemonPtr(trainer, i);
        if (p) {
            fightAiCombo_ActContinue(trainer, p, target);
        }
    }
    fightAi_CheckDoFightActionStroke(trainer);
    if (fightTrainerAiCheckDoFightActionIrekae(trainer) == 1) {
        for (i = 0; i < num; i++) {
            FightOutPokemon* p = fightTrainerGetNoActionFightOutPokemonPtr(trainer, i);
            if (p && fightFloorCheckFightActionFightOutPokemonIrekaeSelect(0, p, 0) == 0) {
                fightTrainerAiSelectFightActionIrekae(trainer, p, target);
            }
        }
    }
    if (fightFloor_GetFightKindUseItemFlag(0) == 1 && fightTrainerAiCheckDoFightActionItem(trainer) == 1) {
        for (i = 0; i < num; i++) {
            FightOutPokemon* p = fightTrainerGetNoActionFightOutPokemonPtr(trainer, i);
            if (p) {
                fightTrainerAiSelectFightActionItem(trainer, p, target);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        list[i] = 0;
    }
    for (count = 0, i = 0; i < num; i++) {
        FightOutPokemon* p = fightTrainerGetNoActionFightOutPokemonPtr(trainer, i);
        if (p) {
            list[count++] = p;
        }
    }
    if (count) {
        fightAiCombo_Act(trainer, list, (u16)count, target);
    }
    for (i = 0; i < 8; i++) {
        list[i] = 0;
    }
    for (count = 0, i = 0; i < num; i++) {
        FightOutPokemon* p = fightTrainerGetNoActionFightOutPokemonPtr(trainer, i);
        if (p && fightOutPokemonCheckFightActionWazaSelect(p, 1) == 0) {
            list[count++] = p;
        }
    }
    if (count) {
        fightFloorSortFightOutPokemonPtrArySub(0, list, 8, 0);
        for (i = 0; i < count; i++) {
            if (list[i]) {
                fightTrainerAiSelectFightActionWaza(trainer, list[i], target);
            }
        }
    }
}

void fightTrainerAiSetEnemyPokemon(FIGHT_TRAINER* t) {
    FightOutPokemon* enemies[8];
    u32 damage[8];
    s32 percent[8];
    u16 wazaIds[8];
    FightOutPokemon* allies[8];
    u32 param[8];
    u16 enemyNum;
    u16 allyNum;
    u16 i;
    s32 maxPercent;
    FightOutPokemon* e;
    FightOutPokemon* a;
    s16 entry;
    u16 j;
    u16 k;
    u16 mons;
    u16 minHp;
    u16 minDef;
    u16 waza;
    u8 minLv;
    s32 maxParam;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    fightTrainerInitEnemyPokemonFightOutStatus(t, 1);
    for (i = 0; i < 8; i++) {
        damage[i] = 0;
        param[i] = 0;
    }
    enemyNum = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, enemies, 0, 1);
    allyNum = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, allies, 1, 1);
    minHp = 0xFFFF;
    maxPercent = -0xFFFF;
    minDef = 0xFFFF;
    maxParam = -0xFFFF;
    minLv = 0xFF;
    for (i = 0; i < enemyNum; i++) {
        e = enemies[i];
        if (e) {
            entry = fightOutPokemonGetFightEntryId(e);
            if ((s16)entry >= 0) {
                mons = fightTrainerAiGetFightOutPokemonPokemonDataId(t, e);
                u16 hp;
                u16 wazaNum = fightTrainerAiGetFightOutPokemonWazaDataIdAry(t, e, wazaIds, 0, 0);
                {
                    u16 v = fightTrainerAiGetFightOutPokemonNowHpPercentage(t, e);
                    if (minHp > v) {
                        minHp = v;
                    }
                }
                {
                    u8 lv = fightTrainerAiGetFightOutPokemonLevel(t, e);
                    if (minLv > lv) {
                        minLv = lv;
                    }
                }
                {
                    u16 def = fightTrainerAiGetPokemonDataDefense(t, mons);
                    if (minDef > def) {
                        minDef = def;
                    }
                }
                param[i] += fightTrainerAiGetFightOutPokemonBasisMaxHp(t, e);
                param[i] += fightTrainerAiGetFightOutPokemonBasisPhyAtk(t, e);
                param[i] += fightTrainerAiGetFightOutPokemonBasisPhyDef(t, e);
                param[i] += fightTrainerAiGetFightOutPokemonBasisSpeAtk(t, e);
                param[i] += fightTrainerAiGetFightOutPokemonBasisSpeDef(t, e);
                param[i] += fightTrainerAiGetFightOutPokemonBasisSubayasa(t, e);
                param[i] *= fightTrainerAiGetFightOutPokemonLevel(t, e);
                if (maxParam < (s32)param[i]) {
                    maxParam = param[i];
                }
                fightAi_AddStoreTokusei(e, t);
                hp = pokemon_GetHp(fightOutPokemonGetPokemonPtr(e));
                for (j = 0; j < allyNum; j++) {
                    a = allies[j];
                    if (a) {
                        for (k = 0; k < wazaNum; k++) {
                            waza = wazaIds[k];
                            if (waza != 0 && waza != 0x176 && (XG_ON() || fightTrainerAiGetWazaZokuseiDataId(t, waza, e) != 9) &&
                                fightTrainerAiIsWazaTypeId(t, waza, 1) != 0) {
                                damage[i] += fightTrainerAiWazaDoWazaDamageFunc(t, e, waza, a, 0);
                                percent[i] = (s32)(damage[i] * 100) / (s32)hp;
                            }
                        }
                    }
                }
                if (maxPercent < percent[i]) {
                    maxPercent = percent[i];
                }
#ifdef __MWERKS__
                for (j = 0; j < 0x96; j++) {
#else
                for (j = 0; j < pc_expect_waza_data_rows; j++) {
#endif
                    s32 cmpv = pokemon_GetPokemonDataId(fightOutPokemonGetPokemonPtr(e));
                    u32 rf_t = expect_waza_data[j].mons;
                    if (rf_t == cmpv) {
                        for (u16 k_loop = 0; k_loop < 8; k_loop++) {
                            u16 waza = expect_waza_data[j].waza[k_loop];
                            if (waza == 0 || fightTrainer_GetEnemyExpectWazaData(t, entry, k_loop) != 0) {
                                break;
                            }
                            fightTrainer_SetEnemyExpectWazaData(t, entry, k_loop, waza);
                            fightTrainer_SetEnemyExpectWazaNum((u8*)t, entry, enemyNum);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < enemyNum; i++) {
        e = enemies[i];
        if (e) {
            entry = fightOutPokemonGetFightEntryId(e);
            if (entry >= 0) {
                mons = fightTrainerAiGetFightOutPokemonPokemonDataId(t, e);
                if ((s32)minHp >= fightTrainerAiGetFightOutPokemonNowHpPercentage(t, e)) {
                    fightTrainer_SetEnemyNowhp1banhikuiFlag((u8*)t, entry, 1);
                }
                if (minLv >= fightTrainerAiGetFightOutPokemonLevel(t, e)) {
                    fightTrainer_SetEnemyLv1banhikuiFlag((u8*)t, entry, 1);
                }
                if (minDef >= fightTrainerAiGetPokemonDataDefense(t, mons)) {
                    fightTrainer_SetEnemyDefense1banhikuiFlag((u8*)t, entry, 1);
                }
                if (maxPercent <= percent[i]) {
                    fightTrainer_SetEnemyBadwazaHaveFlag((u8*)t, entry, 1);
                }
                if (maxParam <= (s32)param[i]) {
                    fightTrainer_SetEnemyParam1bantakaiFlag((u8*)t, entry, 1);
                }
            }
        }
    }
}
}
}

extern "C" {
void fightTrainerAiSetAllyPokemon(FIGHT_TRAINER* t) {
    s32 damage;
    FightOutPokemon* o;
    FightPokemon* fp;
    FightPokemon* pokes[24];
    u16 outCount;
    u16 pokeCount;
    u16 i;
    u16 j;
    u16 wazas[8];
    u16 k;
    FightOutPokemon* outs[8];
    outCount = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, outs, 0, 1);
    pokeCount = fightFloorGetFightTrainerFightPokemonPtrAry(0, t, pokes, 1, 1);
    for (i = 0; i < pokeCount; i++) {
        fp = pokes[i];
        if (fp != 0) {
            for (j = 0; j < outCount; j++) {
                o = outs[j];
                if (o != 0 && fightOutPokemonGetFightEntryId(o) >= 0) {
                    u16 n = fightTrainerAiGetFightOutPokemonWazaDataIdAry(t, o, wazas, 0, 0);
                    int maxHp = (fightOutPokemonMaxHpWaruValue(o, 1));
                    for (k = 0; k < n; k++) {
                        damage = 0;
                        u16 waza = wazas[k];
                        if (waza != 0 && waza != 0x176 && (XG_ON() || fightTrainerAiGetWazaZokuseiDataId(t, waza, o) != 9)) {
                            u32 index;
                            if (fightTrainerAiIsWazaTypeId(t, waza, 1) == 1) {
                                damage = fightTrainerAiWazaDoWazaDamageFightPokemonFunc(t, o, waza, fp, 0);
                            }
                            index = j + k;
                            fightPokemon_SetAiDamage(fp, index, 0, damage * 100 / maxHp);
                            fightPokemon_SetAiDamage(fp, index, 1, waza);
                        }
                    }
                }
            }
        }
    }
}

s32 fightTrainerAiAddValue(s32 value, s32 delta) {
    if (delta > 0) {
        if (value + delta > 200) {
            value = 200;
        } else {
            value += delta;
        }
    } else if (delta < 0) {
        if (value + delta < -200) {
            value = -200;
        } else {
            value += delta;
        }
    }
    return value;
}

s32 fightTrainerAiReviseValue(s32 value, s32 a, s32 b) {
    s16 ratio = (u8)a * 100 / 100;
    s16 delta = (ratio - 50) * b / 50;
    return fightTrainerAiAddValue(value, delta);
}

s32 fightTrainerAiAddValueByAddsubDataId(s32 value, FIGHT_TRAINER* t, u16 id) {
    return fightTrainerAiAddValue(value, fightTrainerAiValueAddsubDB_GetValue(id));
}

s32 fightTrainerAiReviseValueByAddsubDataId(s32 value, s32 x, FIGHT_TRAINER* t, u16 id) {
    return fightTrainerAiReviseValue(value, x, fightTrainerAiValueAddsubDB_GetValue(id));
}

s32 fightTrainerAiGetValueAryMaxBanme(s32* valueAry, u16 count, u8 useRandom)
{
    s32 banmeAry[16];
    s32 max = -200;
    u16 tieCount = 0;
    u16 i;
    u16 idx;

    for (i = 0; i < 16; i++) {
        banmeAry[i] = -1;
    }
    for (i = 0; i < count; i++) {
        if (max < valueAry[i]) {
            max = valueAry[i];
        }
    }
    for (i = 0; i < count; i++) {
        if (max <= valueAry[i]) {
            banmeAry[tieCount] = i;
            tieCount++;
        }
        if (tieCount >= 16) {
            break;
        }
    }
    if (tieCount == 0) {
        return -1;
    }
    if (tieCount == 1) {
        idx = 0;
    } else if (useRandom == 1) {
        idx = HSD_Rand() % tieCount;
    } else {
        idx = 0;
    }
    return banmeAry[idx];
}

PCRET(u16) fightTrainerAiGetWazaZokuseiDataId(FIGHT_TRAINER* t, u16 waza, FightOutPokemon* a) {
    u16 hidden;
    u8 ai;
    u8 weather;
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    weather = fightTrainerAiGetFightFloorNowTenkouDataId(t, 0, 1);
#ifndef __MWERKS__
    if (PortXD_IsXG()) {
        if (wazaDB_GetZokuseiDataId(waza) == 0) {
            u16 tk = fightOutPokemonGetTokuseiDataId(a);
            if (tk == 0x56) {
                return 0xF;
            }
            if (tk == 0x44) {
                return 9;
            }
            if (tk == 1) {
                return 2;
            }
        }
        return (u8)wazaDB_GetZokuseiDataId(waza);
    }
#endif
    if (fightTrainerAiDB_GetZokuseiCheckFlag(ai) == 1) {
        if (waza == 0xa5 || wazaCheckDarkWaza(waza) == 1 || waza == 0xf8 || waza == 0x161) {
            return 9;
        }
        if (waza == 0xed) {
            pokemonGetMezamerupower(fightOutPokemonGetPokemonPtr(a), 0, &hidden);
            return hidden;
        } else if (waza == 0x137) {
            if (weather == 2) {
                hidden = 0xb;
            } else if (weather == 3) {
                hidden = 5;
            } else if (weather == 1) {
                hidden = 0xa;
            } else if (weather == 4) {
                hidden = 0xf;
            } else if (weather == 5) {
                hidden = 0;
            } else {
                hidden = 0;
            }
            return hidden;
        }
        return wazaDB_GetZokuseiDataId(waza);
    }
    return 9;
}

u8 fightTrainerAiGetWazaAddKoukaAvg(FIGHT_TRAINER* t, u16 waza) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return wazaDB_GetAddFightKoukaAvg(waza);
}

PCRET(u16) fightTrainerAiGetWazaIryoku(FIGHT_TRAINER* t, u16 waza) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return wazaDB_GetIryoku(waza);
}

u8 fightTrainerAiGetWazaTypeId(FIGHT_TRAINER* t, u16 waza, u32 idx) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return wazaDB_GetTypeId(waza, idx);
}

u8 fightTrainerAiIsWazaTypeId(FIGHT_TRAINER* t, u16 waza, u8 type) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return wazaIsWazaTypeId(waza, type);
}

u8 fightTrainerAiGetWazaAvg(FIGHT_TRAINER* t, u16 waza) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    if (fightSeqIsTenkouHit(waza) == 1) {
        return 100;
    }
    if (fightSeqIsAllwaysHit(waza) == 1) {
        return 100;
    }
    return wazaDB_GetAvg(waza);
}

u8 fightTrainerAiIsWazaAvgTakai(FIGHT_TRAINER* t, u16 waza) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 avg = fightTrainerAiGetWazaAvg(t, waza);
    u8 value = fightTrainerAiDB_GetWazaAvgValue(ai);
    u32 result = avg >= value;
    return result;
}

u8 fightTrainerAiGetWazaRangeId(FIGHT_TRAINER* t, u16 waza) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return wazaDB_GetRangeId(waza);
}

u8 fightTrainerAiGetWazaPp(FIGHT_TRAINER* t, u16 waza) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return wazaDB_GetPp(waza);
}

u8 fightTrainerAiGetWazaRiskFlag(FIGHT_TRAINER* t, u16 waza) {
    if (fightTrainerAiDB_GetWazaRiskFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t))) == 1) {
        return wazaDB_GetRiskFlag(waza);
    }
    return 0;
}

u8 fightTrainerAiGetFightPokemonFriend(FIGHT_TRAINER* t, FightPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetFriend(fightPokemonGetPokemonPtr(a));
}

u16 fightTrainerAiGetFightPokemonSoubiItemDataId(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightPokemonGetSoubiItemDataId(p);
}

u16 fightTrainerAiGetFightPokemonSoubiItemSoubiDataId(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightPokemonGetSoubiItemSoubiDataId(p);
}

u16 fightTrainerAiGetFightPokemonWazaDataId(FIGHT_TRAINER* t, FightPokemon* p, u32 idx) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    fightPokemonGetPokemonPtr(p);
    return pokemon_GetPokemonWazaDataId(fightPokemonGetPokemonPtr(p), idx);
}

u8 fightTrainerAiGetFightPokemonWazaNowPp(FIGHT_TRAINER* t, FightPokemon* p, u32 idx) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    fightPokemonGetPokemonPtr(p);
    return pokemon_GetPokemonWazaPp(fightPokemonGetPokemonPtr(p), idx);
}

u8 fightTrainerAiGetFightPokemonWazaMaxPp(FIGHT_TRAINER* t, FightPokemon* p, u32 idx) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    fightPokemonGetPokemonPtr(p);
    return pokemonWazaGetMaxPP(fightPokemonGetPokemonPtr(p), idx);
}

u8 fightTrainerAiIsFightPokemonNokoriWazaPpHikui(FIGHT_TRAINER* t, FightPokemon* p, u32 idx) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 nowPp = fightTrainerAiGetFightPokemonWazaNowPp(t, p, idx);
    u8 maxPp = fightTrainerAiGetFightPokemonWazaMaxPp(t, p, idx);
    u8 value = fightTrainerAiDB_GetWazaNokoriPpValue(ai);
    s32 percent = GC_DIVS(nowPp * 100, maxPp);
    u32 result = percent <= value;
    return result;
}

u16 fightTrainerAiGetFightPokemonZokuseiDataId(FIGHT_TRAINER* t, FightPokemon* p, u8 idx) {
    u8 type = fightFloor_GetFightType(0);
    u8 ai;
    u16 id;
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    id = pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(p));
    if (fightTrainerAiDB_GetZokuseiCheckFlag(ai) == 1) {
        if (fightTrainerIsAllyFightTargetPtr(t, p, type) == 0) {
            return pokemonDB_GetZokuseiDataId(id, idx);
        }
        return pokemonDB_GetZokuseiDataId(id, idx);
    }
    return 9;
}
}

static u16 _fightTrainerAiGetFightPokemonTokuseiDataId(FIGHT_TRAINER* t, FightPokemon* p) {
    u8 ai;
    Pokemon* pokemon;
    s16 entry;
    fightFloor_GetFightType(0);
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    pokemon = fightPokemonGetPokemonPtr(p);
    entry = fightPokemon_GetEntryId(p);
    if (fightTrainerAiDB_GetTokuseiCheckFlag(ai) == 1) {
        GCuptr owner = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, p);
        if (owner != (GCuptr)t) {
            return fightTrainer_GetEnemyStoreTokuseiData(t, entry);
        }
        return pokemonGetTokuseiDataId(pokemon);
    }
    return 0;
}

extern "C" {
u8 fightTrainerAiIsFightPokemonTokuseiDataId(FIGHT_TRAINER* t, FightPokemon* p, u16 tokusei) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    if (tokusei == 0) {
        return 0;
    }
    return (u16)_fightTrainerAiGetFightPokemonTokuseiDataId(t, p) == tokusei;
}

u8 fightTrainerAiIsFightPokemonZokuseiDataId(FIGHT_TRAINER* t, FightPokemon* p, u16 z) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    if (z == (u16)fightTrainerAiGetFightPokemonZokuseiDataId(t, p, 0) || z == (u16)fightTrainerAiGetFightPokemonZokuseiDataId(t, p, 1)) {
        return 1;
    }
    return 0;
}

u16 fightTrainerAiGetFightPokemonZokuseiDataIdAry(FIGHT_TRAINER* t, FightPokemon* p, u16* out) {
    u16 count = 0;
    u8 i;
    for (i = 0; i < 2; i++) {
        u16 z = fightTrainerAiGetFightPokemonZokuseiDataId(t, p, i);
        if (z != 9) {
            out[count++] = z;
        }
    }
    return count;
}

u16 fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(FIGHT_TRAINER* t, FightPokemon* p, u16 zokusei, s16 hit) {
    u16 ary[2];
    u16 count;
    u16 result;
    if (zokusei == 9) {
        return 0x3f;
    }
    if (fightTrainerAiIsFightPokemonTokuseiDataId(t, p, 0x1a) == 1 && zokusei == 4) {
        return 0x43;
    }
    count = fightTrainerAiGetFightPokemonZokuseiDataIdAry(t, p, ary);
    if (count == 0) {
        return 0x3f;
    }
    result = zokuseiGetWazaJoutaiAsDefenseZokuseiAry(zokusei, ary, count);
    if (fightTrainerAiIsFightPokemonTokuseiDataId(t, p, 0x19) == 1 && result != 0x41 && hit > 0) {
        return 0x43;
    }
    return result;
}

s32 fightTrainerAiGetFightPokemonZokuseiAisyouValue(FIGHT_TRAINER* t, FightPokemon* p, u8 x) {
    u8 i;
    s32 sum;
    u16 prev = 9;
    sum = 0;
    for (i = 0; i < 2; i++) {
        u16 z = fightTrainerAiGetFightPokemonZokuseiDataId(t, p, i);
        if (z == 9) {
            continue;
        }
        if (prev == z) {
            break;
        }
        prev = z;
        sum += zokuseiGetAisyouValue(z, 0, x);
    }
    return sum;
}

PCRET(u16) fightTrainerAiGetFightPokemonPokemonDataId(FIGHT_TRAINER* t, FightPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return figthPokemonGetPokemonDataId(a);
}

PCRET(u8) fightTrainerAiGetFightPokemonLevel(FIGHT_TRAINER* t, FightPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return figthPokemonGetLevel(a);
}

u16 fightTrainerAiGetFightPokemonNowHp(FIGHT_TRAINER* t, FightPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetHp(fightPokemonGetPokemonPtr(a));
}

u16 fightTrainerAiGetFightPokemonMaxHp(FIGHT_TRAINER* t, FightPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetMaxHp(fightPokemonGetPokemonPtr(a));
}

u8 fightTrainerAiIsFightPokemonNokoriHpHikui(FIGHT_TRAINER* t, FightPokemon* p) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u16 nowHp = fightTrainerAiGetFightPokemonNowHp(t, p);
    u16 maxHp = fightTrainerAiGetFightPokemonMaxHp(t, p);
    u8 value = fightTrainerAiDB_GetNokoriHpValue(ai);
    s32 percent = nowHp * 100 / maxHp;
    u32 result = percent <= value;
    return result;
}

u8 fightTrainerAiIsFightPokemonNokoriHp(FIGHT_TRAINER* t, FightPokemon* p, s8 mode, f32 rate) {
    u16 now;
    u16 max;
    s32 threshold;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    now = fightTrainerAiGetFightPokemonNowHp(t, p);
    max = fightTrainerAiGetFightPokemonMaxHp(t, p);
    if (rate == 0.0f) {
        rate = 1.0f;
    }
    threshold = (s32)(max * rate);
    if (mode == 0) {
        if (now == threshold) {
            return 1;
        }
    } else if (mode > 0) {
        if (now >= threshold) {
            return 1;
        }
    } else if (mode < 0 && now <= threshold) {
        return 1;
    }
    return 0;
}

s32 fightTrainerAiGetFightOutPokemonNowHpPercentage(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemonGetNowHpPercentage(a);
}

u8 fightTrainerAiIsFightPokemonJoutaiNormal(FIGHT_TRAINER* t, FightPokemon* p) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t))) == 1) {
        return pokemonIsJoutaiNormal(fightPokemonGetPokemonPtr(p));
    }
    return 1;
}

u16 fightTrainerAiGetFightOutPokemonPhyAtk(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetPhyAtk(fightOutPokemonGetPokemonPtr(a));
}

u16 fightTrainerAiGetFightOutPokemonPhyDef(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetPhyDef(fightOutPokemonGetPokemonPtr(a));
}

u16 fightTrainerAiGetFightOutPokemonSpeAtk(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetSpeAtk(fightOutPokemonGetPokemonPtr(a));
}

u16 fightTrainerAiGetFightOutPokemonSpeDef(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetSpeDef(fightOutPokemonGetPokemonPtr(a));
}

u16 fightTrainerAiGetFightPokemonSubayasa(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemon_GetNimbleness(fightPokemonGetPokemonPtr(p));
}

u16 fightTrainerAiGetFightPokemonBasisMaxHp(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemonDB_GetBasisMaxHp(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(p)));
}

u16 fightTrainerAiGetFightPokemonBasisPhyAtk(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemonDB_GetBasisPhyAtk(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(p)));
}

u16 fightTrainerAiGetFightPokemonBasisPhyDef(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemonDB_GetBasisPhyDef(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(p)));
}

u16 fightTrainerAiGetFightPokemonBasisSpeAtk(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemonDB_GetBasisSpeAtk(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(p)));
}

u16 fightTrainerAiGetFightPokemonBasisSpeDef(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemonDB_GetBasisSpeDef(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(p)));
}

u16 fightTrainerAiGetFightPokemonBasisSubayasa(FIGHT_TRAINER* t, FightPokemon* p) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return pokemonDB_GetBasisNimbleness(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(p)));
}

u8 fightTrainerAiGetFightPokemonKeyPlayerFlag(FIGHT_TRAINER* t, FightPokemon* p) {
    u8 ai;
    u16 id;
    fightFloor_GetFightType(0);
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    id = pokemon_GetFightTrainerPokemonDataId(fightPokemonGetPokemonPtr(p));
    if (fightTrainerAiDB_GetKeyPlayerFlag(ai) == 1) {
        return fightTrainerPokemonDB_GetKeyPlayerFlag(id);
    }
    return 0;
}

u8 fightTrainerAiGetFightPokemonPartDataId(FIGHT_TRAINER* t, FightPokemon* p) {
    u8 ai;
    u16 id;
    fightFloor_GetFightType(0);
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    id = pokemon_GetFightTrainerPokemonDataId(fightPokemonGetPokemonPtr(p));
    if (fightTrainerAiDB_GetPartFlag(ai) == 1) {
        return fightTrainerPokemonDB_GetPartDataId(id);
    }
    return 1;
}

u8 fightTrainerAiIsFightPokemonJoutaiDataId(FIGHT_TRAINER* t, FightPokemon* p, u16 id) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t))) == 1) {
        return fightPokemonIsJoutaiDataId(p, id);
    }
    return 0;
}

PCRET(u8) fightTrainerAiGetFightOutPokemonFriend(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonFriend(t, p);
}

u16 fightTrainerAiGetFightOutPokemonSoubiItemDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonSoubiItemDataId(t, p);
}

u16 fightTrainerAiGetFightOutPokemonSoubiItemSoubiDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonSoubiItemSoubiDataId(t, p);
}

u16 fightTrainerAiGetFightOutPokemonWazaDataId(FIGHT_TRAINER* t, FightOutPokemon* a, u32 idx) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonWazaDataId(t, p, idx);
}

u8 fightTrainerAiGetFightOutPokemonWazaNowPp(FIGHT_TRAINER* t, FightOutPokemon* a, u32 idx) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonWazaNowPp(t, p, idx);
}

u8 fightTrainerAiIsFightOutPokemonNokoriWazaPpHikui(FIGHT_TRAINER* t, FightOutPokemon* a, u32 idx) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiIsFightPokemonNokoriWazaPpHikui(t, p, idx);
}

u16 fightTrainerAiGetFightOutPokemonZokuseiDataId(FIGHT_TRAINER* t, FightOutPokemon* a, u8 idx) {
    u8 type = fightFloor_GetFightType(0);
    if (fightTrainerAiDB_GetZokuseiCheckFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t))) == 1) {
        if (fightTrainerIsAllyFightTargetPtr(t, a, type) == 0) {
            return fightOutPokemonGetZokuseiDataId(a, idx);
        }
        return fightOutPokemonGetZokuseiDataId(a, idx);
    }
    return 9;
}
}

static u16 _fightTrainerAiGetFightOutPokemonTokuseiDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 type = fightFloor_GetFightType(0);
    u8 ai;
    s16 entry;
    Pokemon* pokemon;
    PC_ABIL(u8) tokusei0;
    PC_ABIL(u8) tokusei1;
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    entry = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(a));
    pokemon = fightOutPokemonGetPokemonPtr(a);
    tokusei0 = pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(pokemon), 0);
    tokusei1 = pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(pokemon), 1);
    if (fightTrainerAiDB_GetTokuseiCheckFlag(ai) == 1) {
        if (fightTrainerIsAllyFightTargetPtr(t, a, type) == 0) {
            u16 stored = fightTrainer_GetEnemyStoreTokuseiData(t, entry);
            u16 result;
            u8 i;
            if (stored != 0) {
                return stored;
            }
            result = 0;
            for (i = 0; i < 0x44; i++) {
                if (expect_tokusei_data_2[i] == pokemon_GetPokemonDataId(pokemon)) {
                    result = tokusei1;
                    break;
                }
            }
            if (result == 0) {
                result = tokusei0;
            }
            for (i = 0; i < 8; i++) {
                if (expect_tokusei_data_0[i] == pokemon_GetPokemonDataId(pokemon)) {
                    result = 0;
                    break;
                }
            }
            return result;
        }
        return fightOutPokemonGetTokuseiDataId(a);
    }
    return 0;
}

extern "C" {
u8 fightTrainerAiIsFightOutPokemonTokuseiDataId(FIGHT_TRAINER* t, FightOutPokemon* a, u16 tokusei) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    if (tokusei == 0) {
        return 0;
    }
    return (u16)_fightTrainerAiGetFightOutPokemonTokuseiDataId(t, a) == tokusei;
}

u8 fightTrainerAiIsFightOutPokemonZokuseiDataId(FIGHT_TRAINER* t, FightOutPokemon* a, u16 z) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    if (z == (u16)fightTrainerAiGetFightOutPokemonZokuseiDataId(t, a, 0) || z == (u16)fightTrainerAiGetFightOutPokemonZokuseiDataId(t, a, 1)) {
        return 1;
    }
    return 0;
}

u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdAry(FIGHT_TRAINER* t, FightOutPokemon* a, u16* out) {
    u16 count = 0;
    u8 i;
    for (i = 0; i < 2; i++) {
        u16 z = fightTrainerAiGetFightOutPokemonZokuseiDataId(t, a, i);
        if (z != 9) {
            out[count++] = z;
        }
    }
    return count;
}

u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(FIGHT_TRAINER* t, FightOutPokemon* a, u16 zokusei, s16 hit) {
    u16 ary[2];
    u16 count;
    u16 result;
    u16 i;
    if (zokusei == 9 && !XG_ON()) {
        return 0x3f;
    }
    if (fightTrainerAiIsFightOutPokemonTokuseiDataId(t, a, 0x1a) == 1 && zokusei == 4) {
        return 0x43;
    }
    count = fightTrainerAiGetFightOutPokemonZokuseiDataIdAry(t, a, ary);
    if (count == 0) {
        return 0x3f;
    }
    result = zokuseiGetWazaJoutaiAsDefenseZokuseiAry(zokusei, ary, count);
    if ((zokusei == 0 || zokusei == 1) && fightTrainerAiIsFightOutPokemonJoutaiDataId(t, a, 0x19) == 1) {
        for (i = 0; i < count; i++) {
            u16 z = ary[i];
            if (z != 9 && z == 7) {
                result = 0x3f;
            }
        }
    }
    if (fightTrainerAiIsFightOutPokemonTokuseiDataId(t, a, 0x19) == 1 && result != 0x41 && hit > 0) {
        return 0x43;
    }
    return result;
}

u8 fightTrainerAiGetFightOutPokemonKeyPlayerFlag(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonKeyPlayerFlag(t, p);
}

PCRET(u16) fightTrainerAiGetFightOutPokemonPokemonDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonPokemonDataId(t, p);
}

PCRET(u8) fightTrainerAiGetFightOutPokemonLevel(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonLevel(t, p);
}

PCRET(u16) fightTrainerAiGetFightOutPokemonNowHp(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonNowHp(t, p);
}

PCRET(u16) fightTrainerAiGetFightOutPokemonMaxHp(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonMaxHp(t, p);
}

u8 fightTrainerAiIsFightOutPokemonNokoriHpHikui(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiIsFightPokemonNokoriHpHikui(t, p);
}

u8 fightTrainerAiIsFightOutPokemonNokoriHp(FIGHT_TRAINER* t, FightOutPokemon* a, s8 x, f32 rate) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiIsFightPokemonNokoriHp(t, p, x, rate);
}

u8 fightTrainerAiIsFightOutPokemonJoutaiNormal(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiIsFightPokemonJoutaiNormal(t, p);
}

bool fightTrainerAiIsFightOutPokemonJoutaiKie(FIGHT_TRAINER* t, FightOutPokemon* a) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t))) == 1) {
        return fightOutPokemonIsJoutaiKie(a) != 0;
    }
    return 0;
}

u8 fightTrainerAiIsFightOutPokemonJoutaiKaragenki(FIGHT_TRAINER* t, FightOutPokemon* a) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t))) == 1) {
        return fightOutPokemonIsJoutaiKaragenki(a);
    }
    return 0;
}

u16 fightTrainerAiGetFightOutPokemonBasisMaxHp(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonBasisMaxHp(t, p);
}

u16 fightTrainerAiGetFightOutPokemonBasisPhyAtk(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonBasisPhyAtk(t, p);
}

u16 fightTrainerAiGetFightOutPokemonBasisPhyDef(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonBasisPhyDef(t, p);
}

u16 fightTrainerAiGetFightOutPokemonBasisSpeAtk(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonBasisSpeAtk(t, p);
}

u16 fightTrainerAiGetFightOutPokemonBasisSpeDef(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonBasisSpeDef(t, p);
}

u16 fightTrainerAiGetFightOutPokemonBasisSubayasa(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonBasisSubayasa(t, p);
}

s32 fightTrainerAiCmpFightOutPokemonSubayasa(FIGHT_TRAINER* t, FightOutPokemon* a, FightOutPokemon* b) {
    u16 speedA = pokemon_GetNimbleness(fightOutPokemonGetPokemonPtr(a));
    u16 speedB = pokemon_GetNimbleness(fightOutPokemonGetPokemonPtr(b));
    u32 cntA = fightOutPokemon_GetAbicntNimbleness(a);
    u32 cntB = fightOutPokemon_GetAbicntNimbleness(b);
    cntA = fightAbicntDoKakeWaru(cntA, speedA);
    cntB = fightAbicntDoKakeWaru(cntB, speedB);
    return cntA - cntB;
}

u8 fightTrainerAiGetFightOutPokemonPartDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    FightPokemon* p = fightOutPokemon_GetFightPokemonPtr(a);
    return fightTrainerAiGetFightPokemonPartDataId(t, p);
}

u8 fightTrainerAiIsFightOutPokemonJoutaiDataId(FIGHT_TRAINER* t, FightOutPokemon* a, u16 id) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t))) == 1) {
        return fightOutPokemonIsJoutaiDataId(a, id);
    }
    return 0;
}

u16 fightTrainerAiGetFightOutPokemonUsedItemDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetUsedItemDataId(a);
}

u32 fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(FIGHT_TRAINER* t, FightOutPokemon* a, u32 banme) {
    fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemonCheckCanOutOkWazaBanme(a, banme, 0, 0) ? 0 : 1;
}

u16 fightTrainerAiGetFightPokemonWazaDataIdAry(FIGHT_TRAINER* t, FightPokemon* p, u16* ids, s16* indices, u8 check) {
#ifdef __MWERKS__
    extern u8 fightTrainerAiGetFightPokemonWazaNowPp(FIGHT_TRAINER*, FightPokemon*, u8);
#endif
#ifdef __MWERKS__
    extern u16 fightTrainerAiGetFightPokemonWazaDataId(FIGHT_TRAINER*, FightPokemon*, u8);
#endif
    u16 j;
    u16 count;
    s16 entry;
    u16 i;
    u8 type = fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    entry = fightPokemon_GetEntryId(p);
    if (p == 0) {
        return 0;
    }
    if (fightTrainerIsAllyFightTargetPtr(t, p, type) == 0) {
        count = 0;
        for (i = 0; i < 8; i++) {
            if (ids != 0) {
                ids[i] = 0;
            }
            if (indices != 0) {
                indices[i] = -1;
            }
        }
        for (j = 0; j < 8; j++) {
            u16 waza = fightTrainer_GetEnemyExpectWazaData(t, entry, (u8)j);
            if (waza != 0 && waza != 0x176 && waza != 0x163 && (check != 1 || fightTrainerAiGetFightPokemonWazaNowPp(t, p, (u8)j) != 0)) {
                if (ids != 0) {
                    ids[count] = waza;
                }
                if (indices != 0) {
                    indices[count] = j;
                }
                count++;
            }
        }
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (ids != 0) {
                ids[i] = 0;
            }
            if (indices != 0) {
                indices[i] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            u16 waza = fightTrainerAiGetFightPokemonWazaDataId(t, p, (u8)j);
            if (waza != 0 && waza != 0x176 && waza != 0x163 && (check != 1 || fightTrainerAiGetFightPokemonWazaNowPp(t, p, (u8)j) != 0)) {
                if (ids != 0) {
                    ids[count] = waza;
                }
                if (indices != 0) {
                    indices[count] = j;
                }
                count++;
            }
        }
    }
    return count;
}

u16 fightTrainerAiGetFightOutPokemonWazaDataIdAry(FIGHT_TRAINER* t, FightOutPokemon* a, u16* ids, s16* indices, u8 check) {
#ifdef __MWERKS__
    extern u32 fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(FIGHT_TRAINER*, FightOutPokemon*, u8);
#endif
#ifdef __MWERKS__
    extern u16 fightTrainerAiGetFightOutPokemonWazaDataId(FIGHT_TRAINER*, FightOutPokemon*, u8);
#endif
    u16 j;
    u16 count;
    s16 entry;
    u16 i;
    u8 type = fightFloor_GetFightType(0);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    entry = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(a));
    if (a == 0) {
        return 0;
    }
    if (fightTrainerIsAllyFightTargetPtr(t, a, type) == 0) {
        count = 0;
        for (i = 0; i < 8; i++) {
            if (ids != 0) {
                ids[i] = 0;
            }
            if (indices != 0) {
                indices[i] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            u16 waza = fightTrainer_GetEnemyStoreWazaData(t, entry, (u8)j);
            if (waza != 0 && waza != 0x176 && waza != 0x163 && (check != 1 || (u8)fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(t, a, (u8)j) != 0)) {
                if (ids != 0) {
                    ids[count] = waza;
                }
                if (indices != 0) {
                    indices[count] = j;
                }
                count++;
            }
        }
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (ids != 0) {
                ids[i] = 0;
            }
            if (indices != 0) {
                indices[i] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            u16 waza = fightTrainerAiGetFightOutPokemonWazaDataId(t, a, (u8)j);
            if (waza != 0 && waza != 0x176 && waza != 0x163 && (check != 1 || (u8)fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(t, a, (u8)j) != 0)) {
                if (ids != 0) {
                    ids[count] = waza;
                }
                if (indices != 0) {
                    indices[count] = j;
                }
                count++;
            }
        }
    }
    return count;
}

u8 fightTrainerAiCheckHaveFightOutPokemonWazaDataId(FIGHT_TRAINER* t, FightOutPokemon* a, u16 waza, s16* index, u8 check) {
    u16 ids[8];
    s16 indices[8];
    u16 count = fightTrainerAiGetFightOutPokemonWazaDataIdAry(t, a, ids, indices, check);
    u16 i;
    for (i = 0; i < count; i++) {
        if (waza == ids[i]) {
            if (index != 0) {
                *index = indices[i];
            }
            return 1;
        }
    }
    return 0;
}

u16 fightTrainerAiGetFightOutPokemonLastUseWazaDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetLastUseWazaDataId(a);
}

PCRET(u16) fightTrainerAiGetFightOutPokemonLastSelectWazaDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetLastSelectWazaDataId(a);
}

PCRET(u16) fightTrainerAiGetFightOutPokemonSketchWazaDataId(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetSketchWazaDataId(a);
}
}

static s32 _fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirstSub(void* mon, u16 index, void* data) {
    FightOutPokemon* mon_c = (FightOutPokemon*)mon;
    TokuseiSearch* search = (TokuseiSearch*)data;
    FightOutPokemon* ref = search->ref;
    FIGHT_TRAINER* trainer = search->trainer;
    void* monSide;
    void* refSide;
    if (fightOutPokemonCheckFightOut(mon) == 0) {
        return 1;
    }
    if (ref == 0) {
        refSide = 0;
    } else if (search->mode == 1) {
        refSide = fightTargetGetPtrAsNowFightType(2, ref);
    } else if (search->mode == 2) {
        refSide = fightTargetGetPtrAsNowFightType(3, ref);
    } else {
        refSide = 0;
    }
    monSide = fightTargetGetPtrAsNowFightType(2, mon);
    if ((search->mode == 1 || search->mode == 2) && refSide == 0) {
        return 1;
    }
    if (search->mode == 0) {
        if (ref != 0 && (void*)ref == mon) {
            return 1;
        }
    } else if (search->mode == 1 || search->mode == 2) {
        if (refSide != monSide) {
            return 1;
        }
    } else {
        return 1;
    }
    if (fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer, mon_c, (u16)search->tokusei) == 1) {
        search->result = mon_c;
        return 0;
    }
    return 1;
}

extern "C" {
FightOutPokemon* fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(FIGHT_TRAINER* t, u32 floor, u16 tokusei, u8 useAry, u8 mode, FightOutPokemon* ref) {
    TokuseiSearch search;
    search.trainer = t;
    search.tokusei = tokusei;
    search.result = 0;
    search.mode = mode;
    search.ref = ref;
    fightFloorLoopValidFightOutPokemon(floor, _fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirstSub, &search, useAry);
    return search.result;
}

u32 fightTrainerAiCheckFightFloorCheckFightActionFightOutPokemonIrekaeSelect(FIGHT_TRAINER* t, u32 floor, FightOutPokemon* target, FightOutPokemon** out) {
    FightOutPokemon* first;
    FightOutPokemon* second;
    FightOutPokemon* third;
    u8 flagA = 0;
    u8 flagB = 0;
    if (fightOutPokemonCheckValid(target) == 0) {
        return 0;
    }
    first = fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(t, floor, 0x17, 0, 2, target);
    second = fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(t, floor, 0x47, 0, 2, target);
    third = fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(t, floor, 0x2a, 0, 0, target);
    if (fightTrainerAiIsFightOutPokemonZokuseiDataId(t, target, 2) == 1 || fightTrainerAiIsFightOutPokemonTokuseiDataId(t, target, 0x1a) == 1) {
        flagA = 1;
    }
    if (fightTrainerAiIsFightOutPokemonZokuseiDataId(t, target, 8) == 1) {
        flagB = 1;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, target, 0x16) == 1 || fightTrainerAiIsFightOutPokemonJoutaiDataId(t, target, 0xe) == 1 || fightTrainerAiIsFightOutPokemonJoutaiDataId(t, target, 0x25) == 1) {
        return 1;
    }
    if (first != 0) {
        if (out != 0) {
            *out = first;
        }
        return 2;
    }
    if (second != 0 && flagA == 0) {
        if (out != 0) {
            *out = second;
        }
        return 2;
    }
    if (third != 0 && flagB == 1) {
        if (out != 0) {
            *out = third;
        }
        return 2;
    }
    return 0;
}

u8 fightTrainerAiGetFightFloorNowTenkouDataId(FIGHT_TRAINER* t, u32 floor, u8 check) {
    u8 weather = fightFloorGetNowTenkouDataId(floor, 0);
    if (check == 1) {
        if (fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(t, floor, 0xd, 0, 0, 0) != 0) {
            return 0;
        }
        if (fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(t, floor, 0x4d, 0, 0, 0) != 0) {
            return 0;
        }
    }
    return weather;
}

u32 fightTrainerAiGetFightOutPokemonAbiCntPhyAtk(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetAbicntPhyAtk(a);
}

u32 fightTrainerAiGetFightOutPokemonAbiCntPhyDef(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetAbicntPhyDef(a);
}

u32 fightTrainerAiGetFightOutPokemonAbiCntSpeAtk(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetAbicntSpeAtk(a);
}

u32 fightTrainerAiGetFightOutPokemonAbiCntSpeDef(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetAbicntSpeDef(a);
}

u32 fightTrainerAiGetFightOutPokemonAbiCntSubayasa(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetAbicntNimbleness(a);
}

u32 fightTrainerAiGetFightOutPokemonAbiCntAvg(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemon_GetAbicntAverage(a);
}

PCRET(u16) fightTrainerAiGetFightOutPokemonAbiCntAvd(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u16 cnt;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    cnt = fightOutPokemon_GetAbicntAvoid(a);
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, a, 0x19) == 1 && (u8)cnt > 6) {
        cnt = 6;
    }
    return cnt;
}

u16 fightTrainerAiGetFightOutPokemonAllAbiCnt(FIGHT_TRAINER* t, FightOutPokemon* a) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    return fightOutPokemonGetAllAbiCnt(a);
}

u8 fightTrainerAiIsFightOutPokemonAllAbiCntTakai(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u16 cnt = fightTrainerAiGetFightOutPokemonAllAbiCnt(t, a);
    s32 value = fightTrainerAiDB_GetAbicntMaxValue(ai);
    u32 result = cnt >= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonAllAbiCntHikui(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u16 cnt = fightTrainerAiGetFightOutPokemonAllAbiCnt(t, a);
    s32 value = fightTrainerAiDB_GetAbicntMinValue(ai);
    u32 result = cnt <= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonPhyAtkCntTakai(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 cnt = (u8)fightOutPokemon_GetAbicntPhyAtk(a);
    s32 value = fightTrainerAiDB_GetPhyAtkMaxValue(ai);
    u32 result = cnt >= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonPhyDefCntTakai(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 cnt = (u8)fightOutPokemon_GetAbicntPhyDef(a);
    s32 value = fightTrainerAiDB_GetPhyDefMaxValue(ai);
    u32 result = cnt >= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonSpeAtkCntTakai(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 cnt = (u8)fightOutPokemon_GetAbicntSpeAtk(a);
    s32 value = fightTrainerAiDB_GetSpeAtkMaxValue(ai);
    u32 result = cnt >= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonSpeDefCntTakai(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 cnt = (u8)fightOutPokemon_GetAbicntSpeDef(a);
    s32 value = fightTrainerAiDB_GetSpeDefMaxValue(ai);
    u32 result = cnt >= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonNimblenessCntTakai(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 cnt = (u8)fightOutPokemon_GetAbicntNimbleness(a);
    s32 value = fightTrainerAiDB_GetNimblenessMaxValue(ai);
    u32 result = cnt >= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonAvoidCntTakai(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 cnt = fightOutPokemon_GetAbicntAvoid(a);
    s32 value = fightTrainerAiDB_GetAvoidMaxValue(ai);
    u32 result = cnt >= value;
    return result;
}

u8 fightTrainerAiIsFightOutPokemonAvoidCntHikui(FIGHT_TRAINER* t, FightOutPokemon* a) {
    u8 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    u8 cnt = fightOutPokemon_GetAbicntAvoid(a);
    s32 value = fightTrainerAiDB_GetAvoidMinValue(ai);
    u32 result = cnt <= value;
    return result;
}

PCRET(u16) fightTrainerAiGetPokemonDataDefense(FIGHT_TRAINER* t, u16 id) {
    u16 def;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    def = pokemonDB_GetBasisPhyDef(id);
    def += pokemonDB_GetBasisSpeDef(id);
    return def;
}

u8 fightTrainerAiCheckDoFightActionIrekae(FIGHT_TRAINER* t) {
    u8 value = fightTrainerAiDB_GetIrekaeValue(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t)));
    s32 rnd = HSD_Rand() % 100;
    u32 result = rnd < value;
    return result;
}

u8 fightTrainerAiCheckDoFightActionItem(FIGHT_TRAINER* t) {
    u8 value = fightTrainerAiDB_GetItemValue(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t)));
    s32 rnd = HSD_Rand() % 100;
    u32 result = rnd < value;
    return result;
}
}

extern "C" {
extern "C++" {
static u16 _fightTrainerAiSortFirstSelectPokemonArySubSelect(FIGHT_TRAINER* trainer, Hero* hero, Pokemon** list, unsigned short count, unsigned char mode, Pokemon** out) {
    u16 i;
    u16 j;
    u16 n;
    u16 k;
    Pokemon* p;
    FightPokemonSave* fp0;
    FightPokemonSave* fp1;
    FightPokemonSave save0;
    FightPokemonSave save1;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    for (i = 0; i < 6; i++) {
        out[i] = 0;
    }
    fp0 = (FightPokemonSave*)fightTrainer_GetFightPokemonPtr((u8*)trainer, 0);
    if (fp0 == 0) {
        return 0;
    }
    fp1 = (FightPokemonSave*)fightTrainer_GetFightPokemonPtr((u8*)trainer, 1);
    if (fp1 == 0) {
        return 0;
    }
    save0 = *fp0;
    save1 = *fp1;
    for (i = 0; i < count; i++) {
    }
    n = 0;
    for (j = 0; j < 6; j++) {
        p = (Pokemon*)heroGetStatus(hero, 3, j);
        if (p != 0 && pokemonCheckValid(p) && pokemonCheckFightOut(p)) {
            for (k = 0; k < count; k++) {
                if (list[k] != 0 && list[k] == p) {
                    break;
                }
            }
            if (k >= count) {
                fightPokemonCreate((FightTrainer*)trainer, (FightPokemon*)fp0, p, fightFloorGetFightPokemonEntryCntInc(0));
                if (mode != 0) {
                    if (mode == 1) {
                        if (fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, (FightPokemon*)fp0) != 2) continue;
                    } else if (mode == 2) {
                        if (fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, (FightPokemon*)fp0) != 3) continue;
                    } else if (mode == 3) {
                        if (fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, (FightPokemon*)fp0) == 2 ||
                            fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, (FightPokemon*)fp0) == 3) continue;
                    }
                }
                out[n++] = p;
            }
        }
    }
    *fp0 = save0;
    *fp1 = save1;
    return n;
}
}
}

extern "C" {
extern "C" {
void fightTrainerAiSortFirstSelectPokemonAry(FIGHT_TRAINER* trainer, Hero* hero, Pokemon** list, u16 count, u16 limit) {
    Pokemon* p;
    FightPokemonSave save0;
    DeckTrainer* deck;
    u16 aceCount;
    u16 n;
    u16 i;
    u16 got;
    u8 ai;
    FightPokemonSave* fp1;
    FightPokemonSave* fp0;
    FightPokemonSave save1;
    u8 partners;
    u8 combo;
    u8 key[6];
    u16 k;
    Pokemon* cand[6];
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    combo = 0;
    partners = 0;
    fp0 = (FightPokemonSave*)fightTrainer_GetFightPokemonPtr((u8*)trainer, 0);
    if (fp0 == NULL) {
        return;
    }
    fp1 = (FightPokemonSave*)fightTrainer_GetFightPokemonPtr((u8*)trainer, 1);
    if (fp1 == NULL) {
        return;
    }
    save0 = *fp0;
    save1 = *fp1;
    for (i = 0; i < count; i++) {
        list[i] = NULL;
    }
    n = 0;
    for (i = 0; i < 6; i++) {
        key[i] = 0;
    }
    if (fightTrainerAiDB_GetPokemonDataOrderAceBossFlag(ai) == 1) {
        aceCount = 1;
    } else {
        aceCount = limit;
    }
    deck = DeckTrainer::getDeckTrainerObj(fightTrainer_GetFightTrainerDataId(trainer));
    for (i = 0; i < 4; i++) {
        if (deck->getComboID(i) != 0) {
            combo = 1;
            break;
        }
    }
    if (fightTrainerAiDB_GetPokemonSelectRandomFlag(ai) == 1) {
        for (;;) {
            if (n >= count) {
                break;
            }
            got = _fightTrainerAiSortFirstSelectPokemonArySubSelect(trainer, hero, list, (u8)count, 0, cand);
            if (got == 0) {
                break;
            }
            list[n] = cand[randIndex(got)];
            fightPokemonCreate((FightTrainer*)trainer, (FightPokemon*)fp0, list[n], fightFloorGetFightPokemonEntryCntInc(NULL));
            key[n] = fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, (FightPokemon*)fp0);
            n++;
        }
    } else {
        if (combo == 1) {
            got = _fightTrainerAiSortFirstSelectPokemonArySubSelect(trainer, hero, list, count, 0, cand);
            partners = fightTrainerAi_SelComboPartner(cand, list, got, trainer);
            n = partners;
        }
        for (i = 0;; i++) {
            if (i >= aceCount) {
                break;
            }
            got = _fightTrainerAiSortFirstSelectPokemonArySubSelect(trainer, hero, list, count, 1, cand);
            if (got == 0) {
                break;
            }
            list[n] = cand[randIndex(got)];
            key[n] = 2;
            n++;
        }
        for (i = 0;; i++) {
            if (i >= aceCount) {
                break;
            }
            got = _fightTrainerAiSortFirstSelectPokemonArySubSelect(trainer, hero, list, count, 2, cand);
            if (got == 0) {
                break;
            }
            list[n] = cand[randIndex(got)];
            key[n] = 3;
            n++;
        }
        for (;;) {
            if (n >= count) {
                break;
            }
            got = _fightTrainerAiSortFirstSelectPokemonArySubSelect(trainer, hero, list, count, 3, cand);
            if (got == 0) {
                break;
            }
            list[n] = cand[randIndex(got)];
            fightPokemonCreate((FightTrainer*)trainer, (FightPokemon*)fp0, list[n], fightFloorGetFightPokemonEntryCntInc(NULL));
            key[n] = fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, (FightPokemon*)fp0);
            n++;
        }
        for (;;) {
            if (n >= count) {
                break;
            }
            got = _fightTrainerAiSortFirstSelectPokemonArySubSelect(trainer, hero, list, count, 0, cand);
            if (got == 0) {
                break;
            }
            list[n] = cand[randIndex(got)];
            fightPokemonCreate((FightTrainer*)trainer, (FightPokemon*)fp0, list[n], fightFloorGetFightPokemonEntryCntInc(NULL));
            key[n] = fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, (FightPokemon*)fp0);
            if (key[n] == 2) {
                key[n] = 3;
            }
            n++;
        }
    }
    if (fightTrainerAiDB_GetPokemonSelectRandomFlag(ai) != 1) {
        if (fightTrainerAiDB_GetPokemonDataOrderOutFlag(ai) == 1) {
            for (i = 0; i < count; i++) {
                if (list[i] == NULL) {
                    continue;
                }
                for (k = i + 1; k < count; k++) {
                    if (list[k] == NULL) {
                        continue;
                    }
                    u16 a = pokemon_GetFightTrainerPokemonDataId(list[i]);
                    u16 b = pokemon_GetFightTrainerPokemonDataId(list[k]);
                    if (a > b) {
                        p = list[i];
                        u8 t = key[i];
                        list[i] = list[k];
                        key[i] = key[k];
                        list[k] = p;
                        key[k] = t;
                    }
                }
            }
        } else {
            for (i = partners; i < count; i++) {
                if (list[i] == NULL) {
                    continue;
                }
                for (k = i + 1; k < count; k++) {
                    if (list[k] != NULL && key[i] != 2 && key[k] == 2) {
                        p = list[i];
                        list[i] = list[k];
                        u8 t = key[i];
                        key[i] = key[k];
                        list[k] = p;
                        key[k] = t;
                    }
                }
            }
        }
    }
    *fp0 = save0;
    *fp1 = save1;
}
}
}

extern "C" {
FightOutPokemon** fightAi_JudgeMoveFightOutPokemon(GCuptr t, FightOutPokemon** ary, u16* count) {
    u8 i;
    u16 n = *count;
    for (i = 0; i < n; i++) {
        if (ary[i] != 0) {
            if (fightTrainerAiIsFightOutPokemonJoutaiDataId((FIGHT_TRAINER*)t, ary[i], 0x12) == 1 || fightTrainerAiIsFightOutPokemonJoutaiDataId((FIGHT_TRAINER*)t, ary[i], 0x22) == 1) {
                ary[i] = 0;
                *count -= 1;
            }
            if (fightTrainerAiIsFightOutPokemonJoutaiDataId((FIGHT_TRAINER*)t, ary[i], 8) == 1 || fightTrainerAiIsFightOutPokemonJoutaiDataId((FIGHT_TRAINER*)t, ary[i], 7) == 1) {
                ary[i] = 0;
                *count -= 1;
            }
            GCuptr cmpv = fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, ary[i]);
            if (cmpv != t) {
                ary[i] = 0;
                *count -= 1;
            }
            if (fightAi_GetTokuseiHaveFlag(t, ary[i], 0x36) == 2 && fightOutPokemon_GetNamakeFlag(ary[i]) == 1) {
                ary[i] = 0;
                *count -= 1;
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (ary[i] == 0 && i + 1 < n) {
            if (ary[i + 1] != 0) {
                ary[i] = ary[i + 1];
                ary[i + 1] = 0;
            }
        }
    }
    return ary;
}
}

u8 _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza(u16 waza) {
    u16 ignore[3] = {0x11d, 0x78, 0x99};
    u8 i;
    for (i = 0; i < 3; i++) {
        if (waza == ignore[i]) {
            return 1;
        }
    }
    return 0;
}

extern "C" {
extern "C" {
void fightAi_CheckDoFightActionStroke(FIGHT_TRAINER* t) {
    s32 total;
    u8 n;
    u8 stroke;
    void* act1;
    void* act0;
    u8 value;
    u8 i;
    u8 bestValue = 0;
    AllWazaValid best;
    u8 type = fightFloor_GetFightType(0);
    u8 j;
    u8 done = 0;
    if (t == 0) {
        return;
    }
    stroke = fightTrainerAiDB_GetStrokeValue(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t)));
    if (stroke == 0) {
        return;
    }
    fightAi_InitAllWazaValidSub(&best);
    for (i = 0; i < 0x3F; i++) {
        for (j = i + 1; j < 0x40; j++) {
            if (ai_allwaza_valid_tbl[i].g < ai_allwaza_valid_tbl[j].g) {
                fightAi_CopyAllWazaValidTable(&best, &ai_allwaza_valid_tbl[i]);
                fightAi_CopyAllWazaValidTable(&ai_allwaza_valid_tbl[i], &ai_allwaza_valid_tbl[j]);
                fightAi_CopyAllWazaValidTable(&ai_allwaza_valid_tbl[j], &best);
            }
        }
    }
    fightAi_InitAllWazaValidSub(&best);
    for (i = 0; i < 0x40; i++) {
        AI_STROKE_VALUE(ai_allwaza_valid_tbl[i], value, j, n)
        act0 = fightOutPokemon_GetFightActionBuffPtr((FightOutPokemon*)ai_allwaza_valid_tbl[i].a[0]);
        if (act0) {
            act1 = fightOutPokemon_GetFightActionBuffPtr((FightOutPokemon*)ai_allwaza_valid_tbl[i].a[1]);
            if (act1 && fightActionCheckValid(act0) != 1 && fightActionCheckValid(act1) != 1 && ai_allwaza_valid_tbl[i].k[0] == 3 && ai_allwaza_valid_tbl[i].k[1] == 3 &&
                _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza(ai_allwaza_valid_tbl[i].c[0]) == 0 &&
                _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza(ai_allwaza_valid_tbl[i].c[1]) == 0) {
                total = value + stroke;
                if (total >= 100 && bestValue < total) {
                    fightAi_CopyAllWazaValidTable(&best, &ai_allwaza_valid_tbl[i]);
                    bestValue = total;
                }
            }
        }
    }
    AI_STROKE_ISSUE(best, 0, type, done = 1);
    AI_STROKE_ISSUE(best, 1, type, done++);
    if (done == 0) {
        fightAi_InitAllWazaValidSub(&best);
        done = 0;
        for (i = 0; i < 0x40; i++) {
            AI_STROKE_VALUE(ai_allwaza_valid_tbl[i], value, j, n)
            act0 = fightOutPokemon_GetFightActionBuffPtr((FightOutPokemon*)ai_allwaza_valid_tbl[i].a[0]);
            if (act0) {
                act1 = fightOutPokemon_GetFightActionBuffPtr((FightOutPokemon*)ai_allwaza_valid_tbl[i].a[1]);
                if (act1 && fightActionCheckValid(act0) != 1 && fightActionCheckValid(act1) != 1 && (ai_allwaza_valid_tbl[i].k[0] == 3 || ai_allwaza_valid_tbl[i].k[1] == 3) &&
                    _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza(ai_allwaza_valid_tbl[i].c[0]) == 0 &&
                    _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza(ai_allwaza_valid_tbl[i].c[1]) == 0 && value + stroke >= 100) {
                    fightAi_CopyAllWazaValidTable(&best, &ai_allwaza_valid_tbl[i]);
                    AI_STROKE_ISSUE(best, 0, type, done = 1);
                    AI_STROKE_ISSUE(best, 1, type, done++);
                    break;
                }
            }
        }
        if (done == 0) {
            return;
        }
    }
}
}
}

extern "C" {
u32 fightAi_GetWazaHaveFlag(FIGHT_TRAINER* t, FightPokemon* p, u16 waza) {
    u8 j;
    u8 i;
    Pokemon* pokemon;
    s16 entry;
    if (t == 0) {
        return 0;
    }
    if (p == 0) {
        return 0;
    }
    if (waza == 0) {
        return 0;
    }
    entry = fightPokemon_GetEntryId(p);
    pokemon = fightPokemon_GetPokemonBuffPtr(p);
    u32 status = fightFloorGetStatus(0, 0, 0x14, 0);
    if (fightTrainerIsAllyFightTargetPtr(t, p, status) == 0) {
        for (i = 0; i < 4; i++) {
            if (waza == fightTrainer_GetEnemyStoreWazaData(t, entry, i)) {
                return 2;
            }
        }
        for (j = 0; j < 8; j++) {
            if (waza == fightTrainer_GetEnemyExpectWazaData(t, entry, j)) {
                return 1;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            s8 slot = i;
            if (pokemonWazaCheckValid(pokemon, slot) != 0 && waza == pokemon_GetPokemonWazaDataId(pokemon, slot)) {
                return 2;
            }
        }
    }
    return 0;
}

s32 fightAi_GetEnemyWazaAndFlag(FIGHT_TRAINER* t, FightPokemon* p, u16* out, u8 idx) {
    s16 entry;
    if (p == 0) {
        return 0;
    }
    if (out == 0) {
        return 0;
    }
    entry = fightPokemon_GetEntryId(p);
    if (idx < 4) {
        *out = fightTrainer_GetEnemyStoreWazaData(t, entry, idx);
        if (*out == 0) {
            return 0;
        }
#ifndef __MWERKS__
        return (*out > 0x176 && !pcAiModMove(*out)) ? 0 : 2;
#else
        return *out > 0x176 ? 0 : 2;
#endif
    }
    if (idx >= 4 && idx < 0xc) {
        *out = fightTrainer_GetEnemyExpectWazaData(t, entry, idx - 4);
        if (*out == 0) {
            return 0;
        }
#ifndef __MWERKS__
        return (*out <= 0x176 || pcAiModMove(*out)) ? 1 : 0;
#else
        return *out <= 0x176 ? 1 : 0;
#endif
    }
    return 0;
}

void fightAi_AddStoreWaza(FightOutPokemon* a, FIGHT_TRAINER* t, u16 waza) {
    u8 j;
    u8 i;
    s16 entry;
    if (a != 0 && t != 0) {
        entry = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(a));
        for (i = 0; i < 4; i++) {
            if (waza == fightTrainer_GetEnemyStoreWazaData(t, entry, i)) {
                break;
            }
            if (fightTrainer_GetEnemyStoreWazaData(t, entry, i) == 0) {
                fightTrainer_SetEnemyStoreWazaData(t, entry, i, waza);
                u8 num = fightTrainer_GetEnemyStoreWazaNum(t, entry);
                fightTrainer_SetEnemyStoreWazaNum(t, entry, num + 1);
                break;
            }
        }
        if (fightTrainer_GetEnemyStoreWazaNum(t, entry) >= 4) {
            for (j = 0; j < 8; j++) {
                fightTrainer_SetEnemyExpectWazaData(t, entry, j, 0);
            }
        }
    }
}

void fightAi_DereteExpectWaza(FightOutPokemon* a, FIGHT_TRAINER* t, u16 waza) {
    u8 i;
    s16 entry;
    if (a != 0 && t != 0) {
        entry = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(a));
        for (i = 0; i < 8; i++) {
            if (waza == fightTrainer_GetEnemyExpectWazaData(t, entry, i)) {
                fightTrainer_SetEnemyExpectWazaData(t, entry, i, 0);
            }
        }
        for (i = 0; i < 7; i++) {
            if (fightTrainer_GetEnemyExpectWazaData(t, entry, i) == 0) {
                fightTrainer_SetEnemyExpectWazaData(t, entry, i, fightTrainer_GetEnemyExpectWazaData(t, entry, i + 1));
                fightTrainer_SetEnemyExpectWazaData(t, entry, i + 1, 0);
            }
        }
    }
}

u8 fightAi_GetTokuseiHaveFlag(GCuptr trainer, FightOutPokemon* a, u16 tokusei) {
    Pokemon* pokemon;
    u8 type = fightFloor_GetFightType(0);
    PC_ABIL(u8) tokusei0;
    PC_ABIL(u8) tokusei1;
    u16 result;
    u8 i;
    if (a == 0) {
        return 0;
    }
    if (trainer == 0) {
        return 0;
    }
    pokemon = fightPokemon_GetPokemonBuffPtr(fightOutPokemon_GetFightPokemonPtr(a));
    tokusei0 = pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(pokemon), 0);
    tokusei1 = pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(pokemon), 1);
    fightOutPokemon_GetTokuseiDataId(a);
    result = 0;
    for (i = 0; i < 0x44; i++) {
        if (expect_tokusei_data_2[i] == pokemon_GetPokemonDataId(pokemon)) {
            result = tokusei1;
            break;
        }
    }
    if (result == 0) {
        result = tokusei0;
    }
    for (i = 0; i < 8; i++) {
        if (expect_tokusei_data_0[i] == pokemon_GetPokemonDataId(pokemon)) {
            result = 0;
            break;
        }
    }
    if (fightTrainerAiIsFightOutPokemonTokuseiDataId((FIGHT_TRAINER*)trainer, a, tokusei) == 1) {
        return 2;
    }
    if (fightTrainerIsAllyFightTargetPtr((FIGHT_TRAINER*)trainer, a, type) == 0 && result == tokusei) {
        return 1;
    }
    return 0;
}

void fightAi_AddStoreTokusei(FightOutPokemon* a, FIGHT_TRAINER* t) {
    s16 entry;
    PC_ABIL(u8) tokusei0;
    PC_ABIL(u8) tokusei1;
    u16 current;
    Pokemon* pokemon;
    FightPokemon* fp;
    if (a != 0 && t != 0) {
        fp = fightOutPokemon_GetFightPokemonPtr(a);
        pokemon = fightPokemon_GetPokemonBuffPtr(fp);
        entry = fightPokemon_GetEntryId(fp);
        tokusei0 = (PC_ABIL(u8))pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(pokemon), 0);
        tokusei1 = (PC_ABIL(u8))pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(pokemon), 1);
        current = fightOutPokemon_GetTokuseiDataId(a);
        if (fightTrainer_GetEnemyTokuseiFlag(t, entry) == 0 && (tokusei1 == 0 || tokusei0 == tokusei1)) {
            fightTrainer_SetEnemyTokuseiFlag(t, entry, 1);
            fightTrainer_SetEnemyStoreTokuseiData(t, entry, current);
        }
    }
}

void fightAi_InitAllWazaValidSub(AllWazaValid* v) {
    u8 i;
    u8 j;
    if (v != 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                v->a[i] = 0;
                v->b[i] = 0;
                v->c[i] = 0;
                v->d[i] = 0;
                v->e[i] = 0;
                v->f[i] = 0;
                v->g = 0;
                v->h[i][j] = 0;
                v->k[j] = 0;
            }
        }
    }
}

void fightAi_InitAllWazaValid() {
    u8 i = 0;
    ai_allwaza_valid_work.count = 0;
    for (; i < 0x40; i++) {
        fightAi_InitAllWazaValidSub(&ai_allwaza_valid_tbl[i]);
    }
}

u8 fightAi_WazaSuccessProbability(FIGHT_TRAINER* t, FightOutPokemon* self, FightOutPokemon** ary, u16 waza) {
    u8 probability;
    u8 i;
    u8 faster = 0;
    u16 selfSpeed;
    u16 speeds[2];
    if (self == 0) {
        return 0;
    }
    if (t == 0) {
        return 0;
    }
    if (waza == 0) {
        return 0;
    }
    Pokemon* buff = fightPokemon_GetPokemonBuffPtr(fightOutPokemon_GetFightPokemonPtr(self));
    probability = wazaDB_GetAvg(waza);
    selfSpeed = pokemon_GetNimbleness(buff);
    for (i = 0; i < 2; i++) {
        if (ary[i] != 0) {
            speeds[i] = pokemon_GetNimbleness(fightPokemon_GetPokemonBuffPtr(fightOutPokemon_GetFightPokemonPtr(ary[i])));
        } else {
            speeds[i] = 0;
        }
        if (selfSpeed < speeds[i]) {
            ++faster;
        }
    }
    if (faster == 1) {
        probability = (u8)(probability * 0x4b / 100);
    } else if (faster == 2) {
        probability = (u8)(probability * 0x32 / 100);
    }
    switch (fightAi_CanMoveAppointWaza(t, self, waza)) {
    case 0:
        probability = 0;
        break;
    case 1:
    case 2:
        probability = (u8)(probability * 0x32 / 100);
        break;
    case 3:
        probability = (u8)(probability * 0x4b / 100);
        break;
    case 4:
        break;
    }
    return probability;
}
}

extern "C" {
extern "C" {
extern "C" {
u8 fightAi_CanMoveAppointWaza(FIGHT_TRAINER* t, FightOutPokemon* p, u16 waza) {
    u8 i;
#ifdef __MWERKS__
    extern u16 fightTrainerAiGetFightPokemonWazaDataId(FIGHT_TRAINER*, FightPokemon*, u8);
#endif
    u8 found = 0;
    FightPokemon* fp;
    void* buff;
    s8 slot;
    if (p == 0) {
        return 0;
    }
    if (t == 0) {
        return 0;
    }
    if (waza == 0) {
        return 0;
    }
    fightTrainerAiGetWazaIryoku(t, waza);
    fp = fightOutPokemon_GetFightPokemonPtr(p);
    buff = fightPokemon_GetPokemonBuffPtr(fp);
    slot = pokemonSearchWazaDataId((Pokemon*)buff, waza);
    for (i = 0; i < 4; i++) {
        if (waza == fightTrainerAiGetFightPokemonWazaDataId(t, fp, i)) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return 0;
    }
    extern u8 pokemon_GetPokemonWazaPp(Pokemon*, u32);
    if (pokemon_GetPokemonWazaPp((Pokemon*)buff, (u32)slot) == 0) {
        return 0;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 0x2A) == 1 &&
        waza != pokemon_GetPokemonWazaDataId((Pokemon*)buff, fightOutPokemonGetBuffJoutaiDataId(p, 0x2A))) {
        return 0;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 0x29) == 1 && waza == fightOutPokemonGetBuffJoutaiDataId(p, 0x29)) {
        return 0;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 0x30) == 1 && fightTrainerAiIsWazaTypeId(t, waza, 1) == 0) {
        return 0;
    }
    if (fightFloorCheckHuuinWazaFightOutPokemon(0, p, waza) == 1) {
        return 0;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 0x1B) == 1 && waza == fightOutPokemon_GetMotoWazaDataId(p)) {
        return 0;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 8) == 1 && waza != 0xD6 && waza != 0xAD) {
        return 0;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 7) == 1 && waza != 0xAC && waza != 0xDD) {
        return 0;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 0x36) == 1 && waza != fightOutPokemonGetBuffJoutaiDataId(p, 0x36)) {
        return 0;
    }
    if (_fightTrainerAiGetFightPokemonTokuseiDataId(t, fp) == 0x36 && fightOutPokemon_GetNamakeFlag(p) == 1) {
        return 0;
    }
    if (fightOutPokemon_GetFightoutTurnCount(p) >= 2 && waza == 0xFC) {
        return 0;
    }
    if (waza == 0x42 || waza == 0x26 || waza == 0x24) {
        return 1;
    }
    if (waza == 0xAE) {
        if (fightTrainerAiIsFightPokemonZokuseiDataId(t, fp, 7) == 1) {
            if (fightOutPokemonMaxHpWaruValue(p, 2) >= fightOutPokemonNowHpWaruValue(p, 1)) {
                return 1;
            }
        }
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 9) == 1 || fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 0xA) == 1) {
        return 2;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, p, 5) == 1) {
        return 3;
    }
    return 4;
}

u8 fightAi_GetWazaCombValue(FightOutPokemon** fops, u16 dmg[][2], u8* power) {
    u16 hit2;
    u16 total[2] = { 0 };
    Pokemon* poke[2];
    f32 ratio[2] = { 0.0f };
    u16 value[2] = { 0 };
    u8 i;
    u8 full = 0;

    for (i = 0; i < 2; i++) {
        if (fops[i] == NULL) {
            continue;
        }
        u16* d = &dmg[0][i];
        hit2 = dmg[1][i];
        total[i] = hit2 + d[0];
        poke[i] = fightOutPokemonGetPokemonPtr(fops[i]);
        if (poke[i] == NULL) {
            continue;
        }
        f32 hp = pokemon_GetHp(poke[i]);
        if (hp == 0.0f) {
            continue;
        }
        ratio[i] = total[i] / hp;
        if (ratio[i] > 1.0f) {
            ratio[i] = 1.0f;
            full++;
        }
        value[i] = 0;
        if (d[0] != 0 && d[2] != 0) {
            value[i] = (power[0] + power[1]) / 2;
        } else if (d[0] != 0) {
            value[i] = power[0];
        } else if (d[2] != 0) {
            value[i] = power[1];
        }
    }
    if (full == 2) {
        return (power[0] + power[1]) / 2;
    }
    if (full == 1) {
        return GC_FUSED(0.5 * ratio[0], value[0]) + 0.5 * ratio[1] * value[1];
    }
    return GC_FUSED(0.25 * ratio[0], value[0]) + 0.25 * ratio[1] * value[1];
}
}
}
}

extern "C" {
extern "C" {
s32 fightAi_AttackResult(FIGHT_TRAINER* t, FightOutPokemon* def, u16 waza1, u16 waza2, u16 damage) {
    FightPokemon* defFp;
    void* buff;
    u16 defType1;
    u16 defType2;
    u16 zokusei1;
    u16 zokusei2;
    u8 ai;
    FightOutPokemon* ally[8];
    if (def == 0) {
        return 0;
    }
    defFp = fightOutPokemon_GetFightPokemonPtr(def);
    buff = fightPokemon_GetPokemonBuffPtr(defFp);
    defType1 = fightOutPokemonGetZokuseiDataId(def, 0);
    defType2 = fightOutPokemonGetZokuseiDataId(def, 1);
    zokusei1 = wazaDB_GetZokuseiDataId(waza1);
    zokusei2 = wazaDB_GetZokuseiDataId(waza2);
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, ally, 1, 1);
    if (fightTrainerAiDB_GetZokuseiCheckFlag(ai) == 1 &&
        (zokuseiGetWazaJoutai(zokusei1, defType1) == 0x43 || zokuseiGetWazaJoutai(zokusei1, defType2) == 0x43) &&
        (zokuseiGetWazaJoutai(zokusei2, defType1) == 0x43 || zokuseiGetWazaJoutai(zokusei2, defType2) == 0x43)) {
        return 1;
    }
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(ai) == 1 && fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x1D) == 0 &&
        waza1 != 0xC3 && waza2 != 0xC3 && fightAi_LateDefPokeThanAllyPoke(ally, def) != 1) {
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x1F) == 1 && waza1 != 0x57 && waza1 != 0x147 &&
            waza1 != 0x10 && waza1 != 0xEF && waza2 != 0x57 && waza2 != 0x147 && waza2 != 0x10 && waza2 != 0xEF) {
            return 2;
        }
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x20) == 1) {
            if (waza1 != 0x59 && waza1 != 0xDE && waza2 != 0x59 && waza2 != 0xDE) {
                return 2;
            }
            if (_fightTrainerAiGetFightPokemonTokuseiDataId(t, defFp) == 0x1A) {
                return 2;
            }
            if (defType1 == 2 || defType2 == 2) {
                return 2;
            }
        }
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x21) == 1 && waza1 != 0xFA && waza1 != 0x39 &&
            waza2 != 0xFA && waza2 != 0x39) {
            return 2;
        }
    }
    u16 hp = pokemon_GetHp((Pokemon*)buff);
    return hp <= damage ? 3 : 0;
}
}
}

extern "C" {
u8 fightAi_CreateAllWazaValid_GetDefense(u16 waza, u8 value) {
    switch (wazaDB_GetRangeId(waza)) {
    case 0:
        return value;
    case 2:
    case 4:
    case 6:
        return 2;
    case 1:
    case 7:
        return 3;
    case 5:
        return 4;
    case 3:
        return 5;
    default:
        return 0;
    }
}
}

extern "C" {
extern "C" {
void fightAi_CreateAllWazaValid(FIGHT_TRAINER* trainer, FightOutPokemon** move, u8 count) {
    u8 prob[2];
    u8 result[2];
    u16 hitWaza[2];
#ifdef __MWERKS__
    FightOutPokemon* enemies[2];
#else
    FightOutPokemon* enemies[8];
#endif
    FightOutPokemon* target[2];
    s16 pp0[4];
    s16 pp1[4];
    u16 ids0[4];
    u16 ids1[4];
    u8 defType[2][4];
    u16 sum[2][2];
    s16 pp[2][4];
    u16 waza[2][4];
    u16 damage[2][4][2];
    u8 a;
    u8 c;
    AllWazaValid* tbl;
    u16 n;
    u8 comb;
    u8 (*hitFunc)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
    u8 i;
    u8 j;
    u8 k;
    u8 b;
    u8 d;
    u8 hit0;
    u8 hit1;

    if (trainer == NULL) {
        return;
    }
    fightAi_InitAllWazaValid();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 2; k++) {
                damage[i][j][k] = 0;
                sum[i][k] = 0;
                result[k] = 0;
            }
            defType[i][j] = 0;
            pp[i][j] = 0;
            waza[i][j] = 0;
        }
        enemies[i] = NULL;
        prob[i] = 0;
        hitWaza[i] = 0;
        target[i] = NULL;
    }
    if (move[0] != NULL) {
        fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer, move[0], ids0, pp0, 1);
    }
    if (move[1] != NULL) {
        fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer, move[1], ids1, pp1, 1);
    }
    n = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, enemies, 0, 1);
    for (i = 0; i < 2; i++) {
        if (move[i] == NULL) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (i == 0) {
                waza[i][j] = ids0[j];
                pp[i][j] = pp0[j];
            } else {
                waza[i][j] = ids1[j];
                pp[i][j] = pp1[j];
            }
            if (waza[i][j] != 0) {
                prob[i] = fightAi_WazaSuccessProbability(trainer, move[i], enemies, waza[i][j]);
                for (k = 0; k < 2; k++) {
                    if (enemies[k] != NULL) {
                        damage[i][j][k] = fightTrainerAiWazaDoWazaDamageFunc(trainer, move[i], waza[i][j], enemies[k], 0);
                    }
                }
            }
        }
    }
    ai_allwaza_valid_work.count = count;
    tbl = ai_allwaza_valid_tbl;
    for (a = 0; a < 4; a++) {
        for (b = 0; b < 2; b++) {
            for (c = 0; c < 4; c++) {
                for (d = 0; d < 2; d++) {
                    sum[0][1] = 0;
                    sum[0][0] = 0;
                    sum[1][1] = 0;
                    sum[1][0] = 0;
                    hitWaza[0] = 0;
                    hitWaza[1] = 0;
                    if (move[0] != NULL && waza[0][a] != 0) {
                        defType[0][a] = fightAi_CreateAllWazaValid_GetDefense(waza[0][a], b);
                        switch (defType[0][a]) {
                        case 0:
                            sum[0][0] += damage[0][a][0];
                            target[0] = enemies[0];
                            break;
                        case 1:
                            sum[0][1] += damage[0][a][1];
                            target[0] = enemies[1];
                            break;
                        case 2:
                            sum[0][0] += damage[0][a][0];
                            sum[0][1] += damage[0][a][1];
                            target[0] = enemies[0];
                            break;
                        case 3:
                            target[0] = enemies[0];
                            break;
                        case 4:
                            target[0] = move[0];
                            break;
                        case 5:
                            target[0] = enemies[GC_MODS(HSD_Rand(), n)];
                            break;
                        }
                        if (defType[0][a] == 2) {
                            hitFunc = (u8 (*)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*))wazaDB_GetFightTrainerAiWazaHitFuncPtr(waza[0][a]);
                            hit0 = 0;
                            hit1 = 0;
                            if (enemies[0] != NULL && hitFunc(trainer, move[0], waza[0][a], enemies[0]) == 1 &&
                                fightTrainerAiWazaDoWazaHitFunc(trainer, move[0], waza[0][a], enemies[0]) == 1) {
                                hit0 = 1;
                            }
                            if (enemies[1] != NULL && hitFunc(trainer, move[0], waza[0][a], enemies[1]) == 1 &&
                                fightTrainerAiWazaDoWazaHitFunc(trainer, move[0], waza[0][a], enemies[1]) == 1) {
                                hit1 = 1;
                            }
                            if (hit0 == 1 || hit1 == 1) {
                                hitWaza[0] = waza[0][a];
                            } else {
                                hitWaza[0] = 0;
                            }
                        } else {
                            hitFunc = (u8 (*)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*))wazaDB_GetFightTrainerAiWazaHitFuncPtr(waza[0][a]);
                            if (target[0] != NULL && hitFunc(trainer, move[0], waza[0][a], target[0]) == 1 &&
                                fightTrainerAiWazaDoWazaHitFunc(trainer, move[0], waza[0][a], target[0]) == 1) {
                                hitWaza[0] = waza[0][a];
                            } else {
                                hitWaza[0] = 0;
                            }
                        }
                    }
                    if (move[1] != NULL && waza[1][c] != 0) {
                        defType[1][c] = fightAi_CreateAllWazaValid_GetDefense(waza[1][c], d);
                        switch (defType[1][c]) {
                        case 0:
                            sum[1][0] += damage[1][c][0];
                            target[1] = enemies[0];
                            break;
                        case 1:
                            sum[1][1] += damage[1][c][1];
                            target[1] = enemies[1];
                            break;
                        case 3:
                            target[1] = enemies[0];
                            break;
                        case 4:
                            target[1] = move[1];
                            break;
                        case 2:
                            sum[1][0] += damage[1][c][0];
                            sum[1][1] += damage[1][c][1];
                            target[1] = enemies[1];
                            break;
                        case 5:
                            target[1] = enemies[GC_MODS(HSD_Rand(), n)];
                            break;
                        }
                        if (defType[1][c] == 2) {
                            hitFunc = (u8 (*)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*))wazaDB_GetFightTrainerAiWazaHitFuncPtr(waza[1][c]);
                            hit0 = 0;
                            hit1 = 0;
                            if (enemies[0] != NULL && hitFunc(trainer, move[1], waza[1][c], enemies[0]) == 1 &&
                                fightTrainerAiWazaDoWazaHitFunc(trainer, move[1], waza[1][c], enemies[0]) == 1) {
                                hit0 = 1;
                            }
                            if (enemies[1] != NULL && hitFunc(trainer, move[1], waza[1][c], enemies[1]) == 1 &&
                                fightTrainerAiWazaDoWazaHitFunc(trainer, move[1], waza[1][c], enemies[1]) == 1) {
                                hit1 = 1;
                            }
                            if (hit0 == 1 || hit1 == 1) {
                                hitWaza[1] = waza[1][c];
                            } else {
                                hitWaza[1] = 0;
                            }
                        } else {
                            hitFunc = (u8 (*)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*))wazaDB_GetFightTrainerAiWazaHitFuncPtr(waza[1][c]);
                            if (target[1] != NULL && hitFunc(trainer, move[1], waza[1][c], target[1]) == 1 &&
                                fightTrainerAiWazaDoWazaHitFunc(trainer, move[1], waza[1][c], target[1]) == 1) {
                                hitWaza[1] = waza[1][c];
                            } else {
                                hitWaza[1] = 0;
                            }
                        }
                    }
                    comb = fightAi_GetWazaCombValue(enemies, sum, prob);
                    result[0] = fightAi_AttackResult(trainer, enemies[0], hitWaza[0], hitWaza[1], sum[0][0] + sum[1][0]);
                    result[1] = fightAi_AttackResult(trainer, enemies[1], hitWaza[0], hitWaza[1], sum[0][1] + sum[1][1]);
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].a[0] = (GCuptr)move[0];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].a[1] = (GCuptr)move[1];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].b[0] = (GCuptr)target[0];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].b[1] = (GCuptr)target[1];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].c[0] = hitWaza[0];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].c[1] = hitWaza[1];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].d[0] = pp[0][a];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].d[1] = pp[1][c];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].e[0] = defType[0][a];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].e[1] = defType[1][c];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].f[0] = prob[0];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].f[1] = prob[1];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].g = comb;
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].h[0][0] = sum[0][0];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].h[0][1] = sum[0][1];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].h[1][0] = sum[1][0];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].h[1][1] = sum[1][1];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].k[0] = result[0];
                    tbl[(s16)(b * 8 + a * 16 + c * 2 + d)].k[1] = result[1];
                }
            }
        }
    }
}
}
}

extern "C" {
void fightAi_CreateAction_FromAllWazaValid(FIGHT_TRAINER* t, AllWazaValid* v) {
    u8 type = fightFloor_GetFightType(0);
    u8 i;
    for (i = 0; i < 2; i++) {
        FightOutPokemon* self = (FightOutPokemon*)v->a[i];
        u16 waza = v->c[i];
        s8 index = v->d[i];
        FightOutPokemon* target = (FightOutPokemon*)v->b[i];
        if (self != 0 && target != 0 && fightActionCheckValid(fightOutPokemon_GetFightActionBuffPtr(self)) != 1) {
            void* defender = fightSeqSelectDefensePokemonPtr(self, waza, (u8)type, fightTrainerAiWazaSelectDefensePokemon, 1, 0, -1);
            s32 side;
            if (defender != 0) {
                target = (FightOutPokemon*)defender;
            }
            if (target == 0) {
                break;
            }
            side = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target, type);
            fightOutPokemonCreateFightActionAttackWaza(self, 0, 0x13, 0, fight_action_data_waza, waza, side, index, 0);
        }
    }
}
}

extern "C" {
extern "C" {
extern "C" {
void fightAi_AllWazaValid_AddComboList(FIGHT_TRAINER* t, AllWazaValid* list, u8* count, u8 kind0, s32 value0, s8 kind1,
                                       s32 value1) {
    u8 kind[2];
    s32 value[2];
    u8 hit[2];
    u8 i;
    u8 j;
    u8 n;
    kind[0] = kind0;
    kind[1] = kind1;
    value[0] = value0;
    value[1] = value1;
    n = *count;
    for (i = 0; i < 0x40; i++) {
        hit[0] = 0;
        hit[1] = 0;
        for (j = 0; j < 2; j++) {
            switch (kind[j]) {
            case 0:
                hit[0]++;
                hit[1]++;
                break;
            case 1: {

                if (value[j] != 0) {
                    if (ai_allwaza_valid_tbl[i].c[0] == value[j]) {
                        if (j == 0) {
                            hit[0]++;
                        }
                        if (j == 1) {
                            hit[1]++;
                        }
                    }
                    if (ai_allwaza_valid_tbl[i].c[1] == value[j]) {
                        if (j == 0) {
                            hit[1]++;
                        }
                        if (j == 1) {
                            hit[0]++;
                        }
                    }
                }
                break;
            }
            case 2: {

                if (value[j] != 0) {
                    if (wazaIsWazaTypeId(ai_allwaza_valid_tbl[i].c[0], value[j]) == 1) {
                        if (j == 0) {
                            hit[0]++;
                        }
                        if (j == 1) {
                            hit[1]++;
                        }
                    }
                    if (wazaIsWazaTypeId(ai_allwaza_valid_tbl[i].c[1], value[j]) == 1) {
                        if (j == 0) {
                            hit[1]++;
                        }
                        if (j == 1) {
                            hit[0]++;
                        }
                    }
                }
                break;
            }
            case 3:
                if (value[j] != -1) {
                    if (value[j] == fightTrainerAiGetWazaZokuseiDataId(t, ai_allwaza_valid_tbl[i].c[0], (FightOutPokemon*)ai_allwaza_valid_tbl[i].a[0])) {
                        if (j == 0) {
                            hit[0]++;
                        }
                        if (j == 1) {
                            hit[1]++;
                        }
                    }
                    if (value[j] == fightTrainerAiGetWazaZokuseiDataId(t, ai_allwaza_valid_tbl[i].c[1], (FightOutPokemon*)ai_allwaza_valid_tbl[i].a[1])) {
                        if (j == 0) {
                            hit[1]++;
                        }
                        if (j == 1) {
                            hit[0]++;
                        }
                    }
                }
                break;
            }
        }
        if (hit[0] == 2 || hit[1] == 2) {
            fightAi_CopyAllWazaValidTable(&list[n], &ai_allwaza_valid_tbl[i]);
            n++;
        }
    }
    *count = n;
}

void fightAi_AllWazaValid_DelComboList(FIGHT_TRAINER* t, AllWazaValid* list, u8* count, u8 kind0, s32 value0, s8 kind1,
                                       s32 value1, u8 keep) {
    AllWazaValid tmp[0x40];
    u8 kind[2];
    s32 value[2];
    u8 hit[2];
    u8 i;
    u8 j;
    u8 n;
    kind[0] = kind0;
    kind[1] = kind1;
    n = 0;
    value[0] = value0;
    value[1] = value1;
    for (i = 0; i < *count; i++) {
        hit[0] = 0;
        hit[1] = 0;
        fightAi_InitAllWazaValidSub(&tmp[i]);
        for (j = 0; j < 2; j++) {
            switch (kind[j]) {
            case 0:
                hit[0]++;
                hit[1]++;
                break;
            case 1: {

                if (value[j] != 0) {
                    if (list[i].c[0] == value[j]) {
                        if (j == 0) {
                            hit[0]++;
                        }
                        if (j == 1) {
                            hit[1]++;
                        }
                    }
                    if (list[i].c[1] == value[j]) {
                        if (j == 0) {
                            hit[1]++;
                        }
                        if (j == 1) {
                            hit[0]++;
                        }
                    }
                }
                break;
            }
            case 2: {

                if (value[j] != 0) {
                    if (wazaIsWazaTypeId(list[i].c[0], value[j]) == 1) {
                        if (j == 0) {
                            hit[0]++;
                        }
                        if (j == 1) {
                            hit[1]++;
                        }
                    }
                    if (wazaIsWazaTypeId(list[i].c[1], value[j]) == 1) {
                        if (j == 0) {
                            hit[1]++;
                        }
                        if (j == 1) {
                            hit[0]++;
                        }
                    }
                }
                break;
            }
            case 3:
                if (value[j] != -1) {
                    if (value[j] == fightTrainerAiGetWazaZokuseiDataId(t, list[i].c[0], (FightOutPokemon*)ai_allwaza_valid_tbl[i].a[0])) {
                        if (j == 0) {
                            hit[0]++;
                        }
                        if (j == 1) {
                            hit[1]++;
                        }
                    }
                    if (value[j] == fightTrainerAiGetWazaZokuseiDataId(t, list[i].c[1], (FightOutPokemon*)ai_allwaza_valid_tbl[i].a[1])) {
                        if (j == 0) {
                            hit[1]++;
                        }
                        if (j == 1) {
                            hit[0]++;
                        }
                    }
                }
                break;
            }
        }
        if (hit[0] == 2 || hit[1] == 2) {
            if (keep == 1) {
                fightAi_CopyAllWazaValidTable(&tmp[n], &list[i]);
                n++;
            }
        } else if (keep == 0) {
            fightAi_CopyAllWazaValidTable(&tmp[n], &list[i]);
            n++;
        }
    }
    *count = n;
    for (i = 0; i < 0x40; i++) {
        fightAi_CopyAllWazaValidTable(&list[i], &tmp[i]);
    }
}
}
}
}

extern "C" {
extern "C" {
u8 fightAi_HitCheckWazaAboutJoutaiAndType(FIGHT_TRAINER* t, FightOutPokemon* atk, FightOutPokemon* def, u16 waza) {
    FightPokemon* atkFp;
    FightPokemon* defFp;
    u16 defType1;
    u16 defType2;
    u16 zokusei;
    u8 ai;
    FightOutPokemon* ally[8];
    if (t == 0) {
        return 0;
    }
    if (atk == 0) {
        return 0;
    }
    if (def == 0) {
        return 0;
    }
    if (waza == 0) {
        return 0;
    }
    atkFp = fightOutPokemon_GetFightPokemonPtr(atk);
    defFp = fightOutPokemon_GetFightPokemonPtr(def);
    fightPokemon_GetPokemonBuffPtr(atkFp);
    fightPokemon_GetPokemonBuffPtr(defFp);
    defType1 = fightOutPokemonGetZokuseiDataId(def, 0);
    defType2 = fightOutPokemonGetZokuseiDataId(def, 1);
    zokusei = fightTrainerAiGetWazaZokuseiDataId(t, waza, atk);
    ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(t));
    fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, ally, 1, 1);
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(ai) == 1 && fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x1D) == 0 &&
        waza != 0xC3 && fightAi_LateDefPokeThanAllyPoke(ally, def) != 1) {
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x1F) == 1 &&
            (waza != 0x57 || waza != 0x147 || waza != 0x10 || waza != 0xEF)) {
            return 0;
        }
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x20) == 1) {
            if (waza != 0x59 || waza != 0xDE) {
                return 0;
            }
            if (_fightTrainerAiGetFightPokemonTokuseiDataId(t, defFp) == 0x1A) {
                return 0;
            }
            if (defType1 == 2 || defType2 == 2) {
                return 0;
            }
        }
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x21) == 1 && (waza != 0xFA || waza != 0x39)) {
            return 0;
        }
    }
    if (fightTrainerAiDB_GetZokuseiCheckFlag(ai) == 1 &&
        (zokuseiGetWazaJoutai(zokusei, defType1) == 0x43 || zokuseiGetWazaJoutai(zokusei, defType2) == 0x43)) {
        return 0;
    }
    return 1;
}

PCRET(s16) fightAi_ThreatEnemyValue(FIGHT_TRAINER* t, FightOutPokemon* atk, FightOutPokemon* def, s16 tenki, u32 unused,
                             PCARG(s8, s32) hit, PCARG(s8, s32) kill) {
    u8 i;
    s16 value;
    FightPokemon* defFp;
    Pokemon* atkBuff;
    u8 maxLv;
    u16 trainerNum;
    u16 entryNum;
    u16 outNum;
    void* side;
    FightPokemon* atkFp;
    Pokemon* defBuff;
    FIGHT_TRAINER* defTrainer;
    u8 defLv;
    u16 atkSpeed;
    u16 defSpeed;
    u16 allyNum;
    u16 hp;
    u16 waza;
    FightOutPokemon* allies[8];
    FightOutPokemon* enemies[8];
    FightPokemon* allyFp[24];
    FightPokemon* enemyFp[24];

    value = 0;
    maxLv = 0;
    trainerNum = fightFloor_GetFightTypeTrainerNum(0);
    entryNum = fightFloor_GetFightTypeEntryPokemonNum(0);
    outNum = fightFloor_GetFightTypeFightoutPokemonNum(0);
    if (atk == 0) {
        return 0;
    }
    if (def == 0) {
        return 0;
    }
    atkFp = fightOutPokemon_GetFightPokemonPtr(atk);
    defFp = fightOutPokemon_GetFightPokemonPtr(def);
    atkBuff = (Pokemon*)fightPokemon_GetPokemonBuffPtr(atkFp);
    defBuff = (Pokemon*)fightPokemon_GetPokemonBuffPtr(defFp);
    fightFloorGetFightPokemonPtrToFightTrainerPtr(0, atkFp);
    defTrainer = (FIGHT_TRAINER*)fightFloorGetFightPokemonPtrToFightTrainerPtr(0, defFp);
    defLv = pokemon_GetLevel(defBuff);
    side = fightTargetGetPtrAsNowFightType(2, (FightOutPokemon*)t);
    atkSpeed = pokemon_GetNimbleness(atkBuff);
    defSpeed = pokemon_GetNimbleness(defBuff);
    allyNum = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, allies, 1, 1);
    fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, enemies, 0, 1);
    fightFloorGetFightTrainerFightPokemonPtrAry(0, t, allyFp, 1, 1);
    fightFloorGetFightTrainerFightPokemonPtrAry(0, t, enemyFp, 0, 1);
    hp = fightTrainerAiGetFightOutPokemonNowHp(t, def);
    for (i = 0; i < 4; i++) {
        waza = pokemon_GetPokemonWazaDataId(atkBuff, (u8)i);
        if (waza != 0x176 && waza != 0 && waza != 0x163) {
            u8 res = fightTrainerAiWazaDoWazaHitFunc(t, atk, waza, def);
            if (res == 1 && hit == -1) {
                hit = 1;
            }
            if (fightTrainerAiIsWazaTypeId(t, waza, 1) != 0) {
                fightTrainerAiWazaDoWazaDamageFunc(t, atk, waza, def, 1);
                if ((s32)hp < fightTrainerAiWazaDoWazaDamageFunc(t, atk, waza, def, 0) && res == 1 && kill == -1) {
                    kill = 1;
                }
            }
        }
    }
    if (tenki == -1) {
        tenki = fightFloorGetNowTenkouDataId(0, 0);
    }
    for (i = 0; i < allyNum; i++) {
        if (maxLv < pokemon_GetLevel((Pokemon*)fightOutPokemonGetPokemonPtr(allies[i]))) {
            maxLv = pokemon_GetLevel((Pokemon*)fightOutPokemonGetPokemonPtr(allies[i]));
        }
    }
    fightSideGetHikaeFightPokemonNum(side, trainerNum, entryNum, outNum);
    for (i = 0; i < 8; i++) {
        u32 flag = fightAi_GetEnemyWazaAndFlag(t, defFp, &waza, i);
        if (waza != 0) {
            u16 zokusei = fightAi_GetWazaZokuseiData_ThinkWeatherBall(waza, tenki);
            if ((u8)fightAi_AppointWazaKoukaFlag(atk, def, zokusei) == 0x41) {
                if ((u8)flag == 2) {
                    value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x288);
                }
                if ((u8)flag == 1) {
                    value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x289);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        waza = pokemon_GetPokemonWazaDataId(atkBuff, (u8)i);
        if (waza != 0) {
            u16 zokusei = fightAi_GetWazaZokuseiData_ThinkWeatherBall(waza, tenki);
            if ((u8)fightAi_AppointWazaKoukaFlag(atk, def, zokusei) == 0x41) {
                value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x28A);
            }
        }
    }
    value += (s16)((defLv - maxLv) * fightTrainerAiValueAddsubDB_GetValue(0x28B));
    for (i = 3; i < 12; i++) {
        fightAi_GetEnemyWazaAndFlag(t, defFp, &waza, i);
        if (waza == 0x78 || waza == 0x99) {
            value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x28C);
        }
        if (waza == 0x59) {
            value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x28E);
        }
    }
    for (i = 0; i < 12; i++) {
        u32 flag = fightAi_GetEnemyWazaAndFlag(t, defFp, &waza, i);
        s32 damage = fightTrainerAiWazaDoWazaDamageFunc(t, def, waza, atk, 0);
        if (fightAi_DamageKizetsuFlag(allies, damage) == 1) {
            if ((u8)flag == 2) {
                value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x28F);
            }
            if ((u8)flag == 1) {
                value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x290);
            }
        }
    }
    if (atkSpeed < defSpeed) {
        value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x291);
    }
    {
        u16 cnt = fightTrainerAiGetFightOutPokemonAllAbiCnt(defTrainer, def);
        s16 add = (cnt - 0x2A) * fightTrainerAiValueAddsubDB_GetValue(0x292);
        if (add > 0) {
            value += add;
        }
    }
    if (fightAi_PokemonTokuseiMoukaFlag(def) == 2) {
        value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x293);
    }
    if (fightAi_PokemonTokuseiMoukaFlag(def) == 1) {
        value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x294);
    }
    if (hit == 0) {
        value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x295);
    }
    if (kill == 1) {
        value = fightTrainerAiAddValueByAddsubDataId(value, t, 0x296);
    }
    return value;
}
}
}

extern "C" {
FightOutPokemon* fightAi_SelectDefPoke(FIGHT_TRAINER* t, FightOutPokemon* self, FightOutPokemon** cand, u16 count, u16 waza, s8 mode) {
    u8 i;
    s16 best;
    s16 value;
    u8 candidates[64];
    u8 num;
#ifndef __MWERKS__
    num = 0;
#endif
    u8 type = fightFloor_GetFightType(0);
    switch (wazaDB_GetRangeId(waza)) {
    case 0:
        best = -0xff;
        for (i = 0; i < count; i++) {
            value = fightAi_ThreatEnemyValue(t, self, cand[i], (u16)mode, 0, -1, -1);
            if (best < value) {
                candidates[0] = i;
                best = value;
                num = 1;
            } else if (best == value && best > -0xff) {
                candidates[num] = i;
                num++;
            }
        }
#ifdef __MWERKS__
        return cand[candidates[GC_MODS(HSD_Rand(), num)]];
#else
        return cand[aiPickTied(candidates, HSD_Rand(), num, count)];
#endif
    }
    return (FightOutPokemon*)fightSeqSelectDefensePokemonPtr(self, waza, type, 0, 1, 1, -1);
}

u16 fightAi_GetWazaZokuseiData_ThinkWeatherBall(u16 waza, u16 weather) {
    u8 zokusei = (u8)wazaDB_GetZokuseiDataId(waza);
    if (waza == 0x137) {
        switch (weather) {
        case 1:
            return 0xa;
        case 2:
            return 0xb;
        case 3:
            return 5;
        case 5:
            return 0;
        case 4:
            return 0xf;
        }
    }
    return zokusei;
}

u8 fightAi_PokemonTokuseiMoukaFlag(FightOutPokemon* a) {
    FightPokemon* fp = fightOutPokemon_GetFightPokemonPtr(a);
    GCuptr trainer = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, fp);
    if (fightOutPokemonIsNokoriHpFollowing(a, 3) == 1) {
        if (fightAi_GetTokuseiHaveFlag(trainer, a, 0x42) == 2 || fightAi_GetTokuseiHaveFlag(trainer, a, 0x44) == 2 || fightAi_GetTokuseiHaveFlag(trainer, a, 0x41) == 2 || fightAi_GetTokuseiHaveFlag(trainer, a, 0x43) == 2) {
            return 2;
        }
        if (fightAi_GetTokuseiHaveFlag(trainer, a, 0x42) == 1 || fightAi_GetTokuseiHaveFlag(trainer, a, 0x44) == 1 || fightAi_GetTokuseiHaveFlag(trainer, a, 0x41) == 1 || fightAi_GetTokuseiHaveFlag(trainer, a, 0x43) == 1) {
            return 1;
        }
    }
    return 0;
}

u8 fightAi_DamageKizetsuFlag(FightOutPokemon** ary, s32 damage) {
    u8 i;
    for (i = 0; i < 8; i++) {
        if (ary[i] != 0) {
            if (damage >= pokemon_GetHp(fightOutPokemonGetPokemonPtr(ary[i]))) {
                return 1;
            }
        }
    }
    return 0;
}

u32 fightAi_AppointWazaKoukaFlag(FightOutPokemon* a, FightOutPokemon* b, u16 zokusei) {
    u16 ownZ[2];
    u16 otherZ[2];
    u16 r1;
    u16 r2;
    u8 i;
    if (a == 0) {
        return 0;
    }
    if (b == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        ownZ[i] = fightOutPokemon_GetZokuseiDataId(a, i);
        otherZ[i] = fightOutPokemon_GetZokuseiDataId(b, i);
    }
    if (otherZ[0] == zokusei || otherZ[1] == zokusei) {
        r1 = zokuseiGetWazaJoutai(zokusei, ownZ[0]);
        r2 = zokuseiGetWazaJoutai(zokusei, ownZ[1]);
        if (r1 == 0x43 || r2 == 0x43) {
            return 0x43;
        }
        switch (r1) {
        case 0x42:
            switch (r2) {
            case 0x3f:
            case 0x42:
                return 0x42;
            case 0x41:
                return 0x3f;
            }
            break;
        case 0x3f:
            switch (r2) {
            case 0x42:
                return 0x42;
            case 0x3f:
                return 0x3f;
            case 0x41:
                return 0x41;
            }
            break;
        case 0x41:
            switch (r2) {
            case 0x42:
                return 0x3f;
            case 0x41:
            case 0x3f:
                return 0x41;
            }
            break;
        }
    }
    return 0;
}

u8 fightAi_LateDefPokeThanAllyPoke(FightOutPokemon** ary, FightOutPokemon* self) {
    FightOutPokemon* first = ary[0];
    if (first != 0 || ary[1] != 0) {
        if (first != 0 && ary[1] != 0) {
            if (fightFloorCmpfightOutPokemonNimbleness(0, first, self, 1) == 1 && fightFloorCmpfightOutPokemonNimbleness(0, ary[1], self, 1) == 1) {
                return 1;
            }
        } else if (first != 0) {
            if (fightFloorCmpfightOutPokemonNimbleness(0, first, self, 1) == 1) {
                return 1;
            }
        } else if (ary[1] != 0) {
            if (fightFloorCmpfightOutPokemonNimbleness(0, ary[1], self, 1) == 1) {
                return 1;
            }
        }
    }
    return 0;
}
}

extern "C" {
extern "C" {
void fightAi_AllWazaValid_DelListFromSpeed(FIGHT_TRAINER* t, AllWazaValid* list, u8* count, u16 waza, u8 faster) {
    u32 fightAbicntDoKakeWaru(u16, u32);
    AllWazaValid* e;
    u32 speed[2];
    s32 eff[2];
    u8 cnt[2];
    s8 i;
    s8 k;
    s8 m;
    for (i = 0; i < *count; i++) {
        s8 j;
        u8 del = 0;
        e = &list[i];
        for (j = 0; j < 2; j++) {
            speed[j] = (u16)pokemon_GetNimbleness((Pokemon*)fightOutPokemonGetPokemonPtr((FightOutPokemon*)e->a[j]));
            cnt[j] = fightTrainerAiGetFightOutPokemonAbiCntSubayasa(t, (FightOutPokemon*)e->a[j]);
            if (cnt[j] != 6) {
                eff[j] = fightAbicntDoKakeWaru(cnt[j], speed[j]);
            } else {
                eff[j] = speed[j];
            }
        }
        if (faster == 1) {
            if (waza == e->c[0] && eff[0] < eff[1]) {
                del = 1;
            } else if (waza == e->c[1] && eff[0] > eff[1]) {
                del = 1;
            }
        } else if (waza == e->c[0] && eff[0] > eff[1]) {
            del = 1;
        } else if (waza == e->c[1] && eff[0] < eff[1]) {
            del = 1;
        }
        if (del == 1) {
            fightAi_InitAllWazaValidSub(e);
            i--;
            (*count)--;
            for (k = 0; k < *count; k++) {
                list[k] = list[k + 1];
                fightAi_CopyAllWazaValidTable(&list[k], &list[k + 1]);
            }
        }
    }
    for (m = *count; m < 0x40; m++) {
        fightAi_InitAllWazaValidSub(&list[m]);
    }
}
}
}

extern "C" {
u8 fightAi_CreateFightActionAttckWaza(FightOutPokemon* self, FightOutPokemon* target, u16 waza, s16 index) {
    s8 type;
    void* defender;
    type = fightFloor_GetFightType(0);
    if (self == 0) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    if (waza == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    defender = fightSeqSelectDefensePokemonPtr(self, waza, type, fightTrainerAiWazaSelectDefensePokemon, 1, 0, -1);
    if (defender != 0) {
        target = (FightOutPokemon*)defender;
    }
    if (target == 0) {
        return 0;
    }
    fightOutPokemonCreateFightActionAttackWaza(self, 0, 0x13, 0, fight_action_data_waza, (u16)waza,
                                               fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target, type), index, 0);
    return 1;
}

u8 fightAi_CreateFightActionAttckIrekae(FightOutPokemon* a, s16 index) {
    if (a == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    fightOutPokemonCreateFightAction(a, 0, 9, 0, fight_action_data_turn, index);
    return 1;
}

s32 fightAi_CopyAllWazaValidTable(AllWazaValid* dst, AllWazaValid* src) {
    u8 i;
    u8 j;
    if (dst == 0 || src == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            dst->a[i] = src->a[i];
            dst->b[i] = src->b[i];
            dst->c[i] = src->c[i];
            dst->d[i] = src->d[i];
            dst->e[i] = src->e[i];
            dst->f[i] = src->f[i];
            dst->g = src->g;
            dst->h[i][j] = src->h[i][j];
            dst->k[j] = src->k[j];
        }
    }
    return 1;
}

u8 fightTrainerAi_SelComboPartner(Pokemon** party, Pokemon** out, u8 num, FIGHT_TRAINER* t) {
    u8 first[8];
    u8 i;
    u8 flag;
    u8 j;
    u8 k;
    u8 list[12];
    u8 max;
    u8 order[4] = {0, 1, 2, 3};
    DeckTrainer* deck;
    u8 n;
    u8 second[8];
    u8 nFirst;
    u8 nSecond;
    u8 ok;
    u8 count;
    u8 tries;
    u8 x;
    u8 y;
#ifndef __MWERKS__
    ok = 1;
#endif
    deck = DeckTrainer::getDeckTrainerObj(fightTrainer_GetFightTrainerDataId(t));
    max = fightFloor_GetFightTypeFightoutPokemonNum(0);
    for (i = 0; i < 20; i++) {
        s32 a = HSD_Rand();
        s32 b = HSD_Rand();
        u8 ia = a % 4;
        u8 ib = b % 4;
        u8 tmp = order[ia];
        order[ia] = order[ib];
        order[ib] = tmp;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        u16 id = deck->getComboID(order[i]);
        if (id != 0) {
            flag = comboid[id].flag;
            if (comboid[id].kind == 2) {
                if (max == 1) {
                    continue;
                }
                nFirst = 0;
                for (k = 0; k < num; k++) {
                    u8 has = pokemon_GetComboPartner(party[k], order[i], 1) != 0;
                    if (has) {
                        first[nFirst++] = k;
                    }
                }
                nSecond = 0;
                for (j = 0; j < num; j++) {
                    u8 has = pokemon_GetComboPartner(party[j], order[i], 0) != 0;
                    if (flag == 0) {
                        if (has) {
                            second[nSecond++] = j;
                        }
                    } else if (has == 1) {
                        ok = 1;
                    } else {
                        second[nSecond++] = j;
                    }
                }
                if (nFirst > 0 && nSecond > 0) {
                    tries = 0;
                    do {
                        x = HSD_Rand() % nFirst;
                        y = HSD_Rand() % nSecond;
                        tries++;
                    } while (tries <= 100 && first[x] == second[y]);
                    if (flag == 1) {
                        if (ok == 1) {
                            out[n] = party[first[x]];
                            out[(u8)(n + 1)] = party[second[y]];
                            return n + 2;
                        }
                    } else {
                        out[n] = party[first[x]];
                        out[(u8)(n + 1)] = party[second[y]];
                        return n + 2;
                    }
                }
            }
            if (comboid[id].kind == 1) {
                count = 0;
                for (j = 0; j < num; j++) {
                    u8 has = pokemon_GetComboPartner(party[j], order[i], 1) != 0;
                    if (has) {
                        list[count++] = j;
                    }
                }
                for (j = 0; j < num; j++) {
                    u8 has = pokemon_GetComboPartner(party[j], order[i], 0) != 0;
                    if (has) {
                        list[count++] = j;
                    }
                }
                if (count > 0) {
                    out[n++] = party[list[(u8)(HSD_Rand() % count)]];
                    if (n >= max) {
                        return n;
                    }
                }
            }
        }
    }
    return n;
}
}
