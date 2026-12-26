#include <dolphin/types.h>
#include <game/pcret.h>
#include <game/pcabil.h>
#include <game/gcptr.h>
#include <game/ppcops.h>
#include "game/gcdata.h"

#pragma peephole off

struct CURSOR {
    s16 top;
    s16 pos;
};

struct MENU_MODEL;

struct tagWINDOW_WORK {
    u8 unk0;
    s8 state;
    s8 seqSet;
    u8 unk3;
    s32 seq;
    u8 unk8[0x4];
    void* slotC;
    void* slot10;
    void* slot14;
    u8 pad18[0x4];
    s32 layer;
    u8 unk20[0x4];
    void* slot24;
    void* slot28;
    void* slot2C;
    u8 pad30[0x38];
    struct MEMO_CONTENTS* contents;
    void* slot6C;
    void* slot70;
    void* slot74;
    void* slot78;
    void* slot7C;
    void* slot80;
    void* slot84;
    u8 pad88[0xB];
    u8 alpha;
    u8 unk94[0x10];
    u8 unkA4;
    u8 unkA5;
};

struct tagSPRITE_WORK {
    void* slot0;
    u8 pad4[0x2];
    s16 id;
    u8 unk8[0x4];
    void* slotC;
    u8 pad10[0xC];
    s32 layer;
    u8 unk20[0x28];
    void* slot48;
    void* slot4C;
    u8 pad50[0x14];
    u8 colorR;
    u8 colorG;
    u8 colorB;
};

struct MenuItem {
    u8 unk0[0xA];
    s16 width;
    s16 height;
};

struct WindowKeyInfo {
    u16 unk0;
    u16 unk2;
    u16 trigger;
    u16 unk6;
};

struct MEMO_CONTENTS {
    CURSOR* cursor;
};

class menuPdaMemoXD {
public:
    menuPdaMemoXD(CURSOR* cursor) { Init(cursor); }
    ~menuPdaMemoXD() { Release(); }
    void PokemonHeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents);
    void PokemonWeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents);
    void PokemonSyuzoku(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents);
    void PokemonAisyou(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents);
    void SetJoutaiSprite(tagWINDOW_WORK* window, unsigned short joutai);
    unsigned short GetAisyouIndex(unsigned short index);
    void PokemonTokuseiSetumei(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents,
                               unsigned short slot);
    void PokemonTokusei(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents, unsigned short slot);
    void PokemonType(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents, unsigned short slot);
    void PokemonName(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents);
    CURSOR* Main(CURSOR* cursor);
    void Button(tagWINDOW_WORK* window);
    void Ctrl(tagWINDOW_WORK* window);
    void Cursor(tagWINDOW_WORK* window);
    void SetModelAngle(short item);
    void OokisaCameraControl();
    void CameraControl();
    void Release();
    void LoadPokemon(CURSOR* cursor);
    void Init(CURSOR* cursor);
    s32 TaskOpen();
    void TaskClose(tagWINDOW_WORK* window, bool sync);
    bool TaskCloseCheck();
    void _menuClose(s32 menuID, bool sync);

    CURSOR* cursor;
    u8 unk4[4];
    s32 item;
    s32 prevItem;
    s32 menuID;
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    f32 zoom;
    u8 unk24[0xE8 - 0x24];
};

