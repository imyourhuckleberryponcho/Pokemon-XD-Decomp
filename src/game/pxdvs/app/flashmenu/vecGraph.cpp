#ifndef __MWERKS__
#include <game/psq.h>
#endif
#include <dolphin/types.h>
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

#pragma pool_strings off
#pragma peephole off

extern "C" {
double sin(double);
double cos(double);
double acos(double);
extern u32 __float_nan[];
}

static inline int vgFPClassify(f32 x) {
    switch ((*(s32*)&x) & 0x7f800000) {
    case 0x7f800000:
        if ((*(s32*)&x) & 0x007fffff) return 1;
        else return 2;
    case 0:
        if ((*(s32*)&x) & 0x007fffff) return 5;
        else return 3;
    }
    return 4;
}

static inline f32 vgSqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return *(f32*)__float_nan;
    } else if (vgFPClassify(x) == 1) {
        return *(f32*)__float_nan;
    } else {
        return x;
    }
}
static inline f32 vgAcosf(f32 x) { return (f32)acos(x); }

extern "C" {
void* memset(void*, int, u32);
void* memcpy(void*, const void*, u32);
int printf(const char*, ...);
}

struct GSvec2 {
    f32 x, y;
};

static inline f32 __OSs16tof32(register const s16* arg) {
    register f32 ret;
#ifdef __MWERKS__
    asm { psq_l ret, 0(arg), 1, 5 }
#else
    ret = PSQ_LOAD(arg, 0, 5);
#endif
    return ret;
}

static inline f32 __OSu8tof32(register const u8* arg) {
    register f32 ret;
#ifdef __MWERKS__
    asm { psq_l ret, 0(arg), 1, 2 }
#else
    ret = PSQ_LOAD(arg, 0, 2);
#endif
    return ret;
}

static inline f32 OSs16tof32(s16 v) {
    return __OSs16tof32(&v);
}

static inline void OSs16tof32Out(s16* in, f32* out) {
    *out = __OSs16tof32(in);
}

static inline void __OSf32tos16(register f32 arg, volatile register s16* out) {
#ifdef __MWERKS__
    asm { psq_st arg, 0(out), 1, 5 }
#else
    PSQ_STORE(out, 0, arg, 5);
#endif
}

static inline s16 OSf32tos16(f32 in) {
    s32 out;
    __OSf32tos16(in, (s16*)&out);
    return *(s16*)&out;
}
struct GStexture;
struct GSgfxLayer;

struct FLASHMATRIXF {
    f32 a, b, c, d, tx, ty;
};
#include <game/gcdata.h>
#include <game/gcptr.h>
struct FLASHMATRIX {
    gc_bes32 a, b, c, d, tx, ty;
};
struct FLASHCXFORM {
    gc_bes16 ra, rb, ga, gb, ba, bb, aa, ab;
};

struct _SHAPERECORD;
struct _FILLSTYLEARRAY {
    gc_be32 count;
    gc_ptr32(u8) list;
};
struct _LINESTYLEARRAY {
    gc_be32 count;
    gc_ptr32(u8) list;
};

struct SHAPEDATA {
    u8 flags;
    u8 pad01[3];
    gc_bes32 x;
    gc_bes32 y;
    u8 line;
    u8 fill;
    u8 lineWidth;
    u8 pad0F[5];
    gc_be32 newStyles;
};

struct _SHAPERECORD {
    u8 type;
    u8 pad1[3];
    gc_ptr32(void) data;
    gc_ptr32(_SHAPERECORD) next;
};
#ifdef __MWERKS__
typedef s32 vg_s32;
#define VG_VOLATILE volatile
#define VG_STYLES(sd) ((u8*)(sd)->newStyles)
#else
typedef gc_bes32 vg_s32;
#define VG_VOLATILE
#define VG_STYLES(sd) PC_PTR(u8*, (sd)->newStyles)
#endif

struct VEC_RECT {
    s16 x0, y0, x1, y1;
    s16 dx2, dy2, dx, dy;
};

struct VGGradRecord {
    u8 ratio;
    u32 color;
};
struct VGGradient {
    u8 recordCount;
    VGGradRecord records[8];
};
struct VGColor {
    u8 r, g, b, a;
};
struct VGFillStyle {
    u8 flags;
    gc_bes32 color;
    FLASHMATRIX gradientMatrix;
    VGGradient gradient;
    gc_be32 bitmapID;
    FLASHMATRIX bitmapMatrix;
};

struct VEC_GRAPH_DATA {
    s32 on[2];
    s32 idx[2];
    s32 width[2];
    s16 box[8];
    s32 color;
    GCsptr cxform;
    s32 color2;
    u32 numStyles;
    VGFillStyle* styles;
    s32 f3C;
    VGGradient* grad;
    s32 gx;
    s32 gy;
    f32 gf[6];
    u32 palette[0x100];
    s16 cross[0x100][8];
};

struct LPOINT {
    s8 n;
    u8 pad;
    s16 x[33];
    VEC_GRAPH_DATA d;
};

