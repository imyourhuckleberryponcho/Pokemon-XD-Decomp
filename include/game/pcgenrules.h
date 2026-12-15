#ifndef GAME_PCGENRULES_H
#define GAME_PCGENRULES_H
#ifndef __MWERKS__
#include <dolphin/types.h>
struct FightOutPokemon;
#ifdef __cplusplus
extern "C" {
#endif
extern s32 (*PortXD_StatusTurns)(u16 joutaiId, s32 turns, void* owner);
extern s32 (*PortXD_ConfusionHitsSelf)(struct FightOutPokemon* p, s32 hits);
extern u32 (*PortXD_BattleExp)(struct FightOutPokemon* loser, void* winner, u32 exp, u16 giveExp, s32 metCount,
                               s32 shareCount);
extern u16 (*PortXD_HiddenPowerPower)(void* pokemon, u16 power);
#ifdef __cplusplus
}
#endif
#endif

#endif