extern "C" {
#ifdef __MWERKS__
void* __nw__FUl(u32);
void __dl__FPv(void*);
void* __nwa__FUl(u32);
#else
#define __nw__FUl(n) (operator new(n))
#define __dl__FPv(p) (operator delete(p))
#define __nwa__FUl(n) (operator new[](n))
#endif
void __dla__FPv(void*);
double atan2(double, double);
void PSVECAdd(f32*, f32*, f32*);
u32 GSinputButtonsPressed(s32);
s8 GSinputGetRightStickXData(s32, s32);
s8 GSinputGetRightStickYData(s32, s32);
void GSmodelDestroyLinkedParticles(void* model);
u32 GSmsgGetCharLength(u16*);
u16* GSmsgGetGSchar(u32);
u32 GSmsgGetRect(u32);
void GSmsgPrint2(s32, s32, s32, u32, u32);
void GSmsgPrintRect(s32, s32, s32, s32, s32, u32, u32);
void GSmsgPrintRight(s32, s32, s32, s32, s32, u32, u32);
void GSsndPlayNow(u32);
u16 memoDataGetCount(PCARG(s32, void*));
void menuClose(s32);
void menuCloseSync(s32, bool);
MenuItem* menuItemBiosGetPtr(s32, s32);
f32* menuModelGetCameraRotation(MENU_MODEL*);
void* menuModelGetModelPtr(MENU_MODEL*);
void menuModelSetAngle(MENU_MODEL*, f32*);
void menuModelSetCameraRotation(MENU_MODEL*, f32*);
void menuModelSetZoom(MENU_MODEL*, f32);
#ifdef __MWERKS__
s32 menuOpenCustom(s32, ...);
#else
#include <game/pcmenuopen.h>
#endif
void* menuPdaGetRes(void);
void* menuPdaGetSubres(void);
void menuPdaMemoListDispPokemonModel(tagWINDOW_WORK*, tagSPRITE_WORK*, s32);
f32 menuPdaMemoListGetDefaultAngle(s16);
MENU_MODEL* menuPdaMemoListGetMenuModelWork(void);
void* menuPdaMemoListGetPokemonDataPointer(s32);
u16 menuPdaMemoListGetPokemonID(s32);
GCsptr menuPdaMemoListGetPokemonName(s32);
u8 menuPdaMemoListIsLoadHero(void);
u8 menuPdaMemoListIsTermModel(void);
void menuPdaMemoListLoadHero(bool);
void menuPdaMemoListLoadPokemon(s32);
void menuPdaMemoListSetHeroMotion(void);
void menuPdaMemoWave(s32);
void menuPdaMemoWaveHook(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite);
void menuPdaMemoWaveInit(void);
void menuPdaSetSubres(s32, s32);
void menuPlaySe(s32 menuID, s32);
void msgctrlSetValue(s32, GCuptr);
s32 pokecoloGetLanguage(void);
u16 pokemonDataBiosGetHeight(void*);
void* pokemonDataBiosGetPtr(u16);
PC_ABIL(u8) pokemonDataBiosGetTokuseiDataId(void*, u16);
u32 pokemonDataBiosGetTypeName(void*);
u16 pokemonDataBiosGetWeight(void*);
u8 pokemonDataBiosGetZokuseiDataId(void*, u16);
u32 pokemonTokuseiDataBiosGetDoc(void*);
u32 pokemonTokuseiDataBiosGetName(void*);
void* pokemonTokuseiDataBiosGetPtr(u16);
u8 winSeqCheckMove(s32);
void winSeqSetMenu(s32 menuID, s32);
s32 winSpriteGetLayerID(tagWINDOW_WORK*, tagSPRITE_WORK*);
void winSpriteSetDisp(tagSPRITE_WORK*, s32);
void windowDrawSprite(s32, s32, tagWINDOW_WORK*, u16, s32, s32);
s32 windowGetActiveID(void);
WindowKeyInfo* windowGetKeyInfo(void);
u16 zokuseiGetPokemonSpriteID(void*, u16);
u16 zokuseiGetWazaJoutaiAsDefenseZokuseiAry(u16, s16*, s32);
u16 zokuseiGetWazaJoutai_PokemonId(u16, u16);
}

static menuPdaMemoXD* pMemo;
static CURSOR _cursor;
static u8 _akagi;
static u16 heightBuf[12];

extern "C" {

void menuPdaMemoXDHeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite);
void menuPdaMemoXDWeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite);
s32 menuPdaMemoXDGetItem(void);

}

extern "C" void menuPdaMemoBackHook(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite);
extern "C" void menuPdaMemoXDHeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite);
extern "C" void menuPdaMemoXDWeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite);
extern "C" s32 menuPdaMemoXDGetItem(void);
extern "C" s32 menuPdaMemoXDHook(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite);
extern "C" CURSOR* menuPdaMemoXDMain(CURSOR* cursor);
extern "C" void menuPdaMemoXDButton(tagWINDOW_WORK* window);
extern "C" s32 menuPdaMemoXDCursor(tagWINDOW_WORK* window);
extern "C" s32 menuPdaMemoXDCtrl(tagWINDOW_WORK* window);

extern "C++" {
void menuPdaMemoXD::_menuClose(s32 menuID, bool sync) {
    menuClose(menuID);
    menuCloseSync(menuID, sync);
}
}

extern "C++" {
enum MemoPage {
    MEMO_PAGE_0,
    MEMO_PAGE_1,
    MEMO_PAGE_2,
    MEMO_PAGE_3
};

static inline u16 memoPageMenuID(MemoPage page) {
    u16 id = 0;
    switch (page) {
    case MEMO_PAGE_0:
        id = 0x7C;
        break;
    case MEMO_PAGE_1:
        id = 0x7D;
        break;
    case MEMO_PAGE_2:
        id = 0x7D;
        break;
    case MEMO_PAGE_3:
        id = 0x7E;
        break;
    }
    return id;
}

bool menuPdaMemoXD::TaskCloseCheck() {
    u16 id = memoPageMenuID((MemoPage)item);
    if (id == 0) {
        return true;
    }
    return winSeqCheckMove(id) == 0;
}
}

extern "C++" {
void menuPdaMemoXD::TaskClose(tagWINDOW_WORK* window, bool sync) {
    s32 cur = item;
    if (window != 0) {
        window->unkA4 = 1;
    }
    void* model = menuModelGetModelPtr(menuPdaMemoListGetMenuModelWork());
    if (model != 0) {
        GSmodelDestroyLinkedParticles(model);
    }
    switch (cur) {
    case 0:
        if (winSeqCheckMove(0x7C) == 0) {
            _menuClose(0x7C, sync);
        }
        break;
    case 1:
        if (winSeqCheckMove(0x7D) == 0) {
            _menuClose(0x7D, sync);
            menuPdaMemoWaveInit();
        }
        break;
    case 2:
        if (winSeqCheckMove(0x7D) == 0) {
            _menuClose(0x7D, sync);
        }
        break;
    case 3:
        if (winSeqCheckMove(0x7E) == 0) {
            _menuClose(0x7E, sync);
        }
        break;
    }
}
}

