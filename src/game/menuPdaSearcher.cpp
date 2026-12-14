#pragma peephole off
#pragma pool_strings off
#include <dolphin/types.h>
#include <game/pcret.h>
#include <game/gcptr.h>
#include <game/worldMapData.h>
#include <dolphin/gx/GXVert.h>
#include <game/shared/menu_work.h>

struct GStexture;
struct GSgfxVF;
struct GSgfxLight;
struct GSmtx;
enum GSgfxCunitAlpha {};
enum GSgfxCunitSrc {};
enum GSgfxLightType {};
enum GSgfxDiffuseFunc {};
enum GSgfxTgenFunc {};
enum GSgfxTgenSrc {};

struct BlendState {
    u8 pad[0xbc];
};

struct MenuSpriteVal2 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 res;
};

#define U8_AT(o) (*(u8*)((u8*)this + (o)))
#define U32_AT(o) (*(u32*)((u8*)this + (o)))
#define U8_AT_L(l, o) (*(u8*)((u8*)(l) + (o)))
#define U32_AT_L(l, o) (*(u32*)((u8*)(l) + (o)))

enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <dolphin/mtx.h>
#include <game/gsgfxlayerinl.h>

struct GSgfxLayer : public GSgfxLayerInline {
public:
    void cunitChannelGen(u8 chan, GSgfxCunitAlpha alpha, GSgfxCunitSrc src0, GSgfxCunitSrc src1, u32 lights,
                         GSgfxLight** light, GSgfxLightType lightType, GSgfxDiffuseFunc diffuse);
    void tgenFunc(u8 index, GSgfxTgenFunc func, GSgfxTgenSrc src, GSmtx* mtx, bool normalize, GSmtx* post);
    void beginSurface(u16 count);
    void endSurface();
    void setRenderStateAndSelect(GSgfxVF* vf);

    inline void mark(u32 sum, u32 off, u32 bit)
    {
#ifdef __MWERKS__
        U32_AT(off) |= bit;
        U32_AT(0x16a8) |= sum;
        U32_AT(off + 0xb8) |= bit;
        U32_AT(0x1760) |= sum;
#else
        GSL_IN(this, u32, dirty[0], 0x16a8, off) |= bit;
        dirty[0].groups |= sum;
        GSL_IN(this, u32, dirty[1], 0x1760, off + 0xb8) |= bit;
        dirty[1].groups |= sum;
#endif
    }

};

extern "C" {
double sin(double);
double cos(double);
f32 timeGetLastFrameSec(void);
s32 winSpriteGetLayerID(tagWINDOW_WORK* w, tagSPRITE_WORK* sp);
GSgfxLayer* GSgfxLayerFindByID(GCsptr id);
void* menuSpriteBiosGetPtr(u32 id);
MenuSpriteVal2* menuSpriteBiosGetValPtr(void* sprite);
void* menuItemBiosGetPtr(s32 menuID, s32 index);
void* GSresGetResourceAllGroup(u32 id);
u16 GStextureGetXsize(void* tex);
u16 GStextureGetYsize(void* tex);
f32 GSlerpGetLinearInterpolationFloat(f32 a, f32 b, f32 t);
GSgfxVF* GSgfxVFGetPredef(s32 id);
void winSpriteSetDisp(tagSPRITE_WORK* sp, bool on);
void winSeqSetMenu(s32 menuID, u32 id);
u32 GSmsgGetRect(s32 msg);
void GSmsgPrintRect(s32, s32, s32, s32, s32, u32, u32);
u16 esabaGetPokemonID(s32 index);
s32 esabaGetEsaNum(s32 index);
s32 esabaGetDigestRate(PCARG(u16, u32) place);
u32 GSflagGet(u32 id);
s32 menuOpen(s32 menuID, s32);
void menuClose(s32 menuID);
void menuCloseSync(s32 menuID, s32);
struct SearcherKeyInfo {
    u8 pad0[4];
    u16 buttons;
};
SearcherKeyInfo* windowGetKeyInfo(void);
extern WorldMapData* worldmapXD_data;
extern u32* esabadata_number;
}

