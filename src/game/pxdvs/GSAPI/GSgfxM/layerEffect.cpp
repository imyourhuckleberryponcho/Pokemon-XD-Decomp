#include <dolphin/types.h>
#ifdef __MWERKS__
typedef union {
    u8 u8;
    u16 u16;
    s16 s16;
    u32 u32;
    f32 f32;
} PPCWGPipe;
volatile PPCWGPipe GXWGFifo : 0xCC008000;
#endif
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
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

#ifndef M2C_MACROS_H
#define M2C_MACROS_H
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(u32)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_STRUCT_COPY(dst, src, size) (*(dst) = *(src))
#define M2C_CARRY 0
#define MULT_HI(a, b) ((s32)(((s64)(s32)(a) * (s64)(s32)(b)) >> 32))
#define MULTU_HI(a, b) ((u32)(((u64)(u32)(a) * (u64)(u32)(b)) >> 32))
#endif
enum GSgfxIndTexMtxID { GSgfxIndTexMtxID_draft_dummy };
struct GSgfxLayer;
enum GSgfxLayerPass { GSgfxLayerPass_draft_dummy };
enum GSgfxTgenFunc { GSgfxTgenFunc_draft_dummy };
enum GSgfxTgenSrc { GSgfxTgenSrc_draft_dummy };
struct GSgfxVF;
struct GSmtx;
struct GStexture;
typedef f32 Mtx44[4][4];

enum GSgfxLayerID { GSgfxLayerID_draft_dummy };
enum GSgfxLayerType { GSgfxLayerType_draft_dummy };
#include <game/gsgfxlayer.h>
#include <game/gsgfxlayerinl.h>
#ifndef __MWERKS__
#include <stdint.h>
struct GSgfxLayerEffectTexView {
    u16 width, height;
    u8 bitsPerPixel, mipLevels, inUse, dirty;
    s32 format;
    u32 tlutFormat, wrapS, wrapT;
    s32 minFilter, magFilter;
    u32 mipFilter;
    void* memHandle;
    void* mipData[8];
};
struct GSgfxLayerEffectMstackView {
    u8* base;
    u8* top;
};
#define TEX_F(t, T, off, member) (*(T)&((GSgfxLayerEffectTexView*)(t))->member)
#define TEX_MIP0(t) ((s32)(uintptr_t)((GSgfxLayerEffectTexView*)(t))->mipData[0])
#define MSTACK_TOP(m) (((GSgfxLayerEffectMstackView*)(m))->top)
#define LAYER_TEXCOPY(l) ((l)->texCopy)
#define LAYER_TEXCOPY_VAL(t) ((GStexture*)(t))
#else
#define TEX_F(t, T, off, member) M2C_FIELD(t, T, off)
#define TEX_MIP0(t) M2C_FIELD(t, s32 *, 0x28)
#define MSTACK_TOP(m) M2C_FIELD(m, u8 **, 4)
#define LAYER_TEXCOPY(l) ((u32) LAYER_F(l, u32 *, 0x19A4, texCopy))
#define LAYER_TEXCOPY_VAL(t) ((u32)(t))
#endif

