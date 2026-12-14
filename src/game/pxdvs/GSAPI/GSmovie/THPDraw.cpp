#pragma pool_strings off
#include <dolphin/types.h>
#include <game/pcret.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXStruct.h>
#define THP_MAX(a, b) ((a) > (b) ? (a) : (b))
#define THP_MIN(a, b) ((a) < (b) ? (a) : (b))
#ifdef __MWERKS__
#define GXFifoNV (*(PPCWGPipe*)GXFIFO_ADDR)
#else
#define GXFifoNV GXWGFifo
#endif

struct GStexture {
    u16 width;
    u16 height;
    u8 bitsPerPixel;
    u8 mipLevels;
    u8 inUse;
    u8 dirty;
    s32 format;
    u32 tlutFormat;
    u32 wrapS;
    u32 wrapT;
    s32 minFilter;
    s32 magFilter;
    u32 mipFilter;
    void* memHandle;
    void* mipData[8];
    void* tlutData;
    u32 totalSize;
    u16 refCount;
    u16 pad52;
    GXTexObj texObj;
    GXTlutObj tlutObj;
#ifndef __MWERKS__
    void* pcDisc;
#endif
};

struct GSmtx;
struct GSgfxVF;
enum GSgfxTgenFunc {};
enum GSgfxTgenSrc {};
enum GSgfxTunitKReg {};

enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <game/gsgfxlayerinl.h>

struct GSgfxLayer : public GSgfxLayerInline {
public:
    void beginSurface(u16 count);
    void endSurface();
    u16 tokenMark();
    void tgenFunc(u8 idx, GSgfxTgenFunc func, GSgfxTgenSrc src, GSmtx* m, bool norm, GSmtx* post);
    void tunitKRegSel(u8 stage, GSgfxTunitKReg reg);

};