extern "C++" {
s32 menuPdaMemoXD::TaskOpen() {
    s32 result = -1;
    switch (item) {
    case 0:
        menuCloseSync(0x7C, 1);
        result = menuOpenCustom(0x7C, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    case 1:
        result = menuOpenCustom(0x7D, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    case 2:
        result = menuOpenCustom(0x7D, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    case 3:
        menuCloseSync(0x7E, 1);
        result = menuOpenCustom(0x7E, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    }
    return result;
}
}

extern "C++" {
void menuPdaMemoXD::Init(CURSOR* c) {
    prevItem = item;
    item = 0;
    prevItem = 0;
    menuID = 0x7C;
    cursor = &_cursor;
    angleZ = 0.0f;
    angleY = 0.0f;
    angleX = 0.0f;
    zoom = 0.75f;
    SetModelAngle(0);
    menuModelSetZoom(menuPdaMemoListGetMenuModelWork(), zoom);
}
}

extern "C++" {
void menuPdaMemoXD::LoadPokemon(CURSOR* c) {
    menuPdaMemoListLoadPokemon(c->pos + c->top);
}
}

extern "C++" {
void menuPdaMemoXD::Release() {
}
}

extern "C++" {
void menuPdaMemoXD::CameraControl() {
    f32 delta[3];
    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    s8 stickX = GSinputGetRightStickXData(1, 1);
    s8 stickY = GSinputGetRightStickYData(1, 1);
    atan2((f64)stickY, (f64)stickX);
    f32 dy = -3.1415927f * (f32)stickY / 128.0f;
    delta[0] = 0.016666668f * dy;
    delta[1] = 0.016666668f * (3.1415927f * (f32)stickX / 128.0f);
    PSVECAdd(&angleX, delta, &angleX);
    if (angleX >= 1.5707964f) {
        angleX = 1.5707964f - delta[0];
    }
    if (angleX <= -1.5707964f) {
        angleX = -1.5707964f - delta[0];
    }
    if ((GSinputButtonsPressed(1) & 0x20) != 0) {
        if (zoom <= 1.2f) {
            zoom += 0.016666668f;
        }
    } else if ((GSinputButtonsPressed(1) & 0x40) != 0) {
        if (zoom > 0.3f) {
            zoom -= 0.016666668f;
        }
    }
    menuModelSetAngle(menuPdaMemoListGetMenuModelWork(), &angleX);
    menuModelSetZoom(menuPdaMemoListGetMenuModelWork(), zoom);
}
}

extern "C++" {
void menuPdaMemoXD::OokisaCameraControl() {
    f32 delta[3];
    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    s8 stickX = GSinputGetRightStickXData(1, 1);
    s8 stickY = GSinputGetRightStickYData(1, 1);
    f32* rot = menuModelGetCameraRotation(menuPdaMemoListGetMenuModelWork());
    atan2((f64)stickY, (f64)stickX);
    f32 dy = -3.1415927f * (f32)stickY / 128.0f;
    delta[0] = 0.016666668f * dy;
    delta[1] = 0.016666668f * (3.1415927f * (f32)stickX / 128.0f);
    PSVECAdd(rot, delta, rot);
    if (rot[0] >= 0.7853982f) {
        rot[0] = 0.7853982f;
    }
    if (rot[0] <= -0.7853982f) {
        rot[0] = -0.7853982f;
    }
    menuModelSetCameraRotation(menuPdaMemoListGetMenuModelWork(), rot);
}
}

extern "C++" {
void menuPdaMemoXD::SetModelAngle(short item) {
    switch (item) {
    case 1:
        angleX = 0.0f;
        angleY = 0.0f;
        angleZ = 0.0f;
        break;
    case 2:
        angleX = 0.0f;
        angleY = 0.0f;
        angleZ = 0.0f;
        break;
    default: {
        f32 z = menuPdaMemoListGetDefaultAngle(2);
        f32 y = menuPdaMemoListGetDefaultAngle(1);
        angleX = menuPdaMemoListGetDefaultAngle(0);
        angleY = y;
        angleZ = z;
        break;
    }
    }
    if (item == 1) {
        zoom = 0.6f;
    } else {
        zoom = 1.0f;
    }
    menuModelSetAngle(menuPdaMemoListGetMenuModelWork(), &angleX);
    menuModelSetZoom(menuPdaMemoListGetMenuModelWork(), zoom);
    f32 rot[3];
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    menuModelSetCameraRotation(menuPdaMemoListGetMenuModelWork(), rot);
    if (item == 2) {
        menuPdaMemoListLoadHero(true);
        return;
    }
    menuPdaMemoListLoadHero(false);
}
}

extern "C++" {
void menuPdaMemoXD::Cursor(tagWINDOW_WORK* window) {
    s32 last;
    int prev;
    WindowKeyInfo* key = windowGetKeyInfo();
    CURSOR* c = window->contents->cursor;
    int count = memoDataGetCount(0);
    u16 repeat = key->unk6;
    int visible = 8;
    s16 newItem = item;
    if (menuPdaMemoListIsTermModel() != 1) {
        prev = c->pos;
        prev += c->top;
        if (count < 8) {
            visible = count;
        }
        s16 oldItem = item;
        if ((repeat & 1) != 0) {
            if (prev != 0) {
                GSsndPlayNow(0x450);
            }
            c->pos -= 1;
            if (newItem == 1 && c->pos + c->top >= 0) {
                SetModelAngle(1);
            }
            if (newItem == 2) {
                f32* rot = menuModelGetCameraRotation(menuPdaMemoListGetMenuModelWork());
                rot[0] = 0.0f;
                rot[1] = 0.0f;
                rot[2] = 0.0f;
            }
        } else if ((repeat & 2) != 0) {
            if (count - 1 != c->pos + c->top) {
                GSsndPlayNow(0x450);
            }
            c->pos += 1;
            if (newItem == 1 && count != c->pos + c->top) {
                SetModelAngle(1);
            }
            if (newItem == 2) {
                f32* rot = menuModelGetCameraRotation(menuPdaMemoListGetMenuModelWork());
                rot[0] = 0.0f;
                rot[1] = 0.0f;
                rot[2] = 0.0f;
            }
        } else if ((repeat & 4) != 0) {
            if (TaskCloseCheck() != 0) {
                if (newItem == 1) {
                    menuPdaMemoWaveInit();
                }
                if (newItem > 0) {
                    GSsndPlayNow(0x453);
                    TaskClose(window, false);
                    newItem -= 1;
                    prevItem = item;
                    item = newItem;
                }
                SetModelAngle(newItem);
            }
        } else if ((repeat & 8) != 0 && TaskCloseCheck() != 0) {
            if (newItem == 1) {
                menuPdaMemoWaveInit();
            }
            if (newItem < 3) {
                GSsndPlayNow(0x453);
                TaskClose(window, false);
                newItem += 1;
                prevItem = item;
                item = newItem;
            }
            SetModelAngle(newItem);
        }
        s32 cur = item;
        if ((s16)cur == 1) {
            CameraControl();
        } else if ((s16)cur == 2) {
            OokisaCameraControl();
        }
        s16 pos = c->pos;
        if (pos < 0) {
            c->top += pos;
            c->pos = 0;
            if (c->top < 0) {
                c->top = 0;
                c->pos = 0;
            }
        } else if (pos >= visible) {
            last = visible;
            last -= 1;
            c->top += pos - last;
            c->pos = last;
            if (c->top + c->pos >= count) {
                c->pos = last;
                c->top = count - visible;
            }
        }
        if (prev != c->pos + c->top) {
            LoadPokemon(c);
            menuPlaySe(window->seq, 1);
        }
        if (oldItem != item) {
            menuPlaySe(window->seq, 1);
        }
    }
}
}

extern "C++" {
void menuPdaMemoXD::Ctrl(tagWINDOW_WORK* window) {
    switch (window->state) {
    case 0:
        if (window->seqSet == 0) {
            winSeqSetMenu(window->seq, 0x132);
            window->seqSet = 1;
            menuPdaSetSubres(-1, 2);
        }
        break;
    case 2:
        if (item == 2 && menuPdaMemoListIsLoadHero() == 0) {
            menuPdaMemoListSetHeroMotion();
        }
        break;
    case 3:
        if (window->seqSet == 0) {
            winSeqSetMenu(window->seq, 0x136);
            window->seqSet = 1;
        }
        break;
    }
}
}

extern "C++" {
void menuPdaMemoXD::Button(tagWINDOW_WORK* window) {
    if (window != 0) {
        u16 trigger = windowGetKeyInfo()->trigger;
        menuPdaGetRes();
        menuPdaGetSubres();
        if (winSeqCheckMove((s32)window->seq) == 0) {
            if ((trigger & 0x10) != 0) {
                s32 item = this->item;
                if (item == 1) {
                    prevItem = item;
                    this->item = item;
                    window->unkA4 = 1;
                }
            }
            if ((trigger & 0x20) != 0) {
                window->unkA4 = 1;
                window->unkA5 = 1;
            }
        }
    }
}
}

extern "C++" {
CURSOR* menuPdaMemoXD::Main(CURSOR* cursor) {
    _cursor.pos = cursor->pos;
    _cursor.top = cursor->top;
    for (;;) {
        this->cursor = &_cursor;
        if (TaskOpen() == -1) {
            break;
        }
        s32 item = this->item;
        if (item == prevItem && item == 1) {
            menuPdaMemoWave(_cursor.pos + _cursor.top);
        }
    }
    TaskClose(0, true);
    menuPdaSetSubres(-1, 1);
    menuPdaMemoListLoadHero(false);
    return &_cursor;
}
}

extern "C++" {
void menuPdaMemoXD::PokemonName(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents) {
    CURSOR* c = contents->cursor;
    GCuptr name = menuPdaMemoListGetPokemonName(c->pos + c->top);
    if (name == 0) {
        name = (GCuptr)GSmsgGetGSchar(1);
    }
    msgctrlSetValue(0x37, name);
    GSmsgPrint2(window->layer, 0, 0, window->alpha | ~0xFF, 0x4275);
}
}

extern "C++" {
void menuPdaMemoXD::PokemonType(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents,
                                unsigned short slot) {
    CURSOR* c = contents->cursor;
    void* mon = pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(c->pos + c->top));
    if (slot == 0) {
        windowDrawSprite(0, 0, window, zokuseiGetPokemonSpriteID(mon, slot), 0, window->layer);
        return;
    }
    u16 first = zokuseiGetPokemonSpriteID(mon, 0);
    u16 second = zokuseiGetPokemonSpriteID(mon, slot);
    if (second != 0 && first != second) {
        windowDrawSprite(0, 0, window, second, 0, window->layer);
    }
}
}

extern "C++" {
void menuPdaMemoXD::PokemonTokusei(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents,
                                   unsigned short slot) {
    CURSOR* c = contents->cursor;
    void* mon = pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(c->pos + c->top));
    u32 first = pokemonDataBiosGetTokuseiDataId(mon, 0);
    u32 tokusei = pokemonDataBiosGetTokuseiDataId(mon, slot);
    if (slot == 0) {
        if (tokusei != 0) {
            void* data = pokemonTokuseiDataBiosGetPtr(tokusei);
            GCsptr tmp1 = (GCuptr)GSmsgGetGSchar(pokemonTokuseiDataBiosGetName(data));
            msgctrlSetValue(0x37, tmp1);
            GSmsgPrint2(window->layer, 0, 0, window->alpha | ~0xFF, 0x4278);
        }
    } else if (tokusei != 0 && tokusei != first) {
        void* data = pokemonTokuseiDataBiosGetPtr(tokusei);
        GCsptr tmp1 = (GCuptr)GSmsgGetGSchar(pokemonTokuseiDataBiosGetName(data));
        msgctrlSetValue(0x37, tmp1);
        GSmsgPrint2(window->layer, 0, 0, window->alpha | ~0xFF, 0x4278);
    }
}
}

static inline u32 copyWords(u16* dst, u16* src, s32 lastWord)
{
    s32 space;
    u32 n;

    space = 0;
    n = 0;
    while (true) {
        if (src[n] == 0x20 || src[n] == 0x3000) {
            if (space == lastWord) {
                break;
            }
            dst[n] = src[n];
            space++;
        } else if (src[n] == 0) {
            break;
        } else {
            dst[n] = src[n];
        }
        n++;
    }
    dst[n++] = 0;

    return n;
}

static inline void splitLines(u16* line1, u16* line2, u16* src, s32 words)
{
    s32 space;
    u32 len1;
    u32 len2;
    bool second;
    u32 length;
    u32 n;

    space = 0;
    len1 = 0;
    len2 = 0;
    second = false;
    length = GSmsgGetCharLength(src);
    n = 0;
    while (true) {
        if (src[n] != 0xFFFF) {
            if (src[n] == 0x20 || src[n] == 0x3000) {
                if (space == words - 1) {
                    second = true;
                } else if (second) {
                    line2[len2++] = src[n];
                } else {
                    line1[len1++] = src[n];
                }
                space++;
            } else if (src[n] == 0) {
                if (length <= n) {
                    break;
                }
            } else if (second) {
                line2[len2++] = src[n];
            } else {
                line1[len1++] = src[n];
            }
        }
        n++;
    }
    line1[len1] = 0;
    line2[len2] = 0;
}

extern "C++" {
void menuPdaMemoXD::PokemonTokuseiSetumei(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents,
                                          unsigned short slot) {
    void* mon = pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(contents->cursor->pos + contents->cursor->top));
    MenuItem* item = menuItemBiosGetPtr(0x7E, sprite->id);
    u16* text;
    u16 tid;
    u16 first;
    u32 len;
    u16* buf1;
    u16* buf2;
    s32 words;
    s32 best;
    bool wrap;
    u32 n;
    u32 size;

    GSmsgGetGSchar(0x3BBC);
    first = pokemonDataBiosGetTokuseiDataId(mon, 0);
    tid = pokemonDataBiosGetTokuseiDataId(mon, slot);
    if (slot != 0 && tid == first) {
        tid = 0;
    }
    if (tid != 0) {
        text = GSmsgGetGSchar(pokemonTokuseiDataBiosGetDoc(pokemonTokuseiDataBiosGetPtr(tid)));
        len = GSmsgGetCharLength(text);
        buf1 = new u16[len + 2];
        buf2 = new u16[len + 2];

        words = 0;
        best = 0;
        wrap = false;
        do {
            n = copyWords(buf1, text, words++);
            msgctrlSetValue(0x37, (GCuptr)buf1);
            size = GSmsgGetRect(0x4276);
            if ((size >> 16) <= item->width) {
                best = words;
            } else {
                wrap = true;
            }
        } while (n < len);

        if (wrap) {
            splitLines(buf1, buf2, text, best);
            msgctrlSetValue(0x37, (GCuptr)buf1);
            GSmsgPrint2(window->layer, 0, 0, window->alpha | 0xFFFFFF00, 0x4276);
            msgctrlSetValue(0x37, (GCuptr)buf2);
            GSmsgPrint2(window->layer, 0, 0x12, window->alpha | 0xFFFFFF00, 0x4276);
        } else {
            msgctrlSetValue(0x37, (GCuptr)text);
            GSmsgPrint2(window->layer, 0, 0, window->alpha | 0xFFFFFF00, 0x4276);
        }

        delete[] buf1;
        delete[] buf2;
    }
}
}

extern "C++" {
unsigned short menuPdaMemoXD::GetAisyouIndex(unsigned short index) {
    const u16 table[18] = { 0, 1, 3, 4, 2, 6, 5, 7, 8, 0xA, 0xB, 0xD, 0xC, 0xF, 0xE, 0x10, 0x11, 9 };
    int i = index;
    if (i > 0x12) {
        return 0;
    }
    return table[index];
}
}

extern "C++" {
void menuPdaMemoXD::SetJoutaiSprite(tagWINDOW_WORK* window, unsigned short joutai) {
    const u16 joutaiIDs[4] = { 0x43, 0x42, 0x3F, 0x41 };
    const u16 spriteIDs[4] = { 0x16A, 0x16B, 0x16C, 0x16D };
    for (u16 i = 0; i < 4; i++) {
        if (joutai == joutaiIDs[i]) {
            windowDrawSprite(0, 0, window, spriteIDs[i], 0, window->layer);
        }
    }
}
}

#ifndef __MWERKS__
extern "C" int PortXD_MemoAisyouRow(s32 spriteId, u16* type);
#endif
extern "C++" {
void menuPdaMemoXD::PokemonAisyou(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents) {
    const s32 spriteIDs[17] = { 0x144, 0x145, 0x146, 0x147, 0x148, 0x149, 0x14A, 0x14B, 0x14C,
                                       0x14D, 0x14E, 0x14F, 0x150, 0x151, 0x152, 0x153, 0x154 };
    s16 types[2];
    CURSOR* c = contents->cursor;
    s32 index = c->pos + c->top;
    void* data = menuPdaMemoListGetPokemonDataPointer(index);
    u16 i;
    u16 id = menuPdaMemoListGetPokemonID(index);
    i = 0;
    while (i < 0x11) {
        if (sprite->id == spriteIDs[i]) {
            break;
        }
        i++;
    }
    u16 defense = GetAisyouIndex(i);
#ifndef __MWERKS__
    {
        u16 portType;
        if (PortXD_MemoAisyouRow(sprite->id, &portType)) {
            defense = portType;
        }
    }
#endif
    types[0] = pokemonDataBiosGetZokuseiDataId(data, 0);
    s32 count = 1;
    u8 second = pokemonDataBiosGetZokuseiDataId(data, 1);
    types[1] = second;
    if (second != 0) {
        count = 2;
    }
    u16 joutai;
    if (_akagi != 0) {
        joutai = zokuseiGetWazaJoutai_PokemonId(defense, id);
    } else {
        joutai = zokuseiGetWazaJoutaiAsDefenseZokuseiAry(defense, types, count);
    }
    SetJoutaiSprite(window, joutai);
}
}

extern "C++" {
void menuPdaMemoXD::PokemonSyuzoku(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents) {
    CURSOR* c = contents->cursor;
    void* data = menuPdaMemoListGetPokemonDataPointer(c->pos + c->top);
    msgctrlSetValue(0x31, pokemonDataBiosGetTypeName(data));
    GSmsgPrint2(window->layer, 0, 0, window->alpha | ~0xFF, 0x3B9B);
}
}

#ifndef __MWERKS__
extern "C" int PortXD_TextIsJapanese(void);
#define PORT_TEXT_JP() PortXD_TextIsJapanese()
#else
#define PORT_TEXT_JP() 0
#endif

extern "C++" {
void menuPdaMemoXD::PokemonWeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents) {
    CURSOR* c = contents->cursor;
    void* data = menuPdaMemoListGetPokemonDataPointer(c->pos + c->top);
    MenuItem* item = menuItemBiosGetPtr(0x7C, sprite->id);
    s32 layer = winSpriteGetLayerID(window, sprite);
    u16 weight = pokemonDataBiosGetWeight(data);
    if (pokecoloGetLanguage() == 2 && !PORT_TEXT_JP()) {
        u32 pounds = GC_F2U32(2.2045856f * (f32)weight + 0.5f);
        msgctrlSetValue(0x34, pounds / 10);
        msgctrlSetValue(0x35, pounds % 10);
        GSmsgPrintRect(layer, 0, 0, item->width, item->height, window->alpha | ~0xFF, 0x3BA1);
        return;
    }
    msgctrlSetValue(0x34, weight / 10);
    msgctrlSetValue(0x35, weight % 10);
    GSmsgPrintRect(layer, 0, 0, item->width, item->height, window->alpha | ~0xFF, 0x3BA1);
}
}