static void _animMojiCursor(tagWINDOW_WORK* w, tagSPRITE_WORK* sp, u16 id);
static void _animCursor(tagWINDOW_WORK* w, tagSPRITE_WORK* sp, u16 id);
static void _updateTimer(u16 id);
static void _esaPrintMsg(tagWINDOW_WORK* w, tagSPRITE_WORK* sp, u32 msg);
static void _esaNumSet(tagSPRITE_WORK* sp, u16 meter);
static u8 _getWorldMapFlag(u16 id);
static void _esaMonInit(void);
static void _menuClose(s32 id);
static f32 _gettLastTime(void);

extern "C" {
s32 _esaMeterIndex0[10] = {0x198, 0x199, 0x19A, 0x19B, 0x19C, 0x19D, 0x19E, 0x19F, 0x1A0, 0x1A1};
s32 _esaMeterIndex1[10] = {0x1A2, 0x1A3, 0x1A4, 0x1A7, 0x1A5, 0x1A6, 0x1A8, 0x1A9, 0x1AA, 0x1AB};
s32 _esaMeterIndex2[10] = {0x1AC, 0x1AD, 0x1AE, 0x1AF, 0x1B0, 0x1B1, 0x1B2, 0x1B3, 0x1B4, 0x1B5};
s32* _esaMeterIndex[3] = {_esaMeterIndex0, _esaMeterIndex1, _esaMeterIndex2};
}

static f32 _esaTimer[3];
static f32 _maxscale[2] = {0.5f, 1.5f};
static f32 _startangle;

static f32 _gettLastTime(void)
{
    return timeGetLastFrameSec();
}

static void _menuClose(s32 id)
{
    menuClose(id);
    menuCloseSync(id, 1);
}

extern "C" {
void menuPdaSearcher(void)
{
    menuOpen(0x77, 0);
    do {
    } while (menuOpen(0x6d, 1) >= 0);
    _menuClose(0x6d);
    _menuClose(0x77);
}
}

extern "C" {
void fn_80042BDC(tagWINDOW_WORK* w)
{
    if (w != 0) {
        if (windowGetKeyInfo()->buttons & 0x20) {
            w->done = 1;
            w->cancel = 1;
        }
    }
}
}

static void _esaMonInit(void)
{
    u32 i;
    for (i = 0; i < *esabadata_number; i++) {
        _esaTimer[i] = 0.0f;
    }
}

static u8 _getWorldMapFlag(u16 id)
{
    u16 ids[3] = {0xF, 0x10, 0x11};
    if (id > 2) {
        return 0;
    }
    return GSflagGet(*(u32*)((u8*)worldmapXD_data + ids[id] * 0x24 + 4)) != 0;
}

extern "C" {
s32 menuPdaSearcherCtrl(tagWINDOW_WORK* w)
{
    switch (w->state) {
    case 0:
        if (w->seqSet == 0) {
            winSeqSetMenu(w->menuID, 0x132);
            w->seqSet = 1;
            _esaMonInit();
        }
        break;
    case 3:
        if (w->seqSet == 0) {
            winSeqSetMenu(w->menuID, 0x136);
            w->seqSet = 1;
        }
        break;
    }
    return 0;
}
}

static void _esaNumSet(tagSPRITE_WORK* sp, u16 meter)
{
    s32* tbl = _esaMeterIndex[meter];
    s32 num = esabaGetEsaNum(meter);
    if (num == 0) {
        winSpriteSetDisp(sp, false);
    }
    s32 i;
    for (i = 0; i < 10; i++) {
        if (sp->id == tbl[i]) {
            break;
        }
    }
    if (num >= i + 1) {
        winSpriteSetDisp(sp, true);
    } else {
        winSpriteSetDisp(sp, false);
    }
}

static void _esaPrintMsg(tagWINDOW_WORK* w, tagSPRITE_WORK* sp, u32 msg)
{
    u32 col = w->alpha | 0xFFFFFF00;
    u32 rect = GSmsgGetRect(msg);
    GSmsgPrintRect(w->layer, (s16)((u32)(sp->w - (rect >> 16)) >> 1), 0, sp->w, sp->h, col, msg);
}