extern "C" {
struct GSgfxLayer* GSgfxLayerFindByID(GCsint id);
int GSgfxLayerGetActive();
void GSprimDraw2DLineListC(void* verts, u32 count, void* colors);
struct SDCol4 {
    u8 c[4];
};
struct SDAdd4 {
    s16 v[4];
};
void GSprimDraw2DTexQuad4V(GSvec2* pos, GSvec2* uv, GStexture* tex, SDCol4 col);
#ifdef __MWERKS__
void GSprimDraw2DTexQuad4VCA(GSvec2* pos, GSvec2* uv, GStexture* tex, SDCol4 col, SDAdd4 add);
#define VG_ADD4(a) (a)
#else
void GSprimDraw2DTexQuad4VCA(GSvec2* pos, GSvec2* uv, GStexture* tex, SDCol4 col, SDAdd4* add);
#define VG_ADD4(a) (&(a))
#endif
void GSprimSetLineWidth(f32 w);
void GSprimSetQuadVertexOrder(s32 order);
void flcalcBezier3(GSvec2* out, GSvec2* pts, f32 t);
void flcalcMatrix(GSvec2* out, FLASHMATRIXF* m, GSvec2* in);
void flcalcMulMatrixf(FLASHMATRIXF* out, FLASHMATRIXF* a, FLASHMATRIXF* b);
s32 flcalcMultiTransformColor(GCsptr cx, s32 color);
GStexture* FlashSystemGetGStexture(u32 flashId, s32 texId);
}
void GSprimSetup2DRender(GSgfxLayer* layer);

#define AT(T, p, o) (*(T*)((u8*)(p) + (o)))
#ifdef __MWERKS__
#define VL(T, l, off, m) AT(T, l, off)
#else
enum GSgfxLayerID { GSgfxLayerID_vecGraph };
enum GSgfxLayerType { GSgfxLayerType_vecGraph };
#include <game/gsgfxlayer.h>
#define VL(T, l, off, m) (*(T*)&((GSgfxLayerData*)(l))->m)
#endif