extern "C++" {
void menuPdaMemoXD::PokemonHeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite, MEMO_CONTENTS* contents) {
    CURSOR* c = contents->cursor;
    void* data = menuPdaMemoListGetPokemonDataPointer(c->pos + c->top);
    MenuItem* item = menuItemBiosGetPtr(0x7C, sprite->id);
    s32 layer = winSpriteGetLayerID(window, sprite);
    u16 height = pokemonDataBiosGetHeight(data);
    u32 value;
    if (pokecoloGetLanguage() == 2 && !PORT_TEXT_JP()) {
        f32 inch = 39.37f * (height / 10.0f);
        u32 inches = GC_F2U32(0.5f + inch);
        s32 pos = 10;
        s32 digits = 3;
        value = (inches % 12) + (inches / 12) * 100;
        heightBuf[--pos] = 0;
        heightBuf[--pos] = 0x27;
        heightBuf[--pos] = 0x27;
        for (;;) {
            u32 digit = value % 10;
            value /= 10;
            if (digits <= 0) {
                if (digit == 0) {
                    break;
                }
            } else {
                digits--;
            }
            heightBuf[--pos] = digit + 0x30;
            if (digits == 1) {
                heightBuf[--pos] = 0x27;
            }
        }
        msgctrlSetValue(0x37, (GCuptr)&heightBuf[pos]);
        GSmsgPrintRight(layer, 0, 0, item->width, item->height, window->alpha | ~0xFF, 0x4276);
        return;
    }
    msgctrlSetValue(0x34, height / 10);
    msgctrlSetValue(0x35, height % 10);
    GSmsgPrintRect(layer, 0, 0, item->width, item->height, window->alpha | ~0xFF, 0x3BA2);
}
}