extern "C" {
void GSgfxVideoGetEFBSize(u16* w, u16* h);
void GSmtx44Ortho(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
s32 GStextureCreateFromMemory(GStexture*, u16, PCARG(u16, u32), void*, s32, void*, PCARG(u8, u32));
GSgfxVF* GSgfxVFGetPredef(s32 id);
void* memcpy(void* dst, const void* src, u32 n);
extern u8 mtxIdent[0x30];
}

GSgfxLayer* thpLayer;

struct THPMatrixEntry {
    u32 flags;
    f32 mtx[3][4];
};
struct THPMatrixStack {
    THPMatrixEntry* base;
    THPMatrixEntry* top;

    void identity()
    {
        memcpy(top->mtx, mtxIdent, 0x30);
        top->flags |= 1;
    }
};

#define W(o) (*(u32*)((u8*)thpLayer + (o)))
#define B(o) (*(u8*)((u8*)thpLayer + (o)))
#define H(o) (*(s16*)((u8*)thpLayer + (o)))
#define LW(l, o) (*(u32*)((u8*)(l) + (o)))
#define LB(l, o) (*(u8*)((u8*)(l) + (o)))
#define LH(l, o) (*(s16*)((u8*)(l) + (o)))
#define LF(l, o) (*(f32*)((u8*)(l) + (o)))
#define F(o) (*(f32*)((u8*)thpLayer + (o)))

static inline s16 clampS10(s16 v) {
    if (v < -0x400) {
        v = -0x400;
    }
    if (v > 0x3ff) {
        v = 0x3ff;
    }
    return v;
}

struct TevColorS10 {
    s16 r, g, b, a;
};
struct TevKColor {
    u8 r, g, b, a;
};

static inline void bindTexture(int slot, GStexture* t) {
    GSgfxLayer* l = thpLayer;
    if ((GStexture*)l->dirty[0].tex[slot] != t || (GStexture*)l->dirty[1].tex[slot] != t || t->dirty != 0) {
        l->dirty[0].tex[slot] = (GSgfxTex*)t;
        l->dirty[0].texMask |= 1 << slot;
        l->dirty[1].tex[slot] = (GSgfxTex*)t;
        l->dirty[1].texMask |= 1 << slot;
    }
}

extern "C" {

u16 THPGXYuv2RgbDraw(u8* yData, u8* uData, u8* vData, s16 x, s16 y, u16 texW, u16 texH, s16 polyW, s16 polyH) {
    GStexture texY;
    GStexture texU;
    GStexture texV;
    GStextureCreateFromMemory(&texY, (u16)texW, (u16)texH, yData, 0x42, 0, 0);
    bindTexture(0, &texY);
    GStextureCreateFromMemory(&texU, (u16)((s16)texW >> 1), (u16)((s16)texH >> 1), uData, 0x42, 0, 0);
    bindTexture(1, &texU);
    GStextureCreateFromMemory(&texV, (u16)((s16)texW >> 1), (u16)((s16)texH >> 1), vData, 0x42, 0, 0);
    bindTexture(2, &texV);
    (*(GSgfxVF**)&thpLayer->curVF) = GSgfxVFGetPredef(8);
    (*(u32*)&thpLayer->unk1998) = 0x80;
    thpLayer->beginSurface(4);
    GXFifoNV.s16 = x;
    GXFifoNV.s16 = y;
    GXFifoNV.u8 = 0;
    GXFifoNV.u8 = 0;
    GXFifoNV.s16 = x + polyW;
    GXFifoNV.s16 = y;
    GXFifoNV.u8 = 1;
    GXFifoNV.u8 = 0;
    GXFifoNV.s16 = x + polyW;
    GXFifoNV.s16 = y + polyH;
    GXFifoNV.u8 = 1;
    GXFifoNV.u8 = 1;
    GXFifoNV.s16 = x;
    GXFifoNV.s16 = y + polyH;
    GXFifoNV.u8 = 0;
    GXFifoNV.u8 = 1;
    thpLayer->endSurface();
    return thpLayer->tokenMark();
}

void THPGXYuv2RgbSetup(void) {
    u16 width, height;
    f32 projection[4][4];
    GSgfxVideoGetEFBSize(&width, &height);
    GSgfxLayer* layer = thpLayer;
    GSmtx44Ortho((f32*)projection, 0.0f, (s32)height, 0.0f, (s32)width, 0.0f, -30000.0f);
    layer->orthographicProjection(projection);
    (*(THPMatrixStack**)&layer->matrixStack)->identity();
    layer->projectionDepthRange(0.0f, 30000.0f);
    thpLayer->scissor();
    thpLayer->pixelMode(true, false, false);
    thpLayer->zCompare(true, 7);
    thpLayer->blendMode(0, 1, 1, true);
    thpLayer->cunitChannelCount(0);
    thpLayer->tgenUnitCount(2);
    thpLayer->tgenFunc(0, (GSgfxTgenFunc)1, (GSgfxTgenSrc)4, 0, false, 0);
    thpLayer->tgenFunc(1, (GSgfxTgenFunc)1, (GSgfxTgenSrc)4, 0, false, 0);
    thpLayer->flags |= 0x10000000;
    thpLayer->tunitStageCount(4);

    thpLayer->tunitMapping(0, 1, 1, 0xFF);
    thpLayer->tunitColorArg(0, 0xF, 8, 0xE, 2);
    thpLayer->tunitColorOp(0, 0, 0, 0, false, 0);
    thpLayer->tunitAlphaArg(0, 7, 4, 6, 1);
    thpLayer->tunitAlphaOp(0, 1, 0, 0, false, 0);
    thpLayer->tunitKRegSel(0, (GSgfxTunitKReg)0);
    thpLayer->tunitSwapMode(0, 0, 0);

    thpLayer->tunitMapping(1, 1, 2, 0xFF);
    thpLayer->tunitColorArg(1, 0xF, 8, 0xE, 0);
    thpLayer->tunitColorOp(1, 0, 0, 1, false, 0);
    thpLayer->tunitAlphaArg(1, 7, 4, 6, 0);
    thpLayer->tunitAlphaOp(1, 1, 0, 0, false, 0);
    thpLayer->tunitKRegSel(1, (GSgfxTunitKReg)1);
    thpLayer->tunitSwapMode(1, 0, 0);

    thpLayer->tunitMapping(2, 0, 0, 0xFF);
    thpLayer->tunitColorArg(2, 0xF, 8, 0xC, 0);
    thpLayer->tunitColorOp(2, 0, 0, 0, true, 0);
    thpLayer->tunitAlphaArg(2, 4, 7, 7, 0);
    thpLayer->tunitAlphaOp(2, 0, 0, 0, true, 0);
    thpLayer->tunitSwapMode(2, 0, 0);

    thpLayer->tunitMapping(3, 0xFF, 0xFF, 0xFF);
    thpLayer->tunitColorArg(3, 1, 0, 0xE, 0xF);
    thpLayer->tunitColorOp(3, 0, 0, 0, true, 0);
    thpLayer->tunitAlphaArg(3, 7, 7, 7, 7);
    thpLayer->tunitAlphaOp(3, 0, 0, 0, true, 0);
    thpLayer->tunitSwapMode(3, 0, 0);
    thpLayer->tunitKColorSel(3, 0xE);

    GSgfxColAs16 bias = { -90, 0, -114, 135 };
    thpLayer->tunitReg(1, bias);
    GSgfxLayerColor uCoefficient = { 0x00, 0x00, 0xE2, 0x58 };
    thpLayer->tunitKColor(0, uCoefficient);
    GSgfxLayerColor vCoefficient = { 0xB3, 0x00, 0x00, 0xB6 };
    thpLayer->tunitKColor(1, vCoefficient);
    GSgfxLayerColor scale = { 0xFF, 0x00, 0xFF, 0x80 };
    thpLayer->tunitKColor(2, scale);
    thpLayer->tunitSwapSel(0, 0, 1, 2, 3);
}

void THPGXRestore(void) {
}

void THPGXSetRenderLayer(GSgfxLayer* layer) {
    thpLayer = layer;
}

}