static s32 bit_value[0x20] = {
    1,          2,          4,          8,          0x10,       0x20,       0x40,       0x80,
    0x100,      0x200,      0x400,      0x800,      0x1000,     0x2000,     0x4000,     0x8000,
    0x10000,    0x20000,    0x40000,    0x80000,    0x100000,   0x200000,   0x400000,   0x800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
static VEC_GRAPH_DATA gVecDat;
static u32 scanline_buffer[0x1E0][0x50];
static VEC_RECT vecRect;
static LPOINT lPoint[4];
static s32 debugstep = 1;
static s32 _type = 1;
static s32 _src = 4;
static s32 _dst = 5;
static s32 _typemask = 1;
static s32 _srcmask = 4;
static s32 _dstmask = 5;

static void SBscan(void);
static void SBdec(u32 mask, s16 x, u32 n);
static void SBline(GSvec2* p0, GSvec2* p1);
static void calcVecRect(VEC_RECT* r, VEC_GRAPH_DATA* d, s32 i);
static void getCrossPoint(s32 a, short b, short c, short d, short e, short f, VEC_GRAPH_DATA* g);
static void gradientline(short x0, short x1, short y, VEC_GRAPH_DATA* d);
static void getUV(GSvec2* a, GSvec2* b, GSvec2* c, FLASHMATRIXF* m, FLASHMATRIXF* n, GStexture* t);
static void SpriteDisp(GStexture* tex, FLASHMATRIXF* mf, FLASHMATRIX* m, GSvec2* pts, VEC_GRAPH_DATA* d, FLASHCXFORM* cx);
static _SHAPERECORD* SpriteCode(u32, _SHAPERECORD* rec, u16 id, FLASHMATRIXF* mf, FLASHMATRIX* m, s32 x, s32 y, VEC_GRAPH_DATA* d, FLASHCXFORM* cx);

struct VEC_LINELIST {
    u32 count;
    SDCol4 colors[512];
    GSvec2 positions[512];
};
static VEC_LINELIST lList;

static inline void flushLineList() {
    if (debugstep == 0x1229) {
        lList.count = 0;
        return;
    }
    if (lList.count != 0) GSprimDraw2DLineListC(lList.positions, lList.count >> 1, lList.colors);
    lList.count = 0;
}

static inline void lListPush(s16 x, s16 y, u32 color) {
    if (lList.count >= 0x200) flushLineList();
#ifdef __MWERKS__
    memcpy(&lList.colors[lList.count], &color, 4);
#else
    GC_SETBYTES32(&lList.colors[lList.count], color);
#endif
    OSs16tof32Out(&x, &lList.positions[lList.count].x);
    OSs16tof32Out(&y, &lList.positions[lList.count].y);
    lList.count++;
}

static inline void drawLineSegment(s16 x1, s16 x2, s16 y, VEC_GRAPH_DATA* d) {
    if (d->grad != 0) {
        gradientline(x1, x2, y, d);
    } else {
        lListPush(x1, y, d->color);
        lListPush(x2, y, d->color);
    }
}

static void SBscan(void) {
    s32 j;
    s16 y;
    VEC_GRAPH_DATA* gd = &gVecDat;
    if (gd->numStyles > 4) {
        printf("ERROR:style count %d\n", gd->numStyles);
        return;
    }
    if (debugstep == 0x174B || debugstep == 0x77F) return;

    GSprimSetLineWidth(1.0f);
    lList.count = 0;

    u32 i;
    for (i = 0; i < gd->numStyles; i++) {
        calcVecRect(&vecRect, gd, i);
        lPoint[i].d = *gd;
    }

    for (y = vecRect.y0; y <= vecRect.y1; ++y) {
        lPoint[3].n = 0;
        lPoint[2].n = 0;
        lPoint[1].n = 0;
        lPoint[0].n = 0;

        for (s16 wordCol = vecRect.x0 / 8; wordCol <= vecRect.x1 / 8; ++wordCol) {
            u32 word = scanline_buffer[y][wordCol];
            if (word != 0) SBdec(word, wordCol, gd->numStyles);
        }

        for (i = 0; i < gd->numStyles; i++) {
            if (lPoint[i].n % 2 != 0) continue;
            for (j = 0; j < lPoint[i].n; j += 2) {
                drawLineSegment(lPoint[i].x[j], lPoint[i].x[j + 1], y, &lPoint[i].d);
            }
        }
    }

    flushLineList();
}

static inline void plot(s16 x, s16 y) {
    if (x < 0) x = 0;
    if (x >= 0x280) x = 0x27F;

    if (y < 0 || y >= 0x1E0) return;

    s32 wordCol = x / 8;
    u32* wordPtr = &scanline_buffer[y][wordCol];
    if (gVecDat.on[0] != 0) {
        u32 bit = bit_value[gVecDat.idx[0] + (x % 8) * 4];
        if ((*wordPtr & bit) != 0) *wordPtr ^= bit;
        else *wordPtr |= bit;
    }
    if (gVecDat.on[1] != 0) {
        u32 bit = bit_value[gVecDat.idx[1] + (x % 8) * 4];
        if ((*wordPtr & bit) != 0) *wordPtr ^= bit;
        else *wordPtr |= bit;
    }
    if (debugstep == 0) printf("x = %3d\t\ty = %3d\n", x, y);
}

static inline void updateBounds(GSvec2* point) {
    s16 x = OSf32tos16(point->x);
    s16 y = OSf32tos16(point->y);
    if (x < gVecDat.box[0]) gVecDat.box[0] = x;
    if (x > gVecDat.box[2]) gVecDat.box[2] = x;
    if (y < gVecDat.box[1]) gVecDat.box[1] = y;
    if (y > gVecDat.box[3]) gVecDat.box[3] = y;
}

static void scanCurve(const GSvec2* transformed) {
    GSvec2 curve[3];
    GSvec2 current;
    GSvec2 sample;
    f32 parameter = 0.0f;
    curve[1] = transformed[2];
    if (transformed[0].y < transformed[1].y) {
        curve[0].x = transformed[0].x;
        curve[0].y = transformed[0].y;
        curve[2].x = transformed[1].x;
        curve[2].y = transformed[1].y;
    } else {
        curve[0].x = transformed[1].x;
        curve[0].y = transformed[1].y;
        curve[2].x = transformed[0].x;
        curve[2].y = transformed[0].y;
    }

    current = curve[0];
    for (s32 segment = 0; segment < 10 - 1; ++segment) {
        parameter += 1.0f / 10;
        flcalcBezier3(&sample, curve, parameter);
        SBline(&current, &sample);
        current.x = sample.x;
        current.y = sample.y;
        updateBounds(&sample);
    }
    sample = curve[2];
    SBline(&current, &sample);
    updateBounds(&sample);
}

static inline void calcCross(VEC_GRAPH_DATA* d) {
    for (s16 i = 0; i < d->grad->recordCount; ++i) {
        u8 ratio = d->grad->records[i].ratio;
        f32 stopX = (f32)(ratio - 128);
        stopX = stopX * d->gf[0] + 128;
        getCrossPoint(i, (s16)(d->gx + (s16)stopX), -0x100, 0x200, (s16)(d->gx + 128), 128, d);
    }
}

static inline void calcRamp(VEC_GRAPH_DATA* d, f32& slopeR, f32& slopeG, f32& slopeB, f32& slopeA) {
    VGColor color;
    memcpy(&color, &d->grad->records[0].color, sizeof(color));

    s32 i;
    s32 j;
    s32 total;
    s32 segmentLength;
    for (i = total = 0; i < d->grad->recordCount; ++i) {
        segmentLength = d->grad->records[i].ratio - total;
        if (segmentLength != 0) {
            u8* stopColor = (u8*)&d->grad->records[i].color;
            f32 endR = __OSu8tof32(&stopColor[0]);
            f32 endG = __OSu8tof32(&stopColor[1]);
            f32 endB = __OSu8tof32(&stopColor[2]);
            f32 endA = __OSu8tof32(&stopColor[3]);
            slopeR = (endR - color.r) / segmentLength;
            slopeG = (endG - color.g) / segmentLength;
            slopeB = (endB - color.b) / segmentLength;
            slopeA = (endA - color.a) / segmentLength;
            for (j = 0; j < segmentLength; ++j) {
                u32 packed = ((u32)(u8)(s32)(slopeR * j + color.r) << 24) |
                             ((u32)(u8)(s32)(slopeG * j + color.g) << 16) |
                             ((u32)(u8)(s32)(slopeB * j + color.b) << 8) |
                             (u32)(u8)(s32)(slopeA * j + color.a);
                d->palette[j + total] = flcalcMultiTransformColor(d->cxform, packed);
            }
        }
        memcpy(&color, &d->grad->records[i].color, sizeof(color));
        total += segmentLength;
    }

    memcpy(&color, &d->palette[total - 1], sizeof(color));
    for (; total < 0x100; ++total) memcpy(&d->palette[total], &color, sizeof(color));
}

static inline void calcGradientRamp(VEC_GRAPH_DATA* d, f32& slopeR, f32& slopeG, f32& slopeB, f32& slopeA) {
    calcCross(d);
    calcRamp(d, slopeR, slopeG, slopeB, slopeA);
}

static inline void setGradientTrig(VEC_GRAPH_DATA* d) {
    d->gf[2] = sin(d->gf[1]);
    d->gf[3] = cos(d->gf[1]);
    d->gf[4] = sin(-d->gf[1]);
    d->gf[5] = cos(-d->gf[1]);
}

static inline void writeVecRect(VEC_RECT* r, VEC_GRAPH_DATA* d) {
    r->y0 = (d->box[1] < 0) ? 0 : d->box[1];
    r->y1 = (d->box[3] >= 0x1E0) ? 0x1E0 - 1 : d->box[3];
    r->x0 = (d->box[0] < 0) ? 0 : d->box[0];
    r->x1 = (d->box[2] >= 0x280) ? 0x280 - 1 : d->box[2];
}

extern "C++" {
static void SBdec(u32 mask, s16 x, u32 n) {
    if ((u8)mask != 0) {
        s16 base = x;
        base *= 8;
        for (u32 i = 0; i < n; i++) {
            if (mask & bit_value[i]) {
                lPoint[i].x[lPoint[i].n++] = base;
            }
            if (mask & bit_value[i + 4]) {
                lPoint[i].x[lPoint[i].n++] = (s16)(base + 1);
            }
        }
    }
    if ((mask & 0xFF00) != 0) {
        s16 base = x * 8;
        for (u32 i = 0; i < n; i++) {
            if (mask & bit_value[i + 8]) {
                lPoint[i].x[lPoint[i].n++] = (s16)(base + 2);
            }
            if (mask & bit_value[i + 12]) {
                lPoint[i].x[lPoint[i].n++] = (s16)(base + 3);
            }
        }
    }
    if ((mask & 0xFF0000) != 0) {
        s16 base = x * 8;
        for (u32 i = 0; i < n; i++) {
            if (mask & bit_value[i + 16]) {
                lPoint[i].x[lPoint[i].n++] = (s16)(base + 4);
            }
            if (mask & bit_value[i + 20]) {
                lPoint[i].x[lPoint[i].n++] = (s16)(base + 5);
            }
        }
    }
    if ((mask & 0xFF000000) != 0) {
        s16 base = x * 8;
        for (u32 i = 0; i < n; i++) {
            if (mask & bit_value[i + 24]) {
                lPoint[i].x[lPoint[i].n++] = (s16)(base + 6);
            }
            if (mask & bit_value[i + 28]) {
                lPoint[i].x[lPoint[i].n++] = (s16)(base + 7);
            }
        }
    }
}
}

static inline void storeVecRect(bool swapped, GSvec2* start, GSvec2* end) {
    vecRect.x0 = (swapped ? OSf32tos16(end->x) : OSf32tos16(start->x));
    vecRect.y0 = (swapped ? OSf32tos16(end->y) : OSf32tos16(start->y));
    vecRect.x1 = (swapped ? OSf32tos16(start->x) : OSf32tos16(end->x));
    vecRect.y1 = (swapped ? OSf32tos16(start->y) : OSf32tos16(end->y));
}

static void SBline(GSvec2* p0, GSvec2* p1) {
    s16 prevY = -1;
    if (debugstep == 0x77F) return;
    bool swap;
    if (p0->y < p1->y) {
        swap = false;
        storeVecRect(swap, p0, p1);
    } else if (p0->y > p1->y) {
        swap = true;
        storeVecRect(swap, p0, p1);
    } else {
        return;
    }

    vecRect.dy = (s16)(vecRect.y1 - vecRect.y0);
    if (vecRect.dy == 0) return;

    s16 x;
    s16 y;
    s16 dxSign = (vecRect.x1 > vecRect.x0) ? 1 : -1;
    vecRect.dx = (vecRect.x1 > vecRect.x0) ? (vecRect.x1 - vecRect.x0) : (vecRect.x0 - vecRect.x1);
    vecRect.dx2 = (s16)(vecRect.dx * 2);
    vecRect.dy2 = (s16)(vecRect.dy * 2);

    x = vecRect.x0;
    y = vecRect.y0;
    s16 i;
    s16 error;

    if (vecRect.dx == 0) {
        for (i = 0; i < vecRect.dy; ++i) plot(x, y++);
        return;
    }
    if (vecRect.dy < 2) {
        plot(x, y);
        return;
    }
    if (vecRect.dx >= vecRect.dy) {
        error = (s16)-vecRect.dx;
        for (i = 0; i <= vecRect.dx; ++i) {
            if (y == vecRect.y1) break;
            if (prevY != y) {
                plot(x, y);
                prevY = y;
            }
            x += dxSign;
            error += vecRect.dy2;
            if (error >= 0) {
                ++y;
                error -= vecRect.dx2;
            }
        }
        return;
    }
    error = (s16)-vecRect.dy;
    for (i = 0; i < vecRect.dy; ++i) {
        plot(x, y);
        ++y;
        error += vecRect.dx2;
        if (error >= 0) {
            x += dxSign;
            error -= vecRect.dy2;
        }
    }
}

#define FILLSTYLE(d, i) ((d)->styles[i])

static void calcVecRect(VEC_RECT* r, VEC_GRAPH_DATA* d, s32 idx) {
    d->box[4] = (s16)((d->box[2] + d->box[0]) / 2);
    d->box[5] = (s16)((d->box[3] + d->box[1]) / 2);
    d->box[6] = (s16)(d->box[2] - d->box[0]);
    d->box[7] = (s16)(d->box[3] - d->box[1]);

    if (d->styles != 0) {
        if (idx != 0) {
            switch (FILLSTYLE(d, idx).flags) {
            case 0:
                d->color = flcalcMultiTransformColor(d->cxform, FILLSTYLE(d, idx).color);
                d->grad = 0;
                break;
            case 16:
                d->grad = &FILLSTYLE(d, idx).gradient;
                if (d->gf[0] == 0.0f) d->gf[0] = 1.0f;

                f32 slopeR;
                f32 slopeG;
                f32 slopeB;
                f32 slopeA;
                calcGradientRamp(d, slopeR, slopeG, slopeB, slopeA);
                break;
            }
            return;
        }
        f32 m00 = FILLSTYLE(d, idx).gradientMatrix.a;
        f32 m01 = FILLSTYLE(d, idx).gradientMatrix.b;
        d->gx = FILLSTYLE(d, idx).gradientMatrix.tx / 20 - d->box[4];
        d->gy = FILLSTYLE(d, idx).gradientMatrix.ty / 20 - d->box[5];
        f32 length = vgSqrtf(m00 * m00 + m01 * m01);
        d->gf[1] = vgAcosf(m00 / length);
        if (m01 < 0.0f) d->gf[1] = -d->gf[1];
        if (d->box[6] - 1 != 0) d->gf[0] = (1638.4f * (length / 65536.0f)) / (d->box[6] - 1);
        else d->gf[0] = 1638.4f * (length / 65536.0f);
        setGradientTrig(d);
        switch (FILLSTYLE(d, idx).flags) {
        case 0:
            d->color = flcalcMultiTransformColor(d->cxform, FILLSTYLE(d, idx).color);
            d->grad = 0;
            break;
        case 16:
            d->grad = &FILLSTYLE(d, idx).gradient;
            if (d->gf[0] == 0.0f) d->gf[0] = 1.0f;

            f32 slopeR;
            f32 slopeG;
            f32 slopeB;
            f32 slopeA;
            calcGradientRamp(d, slopeR, slopeG, slopeB, slopeA);
            break;
        }
    } else {
        d->gy = 0;
        d->gx = 0;
        d->gf[0] = 0.0f;
        d->gf[1] = 0.0f;
        setGradientTrig(d);
    }
    writeVecRect(r, d);
}

#undef FILLSTYLE

static _SHAPERECORD* SpriteCode(u32 flashId, _SHAPERECORD* rec, u16 id, FLASHMATRIXF* mf, FLASHMATRIX* m, s32 x, s32 y, VEC_GRAPH_DATA* d, FLASHCXFORM* cx) {
    u8 more = 1;
    _SHAPERECORD* last = 0;
    GSvec2 pts[4];
    s32 n = 0;
    do {
        if (rec->type == 2) {
            vg_s32* data = (vg_s32*)rec->data;
            x += data[1];
            y += data[2];
            s32 k = n++;
            last = rec;
            pts[k].x = (f32)x / 20.0f;
            pts[k].y = (f32)y / 20.0f;
            rec = rec->next;
        } else {
            more = 0;
        }
    } while (more != 0);
    GStexture* tex = FlashSystemGetGStexture(flashId, (u16)id);
    SpriteDisp(tex, mf, m, pts, d, cx);
    return last;
}

static void SpriteDisp(GStexture* tex, FLASHMATRIXF* mf, FLASHMATRIX* m, GSvec2* pts, VEC_GRAPH_DATA* d, FLASHCXFORM* cx) {
    FLASHMATRIXF mm;
    GSvec2 uv[4];
    GSvec2 pos[4];
    SDAdd4 add;
    SDCol4 col;
    if (tex != 0) {
        mm.a = (f32)m->a / 1310720.0f;
        mm.b = (f32)m->b / 1310720.0f;
        mm.c = (f32)m->c / 1310720.0f;
        mm.d = (f32)m->d / 1310720.0f;
        mm.tx = (f32)m->tx / 20.0f;
        mm.ty = (f32)m->ty / 20.0f;
        getUV(pos, uv, pts, mf, &mm, tex);
        s16 a1 = cx->rb;
        s16 a2 = cx->gb;
        s16 a3 = cx->bb;
        s16 a4 = cx->ab;
        u8 c3 = (u8)((cx->ra * 0xFF) >> 8);
        u8 c0 = (u8)((cx->ga * 0xFF) >> 8);
        u8 c1 = (u8)((cx->ba * 0xFF) >> 8);
        u8 c2 = (u8)((cx->aa * 0xFF) >> 8);
        col.c[3] = c3;
        col.c[0] = c0;
        col.c[1] = c1;
        add.v[3] = a1;
        col.c[2] = c2;
        add.v[0] = a2;
        add.v[1] = a3;
        add.v[2] = a4;
        if (((s16)add.v[2] | ((s16)add.v[1] | ((s16)add.v[3] | (s16)add.v[0]))) == 0) {
            GSprimDraw2DTexQuad4V(pos, uv, tex, col);
            return;
        }
        GSprimDraw2DTexQuad4VCA(pos, uv, tex, col, VG_ADD4(add));
    }
}

static inline s32 findNearestPoint(GSvec2* points, f32 originX, f32 originY) {
    f32 minDistance = 1000000000.0f;
    s32 nearest;
    f32 dx;
    f32 dy;
    f32 distance;
    s32 i;
    for (i = 0; i < 4; ++i) {
        dx = points[i].x - originX;
        dy = points[i].y - originY;
        distance = vgSqrtf(dx * dx + dy * dy);
        if (minDistance > distance) {
            nearest = i;
            minDistance = distance;
        }
    }
    return nearest;
}

static void getUV(GSvec2* vertices, GSvec2* texCoords, GSvec2* points, FLASHMATRIXF* vertexMatrix, FLASHMATRIXF* uvMatrix, GStexture* texture) {
    GSvec2 zeroPoints[4];
    zeroPoints[0].x = 0.0f;
    zeroPoints[0].y = 0.0f;
    f32 originX;
    f32 originY;
    f32 scaleX;
    f32 scaleY;
    s32 nearest;
    s32 i;
    flcalcMatrix(texCoords, uvMatrix, &zeroPoints[0]);
    originX = texCoords[0].x;
    originY = texCoords[0].y;

    scaleX = vgSqrtf(uvMatrix->a * uvMatrix->a + uvMatrix->b * uvMatrix->b);
    scaleY = vgSqrtf(uvMatrix->c * uvMatrix->c + uvMatrix->d * uvMatrix->d);

    nearest = findNearestPoint(points, originX, originY);

    for (i = 0; i < 4; ++i) {
        vertices[i] = points[(nearest + i) & 3];

        texCoords[i].x = (vertices[i].x - originX) / AT(u16, texture, 0);
        texCoords[i].x /= scaleX;
        if (texCoords[i].x < 0.0f) texCoords[i].x = -texCoords[i].x;
        if (texCoords[i].x > 1.0f) texCoords[i].x = 1.0f;

        texCoords[i].y = (vertices[i].y - originY) / AT(u16, texture, 2);
        texCoords[i].y /= scaleY;
        if (texCoords[i].y < 0.0f) texCoords[i].y = -texCoords[i].y;
        if (texCoords[i].y > 1.0f) texCoords[i].y = 1.0f;

        flcalcMatrix(&vertices[i], vertexMatrix, &vertices[i]);
    }
}

extern "C++" {
static inline s16 gradientIndex(s16 x, s16 y, VEC_GRAPH_DATA* d) {
    s32 row = ((y - d->box[1]) << 8) / d->box[7];
    s32 col = ((x - d->box[0]) << 8) / d->box[6];
    f32 centeredX = (f32)(col - d->gx) - 128;
    f32 centeredY = (f32)(d->gy + row) - 128;
    f32 value = 128 + (centeredX * d->gf[5] - centeredY * d->gf[4]) / d->gf[0];
    s16 idx = OSf32tos16(value);
    if (idx < 0) idx = 0;
    if (idx >= 0x100) idx = 0xFF;
    return idx;
}

static inline u32 gradColor(s16 x, s16 y, VEC_GRAPH_DATA* d) {
    return d->palette[gradientIndex(x, y, d) % 256];
}

static void gradientline(short x1, short x2, short y, VEC_GRAPH_DATA* d) {
    u8 gradientCount = d->grad->recordCount;
    u32 color;
    s32 n;
    s16 crosses[10];
    s32 i;

    for (i = n = 0; i < gradientCount; ++i) {
        s32 row = ((y - d->box[1]) << 8) / d->box[7];
        s16 cross = d->box[0] + (d->cross[row][i] * d->box[6]) / 256;
        if (x1 < cross && x2 > cross) crosses[n++] = cross;
    }

    for (i = 0; i < n - 1; ++i) {
        for (s32 j = i + 1; j < n; ++j) {
            if (crosses[i] > crosses[j]) {
                s16 temp = crosses[i];
                crosses[i] = crosses[j];
                crosses[j] = temp;
            }
        }
    }

    color = gradColor(x1, y, d);
    lListPush(x1, y, color);

    for (i = 0; i < n; ++i) {
        color = gradColor(crosses[i], y, d);
        lListPush(crosses[i], y, color);
        lListPush(crosses[i], y, color);
    }

    color = gradColor(x2, y, d);
    lListPush(x2, y, color);
}
}

extern "C++" {
static inline s32 absDiff(s32 a, s32 b) {
    if (b > a) return b - a;
    return a - b;
}

static void getCrossPoint(s32 stopIndex, short stopX, short startY, short endY, short centerX, short centerY, VEC_GRAPH_DATA* d) {
    s32 relativeStartY = startY - centerY;
    s32 relativeEndY = endY - centerY;
    s32 relativeStopX = stopX - centerX;
    vecRect.x0 = d->gf[3] * relativeStopX - d->gf[2] * relativeStartY;
    vecRect.y0 = d->gf[2] * relativeStopX + d->gf[3] * relativeStartY;
    vecRect.x1 = d->gf[3] * relativeStopX - d->gf[2] * relativeEndY;
    vecRect.y1 = d->gf[2] * relativeStopX + d->gf[3] * relativeEndY;
    vecRect.dx = absDiff(vecRect.x0, vecRect.x1);
    vecRect.dy = absDiff(vecRect.y0, vecRect.y1);

    if (vecRect.dx == 0 || vecRect.dy == 0) {
        s16 cross = vecRect.x0 + centerX;
        for (s32 row = 0; row < 0x100; ++row) d->cross[row][stopIndex] = cross;
        return;
    }

    for (s32 i = 0; i < 0x100; ++i) {
        s16 dd = i + d->gy - centerY;
        s16 diff = absDiff(vecRect.y0, dd);
        f32 ratio = (f32)diff / vecRect.dy;
        s16 point;
        if (vecRect.x0 < vecRect.x1) {
            point = vecRect.x0 + vecRect.dx * ratio;
            if (vecRect.x1 < point) point = vecRect.x1;
        } else {
            point = vecRect.x0 - vecRect.dx * ratio;
            if (vecRect.x1 > point) point = vecRect.x1;
        }
        point += centerX;
        d->cross[i][stopIndex] = point;
    }
}
}

static void vecExec(u32 resourceId, _FILLSTYLEARRAY* fills, _LINESTYLEARRAY* lines, _SHAPERECORD* records, FLASHMATRIXF* parentMatrix, FLASHMATRIXF* objectMatrix, FLASHCXFORM* colorTransform) {
    bool suppressScanConversion = false;
    bool continueLoop = true;

    if ((u32)fills->count == 0) {
        void* t = fills->list;
        if (t != 0) GC_AT(s32, t, 4) = -1;
    }

    s32 currentX;
    s32 currentY;
    currentY = 0;
    currentX = 0;

    FLASHMATRIXF combined;
    GSvec2 transformed[3];
    GSvec2 point;
    if (parentMatrix != 0) flcalcMulMatrixf(&combined, objectMatrix, parentMatrix);
    else combined = *objectMatrix;

    do {
        switch (records->type) {
        case 0:
            continueLoop = false;
            break;
        case 1: {
            suppressScanConversion = false;
            SHAPEDATA* style = (SHAPEDATA*)records->data;
            s32 slot;
            if ((style->flags & 1) != 0) {
                currentX = style->x;
                currentY = style->y;
                point.x = (f32)currentX / 20.0f;
                point.y = (f32)currentY / 20.0f;
                flcalcMatrix(&transformed[0], &combined, &point);
            }
            if ((style->flags & 4) != 0) {
                if (style->fill != 0) {
                    gVecDat.idx[1] = style->fill - 1;
                    gVecDat.on[1] = 1;
                } else {
                    gVecDat.on[1] = 0;
                }
            }
            if ((style->flags & 2) != 0) {
                if (style->line != 0) {
                    gVecDat.idx[0] = style->line - 1;
                    gVecDat.on[0] = 1;
                } else {
                    gVecDat.on[0] = 0;
                }
            }
            if ((style->flags & 8) != 0) {
                for (slot = 0; slot < 2; ++slot) {
                    if (gVecDat.on[slot] != 0) {
                        gVecDat.width[slot] = style->lineWidth;
                        if (style->lineWidth != 0 && (style->flags & (2 | 4)) == 0) suppressScanConversion = true;
                    }
                }
            }
            if ((style->flags & 0x10) != 0 && style->newStyles != 0) {
                SBscan();
                gVecDat.box[1] = 0x7FFF;
                gVecDat.box[0] = 0x7FFF;
                gVecDat.box[3] = -0x8000;
                gVecDat.box[2] = -0x8000;
                memset(scanline_buffer, 0, sizeof(scanline_buffer));
                gVecDat.styles = (VGFillStyle*)VG_STYLES(style);
                gVecDat.idx[1] = 0;
                gVecDat.idx[0] = 0;
                gVecDat.on[1] = 0;
                gVecDat.on[0] = 0;
                if ((style->flags & 4) == 0) {
                    gVecDat.idx[1] = 0;
                    gVecDat.on[1] = 0;
                }
                if ((style->flags & 2) == 0) {
                    gVecDat.idx[0] = 0;
                    gVecDat.on[0] = 0;
                }
            } else {
                for (slot = 0; slot < 2; ++slot) {
                    if (gVecDat.on[slot] == 0) continue;
                    if ((gVecDat.styles[gVecDat.idx[slot]].flags & 0x40) == 0) continue;
                    if ((style->flags & 1) == 0) {
                        currentY = 0;
                        currentX = 0;
                    }
                    VGFillStyle* fillStyle = &gVecDat.styles[(u32)gVecDat.idx[slot]];
                    records = SpriteCode(resourceId, records->next, (u16)fillStyle->bitmapID, &combined, &fillStyle->bitmapMatrix, currentX, currentY, &gVecDat, colorTransform);
                    suppressScanConversion = true;
                }
            }
            break;
        }
        case 2: {
            vg_s32* edge = (vg_s32*)records->data;
            currentX += edge[1];
            currentY += edge[2];
            point.x = (f32)currentX / 20.0f;
            point.y = (f32)currentY / 20.0f;
            if (!suppressScanConversion) {
                flcalcMatrix(&transformed[1], &combined, &point);
                SBline(&transformed[0], &transformed[1]);
                updateBounds(&transformed[1]);
                transformed[0] = transformed[1];
            }
            break;
        }
        case 3: {
            vg_s32* edge = (vg_s32*)records->data;
            currentX += edge[0];
            currentY += edge[1];
            point.x = (f32)currentX / 20.0f;
            point.y = (f32)currentY / 20.0f;
            flcalcMatrix(&transformed[2], &combined, &point);
            currentX += edge[2];
            currentY += edge[3];
            point.x = (f32)currentX / 20.0f;
            point.y = (f32)currentY / 20.0f;
            if (!suppressScanConversion) {
                flcalcMatrix(&transformed[1], &combined, &point);

                scanCurve(transformed);
                transformed[0] = transformed[1];
            }
            break;
        }
        default:
            printf("error flash record!\n");
            break;
        }

        records = records->next;
        if (records->next == 0) continueLoop = false;
    } while (continueLoop);

    if (!suppressScanConversion) SBscan();
}

static inline void vecLayerSetBlend(u8* l, s32 type, s32 src, s32 dst) {
    if (type == 0) {
        if (VL(s32, l, 0x1994, curPass) != 0) {
            VL(s32, l, 0x1994, curPass) = 0;
#ifdef __MWERKS__
            VL(u8*, l, 0x1990, curFifo) = l + VL(s32, l, 0x1994, curPass) * 0xBC + 0x1818;
#else
            VL(u8*, l, 0x1990, curFifo) = LAYER_CUR_PASS((GSgfxLayerData*)l);
#endif
        }
        VL(s32, l, 0x1644, hw.blend[0]) = 0;
        VL(s32, l, 0x1648, hw.blend[1]) = 1;
        VL(s32, l, 0x164C, hw.blend[2]) = 1;
        VL(s32, l, 0x1650, hw.blend[3]) = 5;
    } else {
        if (VL(s32, l, 0x1994, curPass) != 1) {
            VL(s32, l, 0x1994, curPass) = 1;
#ifdef __MWERKS__
            VL(u8*, l, 0x1990, curFifo) = l + VL(s32, l, 0x1994, curPass) * 0xBC + 0x1818;
#else
            VL(u8*, l, 0x1990, curFifo) = LAYER_CUR_PASS((GSgfxLayerData*)l);
#endif
        }
        VL(s32, l, 0x1644, hw.blend[0]) = type;
        VL(s32, l, 0x1648, hw.blend[1]) = src;
        VL(s32, l, 0x164C, hw.blend[2]) = dst;
        VL(s32, l, 0x1650, hw.blend[3]) = 5;
    }
    VL(s32, l, 0x170C, dirty[0].pe) |= 1;
    VL(s32, l, 0x16A8, dirty[0].groups) |= 0x40;
    VL(s32, l, 0x17C4, dirty[1].pe) |= 1;
    VL(s32, l, 0x1760, dirty[1].groups) |= 0x40;
}

extern "C" void vectorGraph(u32 a0, _FILLSTYLEARRAY* fills, _LINESTYLEARRAY* lines, _SHAPERECORD* rec, FLASHMATRIXF* parent, FLASHMATRIXF* mat, FLASHCXFORM* cx, u8 flags) {
    if (debugstep != 0x18) {
        GSprimSetup2DRender(0);
        u8* l = (u8*)GSgfxLayerFindByID(GSgfxLayerGetActive());
        VL(u8, l, 0x1674, hw.dither) = 1;
        VL(s32, l, 0x170C, dirty[0].pe) |= 0x20;
        VL(s32, l, 0x16A8, dirty[0].groups) |= 0x40;
        VL(s32, l, 0x17C4, dirty[1].pe) |= 0x20;
        VL(s32, l, 0x1760, dirty[1].groups) |= 0x40;
        if ((flags & 0x40) != 0) {
            vecLayerSetBlend(l, _typemask, _srcmask, _dstmask);
        } else {
            vecLayerSetBlend(l, _type, _src, _dst);
        }
        GSprimSetQuadVertexOrder(1);
        gVecDat.on[0] = 0;
        gVecDat.idx[0] = -1;
        gVecDat.width[0] = -1;
        gVecDat.on[1] = 0;
        gVecDat.idx[1] = -1;
        gVecDat.width[1] = -1;
        gVecDat.numStyles = fills->count;
        gVecDat.cxform = (GCsptr)cx;
        gVecDat.color2 = flcalcMultiTransformColor((GCsptr)cx, -1);
        u8* fillList = fills->list;
        gVecDat.styles = (VGFillStyle*)fillList;
        gVecDat.f3C = GC_AT(s32, lines, 4);
        gVecDat.box[1] = 0x7FFF;
        gVecDat.box[0] = 0x7FFF;
        gVecDat.box[3] = -0x8000;
        gVecDat.box[2] = -0x8000;
        memset(scanline_buffer, 0, 0x25800);
        vecExec(a0, fills, lines, rec, parent, mat, cx);
    }
}

extern "C" void vectroGraphSetBlendMode(s32 src, s32 dst) {
    _src = src;
    _dst = dst;
}