extern "C" {
s32 menuPdaMemoXDCtrl(tagWINDOW_WORK* window) {
    if (pMemo == 0) {
        return 0;
    }
    pMemo->Ctrl(window);
    return 0;
}
}

extern "C" {
s32 menuPdaMemoXDCursor(tagWINDOW_WORK* window) {
    if (pMemo == 0) {
        return 0;
    }
    pMemo->Cursor(window);
    return 0;
}
}

extern "C" {
void menuPdaMemoXDButton(tagWINDOW_WORK* window) {
    if (pMemo != 0) {
        pMemo->Button(window);
    }
}
}

extern "C" {
CURSOR* menuPdaMemoXDMain(CURSOR* cursor) {
    pMemo = (GC_NEW_NOTE(sizeof(menuPdaMemoXD), 232) new menuPdaMemoXD(cursor));
    pMemo->Main(cursor);
    delete pMemo;
    pMemo = 0;
    return &_cursor;
}
}

extern "C" {
s32 menuPdaMemoXDHook(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite) {
    if (pMemo == 0) {
        return 0;
    }
    MEMO_CONTENTS* contents = window->contents;
    switch (sprite->id) {
    case 0xFD:
        pMemo->PokemonType(window, sprite, contents, 0);
        break;
    case 0xFE:
        pMemo->PokemonType(window, sprite, contents, 1);
        break;
    case 0x103:
        pMemo->PokemonTokusei(window, sprite, contents, 0);
        break;
    case 0x102:
        pMemo->PokemonTokusei(window, sprite, contents, 1);
        break;
    case 0x105:
        pMemo->PokemonSyuzoku(window, sprite, contents);
        break;
    case 0x106:
        pMemo->PokemonName(window, sprite, contents);
        break;
    case 0x100:
        sprite->colorR = 0xD5;
        sprite->colorG = 0xAA;
        sprite->colorB = 0x33;
        pMemo->PokemonWeight(window, sprite, contents);
        break;
    case 0x101:
        sprite->colorR = 0xD5;
        sprite->colorG = 0xAA;
        sprite->colorB = 0x33;
        pMemo->PokemonHeight(window, sprite, contents);
        break;
    case 0x104:
        sprite->colorR = 0xD5;
        sprite->colorG = 0xAA;
        sprite->colorB = 0x33;
        break;
    case 0x10B:
        menuPdaMemoWaveHook(window, sprite);
        break;
    case 0x144:
    case 0x145:
    case 0x146:
    case 0x147:
    case 0x148:
    case 0x149:
    case 0x14A:
    case 0x14B:
    case 0x14C:
    case 0x14D:
    case 0x14E:
    case 0x14F:
    case 0x150:
    case 0x151:
    case 0x152:
    case 0x153:
    case 0x154:
        pMemo->PokemonAisyou(window, sprite, contents);
        break;
    case 0x15A:
        pMemo->PokemonTokuseiSetumei(window, sprite, contents, 0);
        break;
    case 0x15B:
        pMemo->PokemonTokusei(window, sprite, contents, 0);
        break;
    case 0x157:
        pMemo->PokemonTokuseiSetumei(window, sprite, contents, 1);
        break;
    case 0x158:
        pMemo->PokemonTokusei(window, sprite, contents, 1);
        break;
    case 0x15D:
        pMemo->PokemonSyuzoku(window, sprite, contents);
        break;
    case 0x15E:
        pMemo->PokemonName(window, sprite, contents);
        break;
    case 0x155:
        pMemo->PokemonType(window, sprite, contents, 0);
        break;
    case 0x156:
        pMemo->PokemonType(window, sprite, contents, 1);
        break;
    case 0x15C: {
        GCsptr name = (GCuptr)GSmsgGetGSchar(0x3B68);
        msgctrlSetValue(0x4D, name);
        GCsptr text = (GCuptr)GSmsgGetGSchar(0x3B69);
        msgctrlSetValue(0x37, text);
        GSmsgPrint2(window->layer, 0, 0, window->alpha | ~0xFF, 0x4278);
        break;
    }
    case 0x159: {
        void* mon = pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(contents->cursor->pos + contents->cursor->top));
        u16 first = pokemonDataBiosGetTokuseiDataId(mon, 0);
        u16 second = pokemonDataBiosGetTokuseiDataId(mon, 1);
        if (second == first) {
            second = 0;
        }
        if (second) {
            GCsptr name = (GCuptr)GSmsgGetGSchar(0x3B68);
            msgctrlSetValue(0x4D, name);
            GCsptr text = (GCuptr)GSmsgGetGSchar(0x3B6A);
            msgctrlSetValue(0x37, text);
            GSmsgPrint2(window->layer, 0, 0, window->alpha | ~0xFF, 0x4278);
        }
        break;
    }
    }
    return 0;
}
}

