#include <dolphin/types.h>

static u8 _menuMainExec;

extern "C" {

void menuColosseumBattleConnectionExit(void) {}

#pragma push
#pragma peephole off
#pragma optimization_level 2
BOOL menuColosseumBattleConnectionMain(void) {
    u8 prev = _menuMainExec;
    _menuMainExec = TRUE;
    s32 first = 1 - prev;
    return prev;
}
#pragma pop

void menuColosseumBattleConnectionInit(void) { _menuMainExec = FALSE; }

}
