#ifndef GAME_PCWAZAFOV_H
#define GAME_PCWAZAFOV_H
#ifndef __MWERKS__
#include <dolphin/types.h>
#ifdef __cplusplus
extern "C" {
#endif
extern f32 PortXD_WazaFovLow;
extern f32 PortXD_WazaFovHigh;
#ifdef __cplusplus
}
#endif
#define WAZA_FOV_LOW PortXD_WazaFovLow
#define WAZA_FOV_HIGH PortXD_WazaFovHigh
#else
#define WAZA_FOV_LOW 0.6f
#define WAZA_FOV_HIGH 1.8f
#endif

#endif