extern "C++" {
struct GSgfxLayer : public GSgfxLayerInline {
    void FlushState();
    void tunitIndTexMtx(GSgfxIndTexMtxID, float(*)[3], signed char);
    void EffectScreenClear(bool, bool, bool);
    void PrepareFBCopy();
    void PrepareDistortion();
    void EffectTextureCopy(GStexture*, bool, unsigned char*, bool, bool, bool);
#ifdef __MWERKS__
    s32 beginSurface(unsigned short);
#else
    void beginSurface(unsigned short p0);
#endif
    void tgenFunc(unsigned char id, GSgfxTgenFunc func, GSgfxTgenSrc src, GSmtx* mtx, bool normalize, GSmtx* postMtx);
    void EffectDistortion();
#ifdef __MWERKS__
    s32 endSurface();
#else
    void endSurface();
#endif
    void setRenderStateAndSelect(GSgfxVF*);
    void textureCopy(GSgfxLayerPass, GStexture*, bool, unsigned char*, bool, bool, bool);
#ifndef __MWERKS__
    static GStexture* fbTexPtr;
    static u16 fbTexRefCount;
    static GStexture* distTexPtr;
    static u16 distTexRefCount;
#endif
};
struct GSgfxVF {
    u8 _draft[1];
};
struct GSmtx {
    u8 _draft[1];
};
struct GStexture {
    u8 _draft[1];
};

extern "C" {
GSgfxVF* GSgfxVFGetPredef(s32 id);
s32 GSgfxVideoGetClearColor(s32*);
void GSgfxVideoGetEFBSize(u16* w, u16* h);
s32 GSgfxVideoSetClearColor(s32*);
s32 GSgfx_GCWriteCopyFilter(u8, void*, s32, s32*);
s32 GSgfx_GCWriteCopyTex(s16*, s32);
void GSmtx44Ortho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
s32 GStextureGetGXformat(GStexture* tex, u8 alpha);
void* memcpy(void* dst, const void* src, size_t n);
struct XdBlob30 { u8 data[0x30]; };
extern XdBlob30 mtxIdent;
#ifdef __MWERKS__
extern s32 jtbl_1978;
#else
static const s32 jtbl_1978 = 0;
#endif
}
extern "C++" {
struct GSgfxVideoState* GSgfxVideoGetRenderMode();
#ifdef __MWERKS__
s32 GSgfxVideoResetViewport(bool);
#else
void GSgfxVideoResetViewport(bool b);
#endif
}
static s32 _layerTexCopyDefaultFilter = 0x08080A0C;
#ifdef __MWERKS__
extern "C" {
GStexture* fbTexPtr__10GSgfxLayer;
}
GStexture* distTexPtr__10GSgfxLayer;
extern "C" {
u16 fbTexRefCount__10GSgfxLayer;
}
u16 distTexRefCount__10GSgfxLayer;
#else
GStexture* GSgfxLayer::fbTexPtr;
GStexture* GSgfxLayer::distTexPtr;
u16 GSgfxLayer::fbTexRefCount;
u16 GSgfxLayer::distTexRefCount;
#define fbTexPtr__10GSgfxLayer GSgfxLayer::fbTexPtr
#define distTexPtr__10GSgfxLayer GSgfxLayer::distTexPtr
#define fbTexRefCount__10GSgfxLayer GSgfxLayer::fbTexRefCount
#define distTexRefCount__10GSgfxLayer GSgfxLayer::distTexRefCount
#endif

void GSgfxLayer::textureCopy(GSgfxLayerPass p0, GStexture* p1, bool p2, unsigned char* p3, bool p4, bool p5, bool p6) {
    if ((s32) LAYER_F(this, s32 *, 0x1994, curPass) != p0) {
        LAYER_F(this, s32 *, 0x1994, curPass) = p0;
        LAYER_F(this, u8 **, 0x1990, curFifo) = LAYER_CUR_PASS(this);
    }
    ((GSgfxLayer*)(this))->EffectTextureCopy((GStexture*)(p1), p2, (unsigned char*)(p3), p4, p5, p6);
}
}

struct GSgfxCopyTexDesc {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u16 dstW;
    s32 format;
    s32 mode;
    u8 mipmap;
    u8 clear;
};

