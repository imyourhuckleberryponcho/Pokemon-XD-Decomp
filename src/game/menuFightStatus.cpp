#include <dolphin/types.h>
#include <game/pcret.h>
#include <game/gcdata.h>
#include <game/gcptr.h>
#include <game/statusval.h>
#include <dolphin/gx/GXVert.h>

#pragma peephole off

struct MenuFightStatusState {
    u8 unk0[0x16];
    u8 darkFlag;
    u8 level;
    s16 maxHP;
    s16 hp;
    union {
        u32 maxExp;
        f32 maxExpF;
    };
    union {
        u32 exp;
        f32 expF;
    };
    u16 spriteID;
    u16 faceID;
    u8 kind;
    u8 sex;
    u8 unk2A[3];
    u8 hideFlag;
};

struct tagWINDOW_WORK {
    u8 unk0;
    s8 state;
    u8 unk2[2];
    s32 id;
    u8 unk8[0x4];
    void* slotC;
    void* slot10;
    void* slot14;
    u8 pad18[0xC];
    void* slot24;
    void* slot28;
    GCuptr seq;
    u8 unk30[0x38];
    void* source;
    void* slot6C;
    void* slot70;
    void* slot74;
    void* slot78;
    void* slot7C;
    void* slot80;
    void* slot84;
    u8 pad88[0xB];
    u8 colorAlpha;
};

struct tagSPRITE_WORK {
    void* slot0;
    u8 pad4[0x2];
    s16 id;
    u8 unk8[0x4];
    void* slotC;
    u8 pad10[0x38];
    void* slot48;
    void* slot4C;
    u8 pad50[0x4];
    s16 width;
    s16 height;
    u8 unk58[0xC];
    union {
        gc_be32 color;
        u8 rgba[4];
    };
};

struct GSgfxVF;
enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <game/gsgfxlayer.h>
#include <game/ppcops.h>
#ifdef __MWERKS__
#define MFS_FIFO (*(PPCWGPipe*)GXFIFO_ADDR)
#else
#define MFS_FIFO GXWGFifo
#endif
static inline void statusVertexPosition(s16 x, s16 y) {
    MFS_FIFO.s16 = x;
    MFS_FIFO.s16 = y;
}

struct GSgfxLayer : public GSgfxLayerData {
public:
    void setRenderStateAndSelect(GSgfxVF*);
    void beginSurface(u16);
    void endSurface();
};

class DeckDarkPokemon {
public:
    u8 getPlayerLevel() const;
};
struct DarkPokemon {
public:
    u16 getDarkPokemonID() const;
};
struct Pokemon {
public:
    DarkPokemon* getDarkPokemon();
#ifdef __MWERKS__
    u8 isDarkPokemon() const;
#else
    bool isDarkPokemon() const;
#endif
};
struct MENU_POKEMON_STATUS;

struct MenuFightStatusAnim {
    s16 hpFrom;
    s16 hpFrames;
    s16 hpTime;
    u16 expDone;
    u32 expFrom;
    s16 expFrames;
    s16 expTime;
};

static f32 menuFightStatusPercent(f32 value, f32 max) {
    if (max <= 0.0f) {
        return 0.0f;
    }
    return value * 100.0f / max;
}