static void _updateTimer(u16 id)
{
    f32 rate = (f32)esabaGetDigestRate(id);
    f32 dt = _gettLastTime();
    f32 two = 2.0f * dt;
    _esaTimer[id] += 3.1415927f * two / (rate / 100.0f);
    if (_esaTimer[id] > 6.2831855f) {
        _esaTimer[id] -= 6.2831855f;
    }
}

static void _animCursor(tagWINDOW_WORK* w, tagSPRITE_WORK* sp, u16 id)
{
    f32 s;
    f32 c;
    f32 t;
    f32 v;
    f32 scale;
    f32 cx;
    f32 angle;
    f32 cy;
    f32 radius;
    u16 xs;
    u16 ys;
    s32 i;
    GSgfxLayer* layer;
    MenuSpriteVal2* val;
    void* tex;
    Vec tc[4];
    GSgfxVF* vf;
    u8 alpha;
    _updateTimer(id);

    t = _esaTimer[id] / 6.2831855f;
    v = 1.0f - t;
    v = 255.0f * v;
    if (v >= 255.0f) {
        v = 255.0f;
    }
    sp->alpha = w->alpha * (u8)v / 255;

    scale = GSlerpGetLinearInterpolationFloat(_maxscale[0], _maxscale[1], t);
    layer = GSgfxLayerFindByID(winSpriteGetLayerID(w, sp));
    val = menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0x2de));
    tex = GSresGetResourceAllGroup(val->res);
    xs = GStextureGetXsize(tex);
    ys = GStextureGetYsize(tex);

    angle = _startangle;
    radius = scale * (f32)(val->w / 2);
    menuItemBiosGetPtr(w->menuID, sp->id);

    cx = (f32)(val->w / 2);
    cy = (f32)(val->h / 2);
    tc[0].x = tc[3].x = (f32)val->x / (f32)xs;
    tc[1].x = tc[2].x = (f32)(val->x + val->w) / (f32)xs;
    tc[0].y = tc[1].y = (f32)val->y / (f32)ys;
    tc[2].y = tc[3].y = (f32)(val->y + val->h) / (f32)ys;

    layer->pixelMode(true, false, false);
    layer->zCompare(false, 7);
    layer->blendMode(1, 4, 5, true);
    layer->tgenUnitCount(1);
    layer->tgenFunc(0, (GSgfxTgenFunc)1, (GSgfxTgenSrc)4, 0, false, 0);
    layer->cunitChannelCount(1);
    layer->cunitChannelGen(0, (GSgfxCunitAlpha)2, (GSgfxCunitSrc)1, (GSgfxCunitSrc)1, 0, 0, (GSgfxLightType)2,
                           (GSgfxDiffuseFunc)0);
    layer->tunitStageCount(1);
    layer->tunitMapping(0, 0, 0, 0);
    layer->tunitColorOp(0, 0, 0, 0, true, 0);
    layer->tunitColorArg(0, 0xF, 0xF, 0xF, 8);
    layer->tunitAlphaOp(0, 0, 0, 0, true, 0);
    layer->tunitAlphaArg(0, 7, 5, 4, 7);
    layer->primitiveType(0x80);
    vf = GSgfxVFGetPredef(7);
    layer->primitiveType(0xA0);
    layer->setRenderStateAndSelect(vf);
    layer->texSelect(0, (GStexture*)tex);
    layer->beginSurface(4);

    for (i = 0; i < 4; i++) {
        s = (f32)sin(angle);
        c = (f32)cos(angle);

        GXWGFifo.u16 = (u16)(radius * s + cx);
        GXWGFifo.u16 = (u16)(radius * c + cy);
        alpha = sp->alpha;
        GXWGFifo.u8 = 255;
        GXWGFifo.u8 = 255;
        GXWGFifo.u8 = 255;
        GXWGFifo.u8 = alpha;
        GXWGFifo.f32 = tc[i].x;
        GXWGFifo.f32 = tc[i].y;
        angle += 1.5707964f;
    }
    layer->endSurface();
}