static inline void layerSetColorMask(GSgfxLayer* layer, bool r, bool g, bool b) {
    if (r == 1) {
        LAYER_F(layer, u8 *, 0x1656, hw.colorUpdate) = 1;
    } else {
        LAYER_F(layer, u8 *, 0x1656, hw.colorUpdate) = 0;
    }
    if (g == 1) {
        LAYER_F(layer, u8 *, 0x1657, hw.alphaUpdate) = 1;
    } else {
        LAYER_F(layer, u8 *, 0x1657, hw.alphaUpdate) = 0;
    }
    if (b == 1) {
        LAYER_F(layer, u8 *, 0x1658, hw.zUpdate) = 1;
    } else {
        LAYER_F(layer, u8 *, 0x1658, hw.zUpdate) = 0;
    }
    LAYER_F(layer, u32 *, 0x170C, dirty[0].pe) |= 4;
    LAYER_F(layer, u32 *, 0x16A8, dirty[0].groups) |= 0x40;
    LAYER_F(layer, u32 *, 0x17C4, dirty[1].pe) |= 4;
    LAYER_F(layer, u32 *, 0x1760, dirty[1].groups) |= 0x40;
}

static inline void layerLoadIdentity(GSgfxLayer* layer) {
    u8* mtx = LAYER_F(layer, u8 **, 0x19A0, matrixStack);
    memcpy(MSTACK_TOP(mtx) + 4, &mtxIdent, 0x30U);
    *(u32*)MSTACK_TOP(mtx) |= 1;
}

static inline void layerSetTexture(GSgfxLayer* layer, s32 slot, GStexture* tex) {
    if (LAYER_FI(layer, GStexture **, 0x1740, slot * 4, dirty[0].tex[slot]) != tex || LAYER_FI(layer, GStexture **, 0x17F8, slot * 4, dirty[1].tex[slot]) != tex ||
        TEX_F(tex, u8 *, 7, dirty) != 0) {
        LAYER_FI(layer, GStexture **, 0x1740, slot * 4, dirty[0].tex[slot]) = tex;
        LAYER_F(layer, u32 *, 0x173C, dirty[0].texMask) |= 1 << slot;
        LAYER_FI(layer, GStexture **, 0x17F8, slot * 4, dirty[1].tex[slot]) = tex;
        LAYER_F(layer, u32 *, 0x17F4, dirty[1].texMask) |= 1 << slot;
    }
}

static inline void layerSetZMode(GSgfxLayer* layer, bool enable, s32 func) {
    if (enable == 1) {
        LAYER_F(layer, u8 *, 0x165C, hw.zEnable) = 1;
    } else {
        LAYER_F(layer, u8 *, 0x165C, hw.zEnable) = 0;
    }
    LAYER_F(layer, s32 *, 0x1660, hw.zFunc) = func;
    LAYER_F(layer, u32 *, 0x170C, dirty[0].pe) |= 8;
    LAYER_F(layer, u32 *, 0x16A8, dirty[0].groups) |= 0x40;
    LAYER_F(layer, u32 *, 0x17C4, dirty[1].pe) |= 8;
    LAYER_F(layer, u32 *, 0x1760, dirty[1].groups) |= 0x40;
}