extern "C" {

void GSthreadSwitch(void);
void GSsndPlayNow(s32);
void GSsndStopNow(s32);
void* memcpy(void*, const void*, u32);
f32 timeGetLastFrameSec(void);
void* GSmsgGetGSchar(u32);
u32 GSmsgGetRect(u32);
#ifdef __MWERKS__
s32 GSmsgPrint2(s32, s32, s32, u32, u32);
void msgctrlSetValue(int, unsigned long);
#else
void GSmsgPrint2(s32, PCARG(s16, s32), s32, u32, u32);
void msgctrlSetValue(s32, GCuptr);
#endif
s32 winSpriteGetLayerID(tagWINDOW_WORK*, tagSPRITE_WORK*);
void winSpriteSetDisp(tagSPRITE_WORK*, u8);
u8 winSpriteGetDisp(tagSPRITE_WORK*);
DeckDarkPokemon* deckGetDeckDarkPokemon(u32);
u8 fightKind_CheckFightKind(s32);
s32 menuFightGetStatus(void);
void menuFightSetSeq(void);
void menuFightSetStatus(s32);
GCuptr menuSeqBiosGetPtr(s32);
void* windowAllocMemory(tagWINDOW_WORK*, s32);
#ifdef __MWERKS__
u8 menuFaceDispFromID(tagWINDOW_WORK*, tagSPRITE_WORK*, u16);
#else
void menuFaceDispFromID(tagWINDOW_WORK*, tagSPRITE_WORK*, u16);
#endif
#ifdef __MWERKS__
void windowDrawSprite2(s16, s16, s16, s16, u32, tagWINDOW_WORK*, u16, s32, s32);
#else
void windowDrawSprite2(s32, s32, s32, s32, s32, tagWINDOW_WORK*, u16, s32, s32);
#endif
s32 menuCloseSync(s32, s32);
s32 menuGetCursorItemID(s32);
u16 gamedataBiosGetFlag(void*, u16, u16);
StatusS32 fightFloorGetStatus(GCsptr, u32, s32, s32);
u8 menuCBBios_CurrentlyWorkingToolBattle(void);
void* fightFloorGetNowPtr(void);
void* fightFloorGetValidFightSidePtr(void*, u16);
void* fightSideGetValidFightTrainerPtr(void*, u16);
u16 fightFloorGetFightTrainerFightOutPokemonPtrAry(void*, void*, void**, u8, u8);
u8 fightTrainerIsGcHero(void*);
Pokemon* fightOutPokemonGetPokemonPtr(void*);
GSgfxLayer* GSgfxLayerFindByID(GCsptr);
GSgfxVF* GSgfxVFBuildTemp(s32, s32, s32, s32, s32, s32, s32, s32, s32);
GSgfxVF* GSgfxVFGetPredef(s32);
f64 sin(f64);
GCuptr windowSearchID(s32);
MenuFightStatusAnim* windowGetFreeWork(void*);
MenuFightStatusState* windowGetAllocPtr(void*);

s32 menuFightStatusWaitAnimeEXP(s32 id, u8 wait) {
    u32 window;

    for (;;) {
        window = windowSearchID(id);
        if (window == 0) {
            return 0;
        }
        if (windowGetFreeWork(PC_PTR(void*, window))->expFrames == 0) {
            return 0;
        }
        if (wait != 0) {
            GSthreadSwitch();
        } else {
            return 1;
        }
    }
}

void menuFightStatusStartAnimEXP(s32 id, u32 exp) {
    u32 window;
    MenuFightStatusState* state;
    MenuFightStatusAnim* anim;
    u32 diff;

    window = windowSearchID(id);
    if (window != 0) {
        state = windowGetAllocPtr(PC_PTR(void*, window));
        anim = windowGetFreeWork(PC_PTR(void*, window));
        if (exp > state->exp) {
            diff = exp - state->exp;
        } else {
            diff = state->exp - exp;
        }
        anim->expFrames = diff * 100 / state->maxExp;
        if (anim->expFrames < 15) {
            anim->expFrames = 15;
        }
        anim->expFrom = state->exp;
        state->exp = exp;
        anim->expTime = 0;
        if (exp == state->maxExp) {
            anim->expDone = 1;
        }
        GSsndPlayNow(0x24);
    }
}

s32 menuFightStatusWaitAnimeHP(s32 id, u8 wait) {
    u32 window;

    for (;;) {
        window = windowSearchID(id);
        if (window == 0) {
            return 0;
        }
        if (windowGetFreeWork(PC_PTR(void*, window))->hpFrames == 0) {
            return 0;
        }
        if (wait != 0) {
            GSthreadSwitch();
        } else {
            return 1;
        }
    }
}

void menuFightStatusStartAnimHP(s32 id, s16 hp) {
    u32 window;
    MenuFightStatusState* state;
    MenuFightStatusAnim* anim;
    s32 diff;

    window = windowSearchID(id);
    if (window != 0) {
        state = windowGetAllocPtr(PC_PTR(void*, window));
        anim = windowGetFreeWork(PC_PTR(void*, window));
        diff = state->hp - hp;
        if (diff < 0) {
            diff = -diff;
        }
        anim->hpFrames = diff * 100 / state->maxHP;
        if (anim->hpFrames <= 0) {
            anim->hpFrames = 1;
        }
        anim->hpFrom = state->hp;
        state->hp = hp;
        anim->hpTime = 0;
    }
}

void menuFightStatusSetActive(void) {
}

void menuFightStatusSetHP(s32 id, s16 hp) {
    GCuptr window = windowSearchID(id);
    if (window != 0) {
        windowGetAllocPtr((void*)window)->hp = hp;
    }
}

}