extern "C" {
s32 menuPdaMemoXDGetItem(void) {
    if (pMemo == 0) {
        return 0;
    }
    return pMemo->item;
}
}

extern "C" {
void menuPdaMemoXDWeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite) {
    if (pMemo != 0) {
        sprite->colorR = 0xD5;
        sprite->colorG = 0xAA;
        sprite->colorB = 0x33;
        pMemo->PokemonWeight(window, sprite, (MEMO_CONTENTS*)pMemo);
    }
}
}

extern "C" {
void menuPdaMemoXDHeight(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite) {
    if (pMemo != 0) {
        sprite->colorR = 0xD5;
        sprite->colorG = 0xAA;
        sprite->colorB = 0x33;
        pMemo->PokemonHeight(window, sprite, (MEMO_CONTENTS*)pMemo);
    }
}
}

extern "C" {
void menuPdaMemoBackHook(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite) {
    menuPdaGetRes();
    menuPdaGetSubres();
    switch (sprite->id) {
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
        if (menuPdaMemoXDGetItem() == 3) {
            winSpriteSetDisp(sprite, 1);
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xB1:
    case 0xB2:
    case 0xB3:
    case 0xB4:
        if (menuPdaMemoXDGetItem() == 0) {
            winSpriteSetDisp(sprite, 1);
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xAD:
    case 0xAE:
    case 0xAF:
    case 0xB0:
        if (menuPdaMemoXDGetItem() == 1 || menuPdaMemoXDGetItem() == 2) {
            winSpriteSetDisp(sprite, 1);
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xBC:
    case 0xBD:
    case 0xBE:
    case 0xBF:
    case 0xC0:
    case 0xC1:
    case 0xC2:
    case 0xC3:
        if (menuPdaMemoXDGetItem() == 1) {
            winSpriteSetDisp(sprite, 1);
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xC4:
        if (menuPdaMemoXDGetItem() == 0) {
            winSpriteSetDisp(sprite, 1);
            msgctrlSetValue(0x34, memoDataGetCount(0));
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0xBA:
        if (menuPdaMemoXDGetItem() == 1) {
            menuPdaMemoListDispPokemonModel(window, sprite, 2);
        }
        break;
    case 0x1C7:
        if (menuPdaMemoXDGetItem() == 2) {
            menuPdaMemoListDispPokemonModel(window, sprite, 3);
        }
        break;
    case 0xB9:
        if (menuPdaMemoXDGetItem() == 3) {
            menuPdaMemoListDispPokemonModel(window, sprite, 0);
        }
        break;
    case 0xBB:
        if (menuPdaMemoXDGetItem() == 0) {
            menuPdaMemoListDispPokemonModel(window, sprite, 1);
        }
        break;
    case 0x16A:
        if (menuPdaMemoXDGetItem() == 2) {
            winSpriteSetDisp(sprite, 1);
            menuPdaMemoXDWeight(window, sprite);
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    case 0x16B:
        if (menuPdaMemoXDGetItem() == 2) {
            winSpriteSetDisp(sprite, 1);
            menuPdaMemoXDHeight(window, sprite);
        } else {
            winSpriteSetDisp(sprite, 0);
        }
        break;
    }
}
}