extern "C++" {
void GSgfxLayer::EffectTextureCopy(GStexture* tex, bool filter, unsigned char* coeffs, bool r, bool g, bool b) {
    u16 w;
    u16 h;
    GSgfxCopyTexDesc desc;
    u8* rm;
    bool mask;
    bool oldR;
    bool oldG;
    bool oldB;
    bool oldZ;
    s32 oldFunc;

    switch (TEX_F(tex, s32 *, 8, format)) {
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x90:
    case 0xA0:
    case 0xA1:
    case 0xA2:
    case 0xA3:
        break;
    default:
        return;
    }
    rm = (u8*)GSgfxVideoGetRenderMode();
    GSgfxVideoGetEFBSize(&w, &h);
    w = TEX_F(tex, u16 *, 0, width) < w ? TEX_F(tex, u16 *, 0, width) : w;
    h = TEX_F(tex, u16 *, 2, height) < h ? TEX_F(tex, u16 *, 2, height) : h;
    mask = r || g || b;
    if (mask == true) {
        oldR = LAYER_F(this, u8 *, 0x1656, hw.colorUpdate);
        oldG = LAYER_F(this, u8 *, 0x1657, hw.alphaUpdate);
        oldB = LAYER_F(this, u8 *, 0x1658, hw.zUpdate);
        oldZ = LAYER_F(this, u8 *, 0x165C, hw.zEnable);
        oldFunc = LAYER_F(this, s32 *, 0x1660, hw.zFunc);
        layerSetColorMask(this, r, g, b);
        layerSetZMode(this, true, 7);
    }
    FlushState();
    if (filter) {
        if (coeffs == NULL) {
            GSgfx_GCWriteCopyFilter(rm[0x19], rm + 0x1A, 1, &_layerTexCopyDefaultFilter);
        } else {
            GSgfx_GCWriteCopyFilter(rm[0x19], rm + 0x1A, 1, (s32*)coeffs);
        }
    } else {
        GSgfx_GCWriteCopyFilter(rm[0x19], rm + 0x1A, 0, NULL);
    }
    desc.x = 0;
    desc.y = 0;
    desc.w = w;
    desc.h = h;
    desc.dstW = w;
    desc.format = GStextureGetGXformat(tex, 0);
    desc.mode = 3;
    desc.mipmap = 0;
    desc.clear = mask;
    GSgfx_GCWriteCopyTex((s16*)&desc, TEX_MIP0(tex));
    if (mask == true) {
        layerSetColorMask(this, oldR, oldG, oldB);
        layerSetZMode(this, oldZ, oldFunc);
    }
    LAYER_F(this, u32 *, 0x4, flags) |= 0x30000000;
}
}