static void menuUpdateStatusTime(void);
static f32 menuStatusTime;
static f32 menuStatusOldTime;
static inline void mfsLayerLineWidth(GSgfxLayer* layer, u8 width, s32 texOffset) {
    (*(u8*)&layer->hw.lineWidth) = width;
    (*(u32*)&layer->hw.lineOffset) = texOffset;
    (*(u32*)&layer->dirty[0].geom) |= 4;
    (*(u32*)&layer->dirty[0].groups) |= 1;
    (*(u32*)&layer->dirty[1].geom) |= 4;
    (*(u32*)&layer->dirty[1].groups) |= 1;
}
static inline void GSprimLayerLineWidth(GSgfxLayer* layer, u8 width) {
    mfsLayerLineWidth(layer, width, 0);
}
static s32 menuFightDrawDarkPanel(tagWINDOW_WORK*, tagSPRITE_WORK*, Pokemon*, MENU_POKEMON_STATUS*);

extern "C" {
void menuFightDrawCheckDark(tagWINDOW_WORK*, tagSPRITE_WORK*);
void menuFightDrawParam(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite) {
    static f32 cFlash = 0.0f;
    MenuFightStatusState* state = windowGetAllocPtr(window);
    MenuFightStatusAnim* anim = windowGetFreeWork(window);
    u32 color;
    s16 flag = 0;
    u32 barColor;
    s32 hp;
    void* trainer;
#ifdef __MWERKS__
    void* ary[6];
#else
    void* ary[8];
#endif
    s32 count;
    u32 msg;
    GSgfxLayer* layer;
    s16 shown;
    s32 curI;
    s32 maxI;
    u8 c;
    s32 hit;
    s32 item;
    u32 t;
    u8 val;
    f32 sv;

    menuFightDrawCheckDark(window, sprite);
    if (winSpriteGetDisp(sprite) == 0) {
        return;
    }
    color = window->colorAlpha | 0xFFFFFF00;
    switch (sprite->id) {
    case 0xD5:
    case 0xD6:
    case 0xEF:
        if (state->sex == 2) {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xD7:
    case 0xD8:
    case 0xF0:
        if (state->sex == 2) {
            winSpriteSetDisp(sprite, 1);
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xD2:
    case 0xED:
        menuFaceDispFromID(window, sprite, state->faceID);
        break;
    case 0xF4:
        flag = 1;
    case 0xE8: {
        s32 floorStatus = fightFloorGetStatus(0, 0, 0x32, 0);
        if (floorStatus && flag) break;
        s16 hp;
        if (anim->hpFrames) {
            f32 value = (f32)anim->hpTime / anim->hpFrames * (state->hp - anim->hpFrom) + anim->hpFrom;
            hp = value;
            if (!hp && value > 0.0f) hp = 1;
        } else hp = state->hp;
        GSmsgPrint2(winSpriteGetLayerID(window, sprite), 32, 0, color, 0x42C2);
        msgctrlSetValue(0x5F, hp);
        s16 x = 24 - (s16)(GSmsgGetRect(0x4272) >> 16);
        GSmsgPrint2(winSpriteGetLayerID(window, sprite), x, 1, color, 0x4272);
        msgctrlSetValue(0x5F, state->maxHP);
        x = GSmsgGetRect(0x4272) >> 16;
        GSmsgPrint2(winSpriteGetLayerID(window, sprite), (s16)(sprite->width - x), 1, color, 0x4272);
        break;
    }
    case 0xEA:
    case 0xF7:
        winSpriteSetDisp(sprite, 1);
        if (state->hideFlag != 0) {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xE9:
    case 0xF5:
        if (state->hideFlag == 0) {
            if (menuCBBios_CurrentlyWorkingToolBattle() == 0 && state->sex != 0) {
                trainer = fightSideGetValidFightTrainerPtr(fightFloorGetValidFightSidePtr(fightFloorGetNowPtr(), 0), 0);
                fightFloorGetFightTrainerFightOutPokemonPtrAry(fightFloorGetNowPtr(), trainer, ary, 0, 0);
                if (window->id == 0x37) {
                    if (fightTrainerIsGcHero(trainer) == 0) {
                        fightFloorGetFightTrainerFightOutPokemonPtrAry(fightFloorGetNowPtr(), trainer, ary, 1, 0);
                        if (menuFightDrawDarkPanel(window, sprite, fightOutPokemonGetPokemonPtr(ary[0]), (MENU_POKEMON_STATUS*)state) != 0) {
                            break;
                        }
                    }
                } else if (window->id == 0x40) {
                    if (fightTrainerIsGcHero(trainer) == 0) {
                        count = fightFloorGetFightTrainerFightOutPokemonPtrAry(fightFloorGetNowPtr(), trainer, ary, 1, 0);
                        if (count == 1) {
                            if (menuFightDrawDarkPanel(window, sprite, fightOutPokemonGetPokemonPtr(ary[0]), (MENU_POKEMON_STATUS*)state) != 0) {
                                break;
                            }
                        } else {
                            if (menuFightDrawDarkPanel(window, sprite, fightOutPokemonGetPokemonPtr(ary[1]), (MENU_POKEMON_STATUS*)state) != 0) {
                                break;
                            }
                        }
                    }
                } else if (window->id == 0x38) {
                    fightFloorGetFightTrainerFightOutPokemonPtrAry(fightFloorGetNowPtr(), trainer, ary, 0, 0);
                    if (menuFightDrawDarkPanel(window, sprite, fightOutPokemonGetPokemonPtr(ary[0]), (MENU_POKEMON_STATUS*)state) != 0) {
                        break;
                    }
                } else if (window->id == 0x41) {
                    count = fightFloorGetFightTrainerFightOutPokemonPtrAry(fightFloorGetNowPtr(), trainer, ary, 0, 0);
                    if (count == 1) {
                        if (menuFightDrawDarkPanel(window, sprite, fightOutPokemonGetPokemonPtr(ary[0]), (MENU_POKEMON_STATUS*)state) != 0) {
                            break;
                        }
                    } else {
                        if (menuFightDrawDarkPanel(window, sprite, fightOutPokemonGetPokemonPtr(ary[1]), (MENU_POKEMON_STATUS*)state) != 0) {
                            break;
                        }
                    }
                }
            }
                msgctrlSetValue(0x5F, state->level);
            shown = GSmsgGetRect(0x4272) >> 16;
            GSmsgPrint2(winSpriteGetLayerID(window, sprite), (s16)(sprite->width - shown), 1, window->colorAlpha | 0xFFFFFF00, 0x4272);
        }
        break;
    case 0xE7:
    case 0xF3: {
        msgctrlSetValue(0x37, (GCuptr)state->unk0);
        GSmsgPrint2(winSpriteGetLayerID(window, sprite), 0, 1, color, 0x4279);
        s16 x = (GSmsgGetRect(0x4279) >> 16) + 4;
        int message;
        switch (state->kind) {
        case 0: message = 0x9C5; break;
        case 1: message = 0x9C6; break;
        case 2: default: message = 0; break;
        }
        if ((u32)message != 0) {
            msgctrlSetValue(0x37, (GCuptr)GSmsgGetGSchar(message));
            GSmsgPrint2(winSpriteGetLayerID(window, sprite), x, 0, color, 0x4278);
        }
        break;
    }
    case 0xEB:
    case 0xF8:
        windowDrawSprite2(0, 0, sprite->width, sprite->height, color, window, state->spriteID, 0, winSpriteGetLayerID(window, sprite));
        break;
    case 0xDA:
    case 0xF2: {
        s16 width;
        layer = GSgfxLayerFindByID(winSpriteGetLayerID(window, sprite));
        if (layer == 0) {
            break;
        }
        f32 hp;
        if (anim->hpFrames != 0) {
            hp = (f32)anim->hpTime / (f32)anim->hpFrames * (f32)(state->hp - anim->hpFrom) + (f32)anim->hpFrom;
        } else {
            hp = state->hp;
        }
        f32 maxHP = state->maxHP;
        if (anim->hpFrames != 0) {
            if (anim->hpFrom <= 0) {
                barColor = 0;
            } else if ((f32)anim->hpFrom <= 20.0f * maxHP / 100.0f) {
                barColor = 0x80000000;
            } else if ((f32)anim->hpFrom <= 50.0f * maxHP / 100.0f) {
                barColor = 0x64640000;
            } else {
                barColor = 0x00800000;
            }
            barColor |= window->colorAlpha;
            width = (maxHP - 1.0f + (f32)(anim->hpFrom * sprite->width)) / maxHP;
            (*(u32*)&layer->unk1998) = 0x98;
            layer->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 0, 0, 0));
            layer->beginSurface(4);
            statusVertexPosition(0, 0);
            MFS_FIFO.u32 = barColor;
            statusVertexPosition(width, 0);
            MFS_FIFO.u32 = barColor;
            statusVertexPosition(0, sprite->height);
            MFS_FIFO.u32 = barColor;
            statusVertexPosition(width, sprite->height);
            MFS_FIFO.u32 = barColor;
            layer->endSurface();
        }
        u16 texture;
        if (hp <= 0.0f) {
            texture = 0;
        } else if (hp <= 20.0f * maxHP / 100.0f) {
            texture = 0xA0;
        } else if (hp <= 50.0f * maxHP / 100.0f) {
            texture = 0x9F;
        } else {
            texture = 0x90;
        }
        width = (hp * (f32)sprite->width + (maxHP - 1.0f)) / maxHP;
        if (texture != 0) {
            windowDrawSprite2(0, 0, width, sprite->height, color, window, texture, 0, winSpriteGetLayerID(window, sprite));
        }
        break;
    }
    case 0xDC: {
        if (anim->expFrames != 0) {
            curI = (s32)((f32)anim->expTime / (f32)anim->expFrames * (f32)(state->exp - anim->expFrom) + (f32)anim->expFrom);
        } else {
            curI = state->exp;
        }
        maxI = state->maxExp;
        if (curI > maxI) {
            curI = maxI;
        }
        if (maxI > 0) {
            s16 width = (maxI - 1 + curI * sprite->width) / maxI;
            if (width != 0) {
                cFlash = 0.0f;
                windowDrawSprite2(0, 0, width, sprite->height, color, window, 0x92, 0, winSpriteGetLayerID(window, sprite));
            } else if (anim->expDone != 0) {
                windowDrawSprite2(0, 0, sprite->width, sprite->height, color, window, 0x92, 0, winSpriteGetLayerID(window, sprite));
                layer = GSgfxLayerFindByID(winSpriteGetLayerID(window, sprite));
                u8 flash = 255.0f - 254.0f * cFlash;
                (*(u32*)&layer->unk1998) = 0x80;
                GSprimLayerLineWidth(layer, 6);
                layer->setRenderStateAndSelect(GSgfxVFGetPredef(3));
                layer->beginSurface(4);
                statusVertexPosition(0, 0);
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                statusVertexPosition(sprite->width, 0);
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                statusVertexPosition(sprite->width, sprite->height);
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                statusVertexPosition(0, sprite->height);
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                MFS_FIFO.u8 = flash;
                layer->endSurface();
                cFlash += timeGetLastFrameSec();
                if (1.0 <= cFlash) {
                    cFlash = 1.0f;
                    anim->expDone = 0;
                }
            }
        }
        break;
    }
    case 0xE6: {
        f32 progress = state->expF / state->maxExpF;
        s16 width;
        if (progress < 0.2f) width = sprite->width * (progress / 0.2f);
        else width = sprite->width;
        if (width < 0) width = 0;
        windowDrawSprite2(0, 0, width, sprite->height, color, window, 0x91, 0, winSpriteGetLayerID(window, sprite));
        break;
    }
    case 0xE5: {
        f32 progress = state->expF / state->maxExpF;
        s16 width;
        if (progress < 0.4f) width = sprite->width * ((progress - 0.2f) / 0.2f);
        else width = sprite->width;
        if (width < 0) width = 0;
        windowDrawSprite2(0, 0, width, sprite->height, color, window, 0x91, 0, winSpriteGetLayerID(window, sprite));
        break;
    }
    case 0xE4: {
        f32 progress = state->expF / state->maxExpF;
        s16 width;
        if (progress < 0.6f) width = sprite->width * ((progress - 0.4f) / 0.2f);
        else width = sprite->width;
        if (width < 0) width = 0;
        windowDrawSprite2(0, 0, width, sprite->height, color, window, 0x91, 0, winSpriteGetLayerID(window, sprite));
        break;
    }
    case 0xE3: {
        f32 progress = state->expF / state->maxExpF;
        s16 width;
        if (progress < 0.8f) width = sprite->width * ((progress - 0.6f) / 0.2f);
        else width = sprite->width;
        if (width < 0) width = 0;
        windowDrawSprite2(0, 0, width, sprite->height, color, window, 0x91, 0, winSpriteGetLayerID(window, sprite));
        break;
    }
    case 0xE2: {
        f32 progress = state->expF / state->maxExpF;
        s16 width;
        if (progress < 1.0f) width = sprite->width * ((progress - 0.8f) / 0.2f);
        else width = sprite->width;
        if (width < 0) width = 0;
        windowDrawSprite2(0, 0, width, sprite->height, color, window, 0x91, 0, winSpriteGetLayerID(window, sprite));
        break;
    }
    case 0xF6:
        winSpriteSetDisp(sprite, 0);
        if (gamedataBiosGetFlag(0, 0xE, 0) != 0) {
            winSpriteSetDisp(sprite, 1);
        }
        break;
    case 0xD1:
        flag = 1;
    case 0xD0:
    case 0xEC: {
        hit = 0;
        winSpriteSetDisp(sprite, 0);
        if (menuCloseSync(0x5C, 0) != 0) {
            item = menuGetCursorItemID(0x5C);
            switch (window->id) {
            case 0x37:
                if (item == 0x138) {
                    hit = 1;
                }
                break;
            case 0x40:
                if (item == 0x139) {
                    hit = 1;
                }
                break;
            case 0x38:
                if (item == 0x13A) {
                    hit = 1;
                }
                break;
            case 0x41:
                if (item == 0x13B) {
                    hit = 1;
                }
                break;
            }
            t = GC_F2U32(100.0f * menuStatusTime) % 100;
            sprite->color = 0xFFFFFFFF;
            sv = sin(3.14f * (0.01f * (f32)t));
            val = (200.0f * sv);
            sprite->rgba[1] -= val;
            sprite->rgba[2] -= val;
            if (hit != 0) {
                if (flag != 0) {
                    s32 floorStatus = fightFloorGetStatus(0, 0, 0x32, 0);
        if (floorStatus) {
                        winSpriteSetDisp(sprite, 1);
                    }
                } else {
                    winSpriteSetDisp(sprite, 1);
                }
            }
        }
        break;
    }
    }
}
}

static inline void* _getMsgStr(u32 id) {
    return GSmsgGetGSchar(id);
}

#ifndef __MWERKS__
extern "C" {
u8 (*PortXD_ShadowLevelPlus)(Pokemon* pokemon) = 0;
}
#endif

static s32 menuFightDrawDarkPanel(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, Pokemon* pokemon, MENU_POKEMON_STATUS*) {
    s16 x;

#ifndef __MWERKS__
    if (pokemon != 0 && PortXD_ShadowLevelPlus != 0 && PortXD_ShadowLevelPlus(pokemon) == 0) {
        return 0;
    }
#endif
    if (pokemon != 0 && pokemon->isDarkPokemon()) {
        msgctrlSetValue(0x37, (GCuptr)_getMsgStr(0x4443));
        x = GSmsgGetRect(0x4278) >> 16;
        GSmsgPrint2(winSpriteGetLayerID(window, sprite), (s16)(sprite->width - x), 0, window->colorAlpha | 0xFFFFFF00, 0x4278);
        msgctrlSetValue(0x5F, deckGetDeckDarkPokemon(pokemon->getDarkPokemon()->getDarkPokemonID())->getPlayerLevel());
        x = sprite->width - x - (GSmsgGetRect(0x4272) >> 16);
        GSmsgPrint2(winSpriteGetLayerID(window, sprite), x, 1, window->colorAlpha | 0xFFFFFF00, 0x4272);
        return 1;
    }
    return 0;
}

extern "C" {

void menuFightDrawCheckDark(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite) {
    MenuFightStatusState* state = windowGetAllocPtr(window);
    s16 id = sprite->id;
    u8 dark = state->darkFlag;
    u8 disp = 1;

    switch (id) {
    case 0xD3:
    case 0xD4:
    case 0xDB:
    case 0xDC:
    case 0xEE:
        if (state->sex != 0) {
            disp = 0;
        } else {
            disp = 1;
        }
        break;
    case 0xD5:
    case 0xD6:
    case 0xDD:
    case 0xDE:
    case 0xDF:
    case 0xE0:
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE6:
    case 0xEF:
        if (state->sex != 0) {
            disp = 1;
        } else {
            disp = 0;
        }
        break;
    }
    switch (id) {
    case 0xD4:
    case 0xD6:
    case 0xDB:
    case 0xDC:
    case 0xDD:
    case 0xDE:
    case 0xDF:
    case 0xE0:
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE6:
        if (dark == 1) {
            disp = 0;
        }
        break;
    }
    winSpriteSetDisp(sprite, disp);
}

s32 menuFightStatusCtrl(tagWINDOW_WORK* window) {
    MenuFightStatusAnim* anim;
    MenuFightStatusState* state;
    u32 flag;

    anim = windowGetFreeWork(window);
    flag = 0;
    if (window->state == 0) {
        state = (MenuFightStatusState*)windowAllocMemory(window, 0x30);
        if (state != 0) {
            memcpy(state, window->source, 0x30);
            if (fightKind_CheckFightKind(0xD) != 0) {
                state->darkFlag = 1;
            }
            if (fightKind_CheckFightKind(0xE) != 0) {
                state->darkFlag = 1;
            }
            if (fightKind_CheckFightKind(0xF) != 0) {
                state->darkFlag = 1;
            }
            if (menuFightGetStatus() != 0) {
                menuFightSetSeq();
            }
        }
    } else if (window->state == 1) {
        if (menuFightGetStatus() != 0) {
            if (window->seq == menuSeqBiosGetPtr(0x1A5)) {
                flag = 1;
            }
            if (window->seq == menuSeqBiosGetPtr(0x1A9)) {
                flag = 1;
            }
            if (flag != 0) {
                menuFightSetStatus(0);
            }
        }
    }
    windowGetAllocPtr(window);
    if (anim->hpFrames != 0) {
        anim->hpTime += (s32)(60.0f * timeGetLastFrameSec());
        if (anim->hpTime > anim->hpFrames) {
            anim->hpFrames = 0;
        }
    }
    if (anim->expFrames != 0) {
        anim->expTime += (s32)(60.0f * timeGetLastFrameSec());
        if (anim->expTime > anim->expFrames) {
            anim->expFrames = 0;
            GSsndStopNow(0x24);
        }
    }
    menuUpdateStatusTime();
    return 0;
}

}

static void menuUpdateStatusTime(void) {
    f32 time = timeGetLastFrameSec();
    if (time != menuStatusOldTime) {
        menuStatusOldTime = time;
        menuStatusTime += time;
    }
}