static void _animMojiCursor(tagWINDOW_WORK* w, tagSPRITE_WORK* sp, u16 id)
{
    f32 c = (f32)cos(_esaTimer[id]);
    f32 s = 1.0f + c;
    f32 v = 0.5f * s;
    v = 255.0f * v;
    if (v >= 255.0f) {
        v = 255.0f;
    }
    sp->alpha = (u8)(w->alpha * (u8)(s32)v / 255);
}

extern "C" {
s32 menuPdaSeatcherHook(tagWINDOW_WORK* w, tagSPRITE_WORK* sp)
{
    switch (sp->id) {
    case 0x1B7:
        if (_getWorldMapFlag(0)) {
            _esaPrintMsg(w, sp, 0x3c17);
        }
        break;
    case 0x1B8:
        if (_getWorldMapFlag(1)) {
            _esaPrintMsg(w, sp, 0x3c18);
        }
        break;
    case 0x1B9:
        if (_getWorldMapFlag(2)) {
            _esaPrintMsg(w, sp, 0x3c19);
        }
        break;
    case 0x1BA:
        if (_getWorldMapFlag(0)) {
            _esaPrintMsg(w, sp, 0x3c17);
        }
        break;
    case 0x1BB:
        if (_getWorldMapFlag(1)) {
            _esaPrintMsg(w, sp, 0x3c18);
        }
        break;
    case 0x1BC:
        if (_getWorldMapFlag(2)) {
            _esaPrintMsg(w, sp, 0x3c19);
        }
        break;
    case 0x1BD:
        if (_getWorldMapFlag(0)) {
            winSpriteSetDisp(sp, true);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1BE:
        if (_getWorldMapFlag(1)) {
            winSpriteSetDisp(sp, true);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1BF:
        if (_getWorldMapFlag(2)) {
            winSpriteSetDisp(sp, true);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1C0:
        if (_getWorldMapFlag(0) && esabaGetPokemonID(0) != 0) {
            winSpriteSetDisp(sp, true);
            _animCursor(w, sp, 0);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1C1:
        if (_getWorldMapFlag(1) && esabaGetPokemonID(1) != 0) {
            winSpriteSetDisp(sp, true);
            _animCursor(w, sp, 1);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1C2:
        if (_getWorldMapFlag(2) && esabaGetPokemonID(2) != 0) {
            winSpriteSetDisp(sp, true);
            _animCursor(w, sp, 2);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1C3:
        if (_getWorldMapFlag(0) && esabaGetPokemonID(0) != 0) {
            winSpriteSetDisp(sp, true);
            _animMojiCursor(w, sp, 0);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1C4:
        if (_getWorldMapFlag(1) && esabaGetPokemonID(1) != 0) {
            winSpriteSetDisp(sp, true);
            _animMojiCursor(w, sp, 1);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x1C5:
        if (_getWorldMapFlag(2) && esabaGetPokemonID(2) != 0) {
            winSpriteSetDisp(sp, true);
            _animMojiCursor(w, sp, 2);
        } else {
            winSpriteSetDisp(sp, false);
        }
        break;
    case 0x198: case 0x199: case 0x19A: case 0x19B: case 0x19C:
    case 0x19D: case 0x19E: case 0x19F: case 0x1A0: case 0x1A1:
        _esaNumSet(sp, 0);
        break;
    case 0x1A2: case 0x1A3: case 0x1A4: case 0x1A5: case 0x1A6:
    case 0x1A7: case 0x1A8: case 0x1A9: case 0x1AA: case 0x1AB:
        _esaNumSet(sp, 1);
        break;
    case 0x1AC: case 0x1AD: case 0x1AE: case 0x1AF: case 0x1B0:
    case 0x1B1: case 0x1B2: case 0x1B3: case 0x1B4: case 0x1B5:
        _esaNumSet(sp, 2);
        break;
    }
    return 0;
}
}