extern "C++" {
void GSgfxLayer::EffectScreenClear(bool p0, bool p1, bool p2) {
    Mtx44 m;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 z;

    if ((p0 != 0) || (p1 != 0) || (p2 != 0)) {
        if (p0 == 1) {
            LAYER_F(this, s8 *, 0x1656, hw.colorUpdate) = 1;
        } else {
            LAYER_F(this, s8 *, 0x1656, hw.colorUpdate) = 0;
        }
        if (p1 == 1) {
            LAYER_F(this, s8 *, 0x1657, hw.alphaUpdate) = 1;
        } else {
            LAYER_F(this, s8 *, 0x1657, hw.alphaUpdate) = 0;
        }
        if (p2 == 1) {
            LAYER_F(this, s8 *, 0x1658, hw.zUpdate) = 1;
        } else {
            LAYER_F(this, s8 *, 0x1658, hw.zUpdate) = 0;
        }
        LAYER_F(this, s32 *, 0x170C, dirty[0].pe) = (s32) (LAYER_F(this, s32 *, 0x170C, dirty[0].pe) | 4);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 0x40);
        LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) = (s32) (LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) | 4);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 0x40);
        GSmtx44Ortho(m, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -30000.0f);
        LAYER_F(this, s32 *, 0xD54, hw.projType) = 1;
        LAYER_F(this, f32 *, 0xD58, hw.proj[0]) = m[0][0];
        LAYER_F(this, f32 *, 0xD5C, hw.proj[1]) = m[0][3];
        LAYER_F(this, f32 *, 0xD60, hw.proj[2]) = m[1][1];
        LAYER_F(this, f32 *, 0xD64, hw.proj[3]) = m[1][3];
        LAYER_F(this, f32 *, 0xD68, hw.proj[4]) = m[2][2];
        LAYER_F(this, f32 *, 0xD6C, hw.proj[5]) = m[2][3];
        layerLoadIdentity(this);
        LAYER_F(this, f32 *, 0x1684, hw.fogNear) = 0.0f;
        LAYER_F(this, f32 *, 0x1688, hw.fogFar) = 30000.0f;
        if ((u8) LAYER_F(this, u8 *, 0x16A7, hw.fogEnable) != 0) {
            if ((u8) LAYER_F(this, u8 *, 0x16A6, hw.fogRangeEnable) != 0) {
                LAYER_F(this, s32 *, 0x170C, dirty[0].pe) = (s32) (LAYER_F(this, s32 *, 0x170C, dirty[0].pe) | 0x100);
                LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) = (s32) (LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) | 0x100);
            }
            LAYER_F(this, s32 *, 0x170C, dirty[0].pe) = (s32) (LAYER_F(this, s32 *, 0x170C, dirty[0].pe) | 0x40);
            LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 0x40);
            LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) = (s32) (LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) | 0x40);
            LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 0x40);
        }
        LAYER_F(this, s32 *, 0x16AC, dirty[0].geom) = (s32) (LAYER_F(this, s32 *, 0x16AC, dirty[0].geom) | 0x20);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 1);
        LAYER_F(this, s32 *, 0x1764, dirty[1].geom) = (s32) (LAYER_F(this, s32 *, 0x1764, dirty[1].geom) | 0x20);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 1);
        LAYER_F(this, s32 *, 0x1644, hw.blend[0]) = 0;
        LAYER_F(this, s32 *, 0x1648, hw.blend[1]) = 1;
        LAYER_F(this, s32 *, 0x164C, hw.blend[2]) = 1;
        LAYER_F(this, s32 *, 0x1650, hw.blend[3]) = 5;
        LAYER_F(this, s32 *, 0x170C, dirty[0].pe) = (s32) (LAYER_F(this, s32 *, 0x170C, dirty[0].pe) | 1);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 0x40);
        LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) = (s32) (LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) | 1);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 0x40);
        LAYER_F(this, s8 *, 0x165C, hw.zEnable) = 0;
        LAYER_F(this, s32 *, 0x1660, hw.zFunc) = 3;
        LAYER_F(this, s32 *, 0x170C, dirty[0].pe) = (s32) (LAYER_F(this, s32 *, 0x170C, dirty[0].pe) | 8);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 0x40);
        LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) = (s32) (LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) | 8);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 0x40);
        LAYER_F(this, s32 *, 0x1664, hw.alphaComp0) = 7;
        LAYER_F(this, s8 *, 0x1670, hw.alphaRef0) = 0;
        LAYER_F(this, s32 *, 0x1668, hw.alphaCmpOp) = 0;
        LAYER_F(this, s32 *, 0x166C, hw.alphaComp1) = 7;
        LAYER_F(this, s8 *, 0x1671, hw.alphaRef1) = 0;
        LAYER_F(this, s8 *, 0x1672, hw.zCompLoc) = 1;
        LAYER_F(this, s32 *, 0x170C, dirty[0].pe) = (s32) (LAYER_F(this, s32 *, 0x170C, dirty[0].pe) | 0x10);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 0x40);
        LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) = (s32) (LAYER_F(this, s32 *, 0x17C4, dirty[1].pe) | 0x10);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 0x40);
        LAYER_F(this, s32 *, 0xD8C, hw.cullMode) = 0;
        LAYER_F(this, s32 *, 0x16B8, dirty[0].raster) = (s32) (LAYER_F(this, s32 *, 0x16B8, dirty[0].raster) | 2);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 2);
        LAYER_F(this, s32 *, 0x1770, dirty[1].raster) = (s32) (LAYER_F(this, s32 *, 0x1770, dirty[1].raster) | 2);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 2);
        LAYER_F(this, s32 *, 0xD90, hw.clipMode) = 1;
        LAYER_F(this, s32 *, 0x16B8, dirty[0].raster) = (s32) (LAYER_F(this, s32 *, 0x16B8, dirty[0].raster) | 4);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 2);
        LAYER_F(this, s32 *, 0x1770, dirty[1].raster) = (s32) (LAYER_F(this, s32 *, 0x1770, dirty[1].raster) | 4);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 2);
        ((GSgfxLayer*)(this))->setRenderStateAndSelect((GSgfxVF*)(GSgfxVFGetPredef(0)));
        primitiveType(0x98);
        left = 0.0f;
        top = 0.0f;
        right = 640.0f;
        bottom = 480.0f;
        z = 29999.0f;
        ((GSgfxLayer*)(this))->beginSurface(4U);
        GXPosition3f32(left, top, z);
        GXColor4u8(0, 0, 0, 0);
        GXPosition3f32(right, top, z);
        GXColor4u8(0, 0, 0, 0);
        GXPosition3f32(left, bottom, z);
        GXColor4u8(0, 0, 0, 0);
        GXPosition3f32(right, bottom, z);
        GXColor4u8(0, 0, 0, 0);
        ((GSgfxLayer*)(this))->endSurface();
    }
}
}

extern "C++" {
void GSgfxLayer::EffectDistortion() {
    s32 sp8;
    Mtx44 m;

    if (hw.fogEnable) {
        fog(false);
    }
    SetRenderPass(1);
    ((GSgfxLayer*)(this))->EffectTextureCopy((GStexture*)(distTexPtr__10GSgfxLayer), 1U, (unsigned char*)(NULL), 0U, 0U, 0U);
    GSgfxVideoResetViewport(1U);
    tunitSwapSel(0, 0, 1, 2, 3);
    cullMode(2);
    blendMode(0, 1, 1, false);
    pixelMode(true, false, false);
    zCompare(false, 3);
    alphaCompare(false, 7, 0, 0, 7, 0);
    clipMode(0);
    tgenUnitCount(1);
    tgenFunc(0, (GSgfxTgenFunc)1, (GSgfxTgenSrc)4, NULL, false, NULL);
    tunitStageCount(1);
    tunitIndStageCount(1);
    cunitChannelCount(0);
    indTexOrder(0, 0, 1);
    indTexCoordScale(0, 0, 0);
    ((GSgfxLayer*)(this))->tunitIndTexMtx((GSgfxIndTexMtxID)(1), (float(*)[3])&LAYER_F(this, f32 *, 0x19BC, distParams[0]), LAYER_F(this, s8 *, 0x19B8, distFlag));
    tunitIndWarp(0, 0, 0, 0, 1);
    tunitMapping(0, 0, 0, 0xFF);
    tunitColorOp(0, 0, 0, 0, false, 0);
    tunitAlphaOp(0, 0, 0, 0, false, 0);
    tunitColorArg(0, 0xF, 0xF, 0xF, 8);
    tunitAlphaArg(0, 7, 7, 7, 7);
    layerSetTexture(this, 0, fbTexPtr__10GSgfxLayer);
    layerSetTexture(this, 1, distTexPtr__10GSgfxLayer);
    LAYER_F(this, GSgfxVF **, 0x199C, curVF) = GSgfxVFGetPredef(8);
    GSmtx44Ortho(m, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -30000.0f);
    orthographicProjection(m);
    layerLoadIdentity(this);
    projectionDepthRange(0.0f, 30000.0f);
    primitiveType(0x98);
    ((GSgfxLayer*)(this))->beginSurface(4U);
    GXWGFifo.s16 = 0;
    GXWGFifo.s16 = 0;
    GXWGFifo.u8 = 0;
    GXWGFifo.u8 = 0;
    GXWGFifo.s16 = 640;
    GXWGFifo.s16 = 0;
    GXWGFifo.u8 = 1;
    GXWGFifo.u8 = 0;
    GXWGFifo.s16 = 0;
    GXWGFifo.s16 = 480;
    GXWGFifo.u8 = 0;
    GXWGFifo.u8 = 1;
    GXWGFifo.s16 = 640;
    GXWGFifo.s16 = 480;
    GXWGFifo.u8 = 1;
    GXWGFifo.u8 = 1;
    ((GSgfxLayer*)(this))->endSurface();
    LAYER_F(this, s8 *, 0x14B0, hw.nIndStages) = 0;
    LAYER_F(this, s32 *, 0x16EC, dirty[0].indStage) = (s32) (LAYER_F(this, s32 *, 0x16EC, dirty[0].indStage) | 1);
    LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 0x80);
    LAYER_F(this, s32 *, 0x17A4, dirty[1].indStage) = (s32) (LAYER_F(this, s32 *, 0x17A4, dirty[1].indStage) | 1);
    LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 0x80);
    LAYER_F(this, s32 *, 0x1420, hw.ind[0].type) = 0;
    LAYER_F(this, s32 *, 0x16E8, dirty[0].ind) = (s32) (LAYER_F(this, s32 *, 0x16E8, dirty[0].ind) | 1);
    LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 8);
    LAYER_F(this, s32 *, 0x17A0, dirty[1].ind) = (s32) (LAYER_F(this, s32 *, 0x17A0, dirty[1].ind) | 1);
    LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 8);
    ((GSgfxLayer*)(this))->FlushState();
    sp8 = LAYER_F(this, s32 *, 0x19B4, pad19b4);
    GSgfxVideoSetClearColor(&sp8);
    GSgfxVideoResetViewport(0U);
}
}
extern "C++" {
void GSgfxLayer::PrepareDistortion() {
    volatile s32 sp10;
    s32 spC;
    s32 sp8;

    sp10 = jtbl_1978;
    if (!(LAYER_F(this, s32 *, 0x4, flags) & 0x200) || (LAYER_TEXCOPY(this) != LAYER_TEXCOPY_VAL(fbTexPtr__10GSgfxLayer))) {
        if ((s32) LAYER_F(this, s32 *, 0x1994, curPass) != 1) {
            LAYER_F(this, s32 *, 0x1994, curPass) = 1;
            LAYER_F(this, u8 **, 0x1990, curFifo) = LAYER_CUR_PASS(this);
        }
        LAYER_F(this, s32 *, 0x1604, hw.swapTab[0][0]) = 2;
        LAYER_F(this, s32 *, 0x1608, hw.swapTab[0][1]) = 2;
        LAYER_F(this, s32 *, 0x160C, hw.swapTab[0][2]) = 2;
        LAYER_F(this, s32 *, 0x1610, hw.swapTab[0][3]) = 3;
        LAYER_F(this, s32 *, 0x1708, dirty[0].swapTab) = (s32) (LAYER_F(this, s32 *, 0x1708, dirty[0].swapTab) | 1);
        LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) = (s32) (LAYER_F(this, s32 *, 0x16A8, dirty[0].groups) | 0x20);
        LAYER_F(this, s32 *, 0x17C0, dirty[1].swapTab) = (s32) (LAYER_F(this, s32 *, 0x17C0, dirty[1].swapTab) | 1);
        LAYER_F(this, s32 *, 0x1760, dirty[1].groups) = (s32) (LAYER_F(this, s32 *, 0x1760, dirty[1].groups) | 0x20);
        spC = LAYER_F(this, s32 *, 0x19B4, pad19b4);
        GSgfxVideoGetClearColor(&spC);
        sp8 = sp10;
        GSgfxVideoSetClearColor(&sp8);
        ((GSgfxLayer*)(this))->EffectTextureCopy((GStexture*)(fbTexPtr__10GSgfxLayer), 0U, (unsigned char*)(NULL), 1U, 1U, 0U);
    }
}
}

extern "C++" {
void GSgfxLayer::PrepareFBCopy() {
    if (!(LAYER_F(this, s32 *, 0x4, flags) & 0x200) || (LAYER_TEXCOPY(this) != LAYER_TEXCOPY_VAL(fbTexPtr__10GSgfxLayer))) {
        if ((s32) LAYER_F(this, s32 *, 0x1994, curPass) != 1) {
            LAYER_F(this, s32 *, 0x1994, curPass) = 1;
            LAYER_F(this, u8 **, 0x1990, curFifo) = LAYER_CUR_PASS(this);
        }
        ((GSgfxLayer*)(this))->EffectTextureCopy((GStexture*)(fbTexPtr__10GSgfxLayer), 0U, (unsigned char*)(NULL), 0U, 0U, 0U);
    }
}
}
