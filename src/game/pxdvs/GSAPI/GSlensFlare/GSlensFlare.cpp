#ifndef __MWERKS__
#include <game/gcdata.h>
#include <game/psq.h>
#endif
#include <dolphin/types.h>
#include <game/pcret.h>
#include <game/gcptr.h>
#include <game/gcdata.h>
#include <dolphin/gx/GXVert.h>
#include <libc/string.h>

enum GSgfxLayerPass {
    GS_GFX_LAYER_PASS_0
};

struct GStexture {
    u8 unk0[7];
    u8 unk7;
};

struct GSgfxRenderModule {
    void (*init)(void* user);
    void (*preUpdate)(f32 dt);
    void (*render)(struct GSgfxLayer* layer, GSgfxLayerPass pass);
    void (*renderFast)(void);
    void (*postUpdate)(f32 dt);
    void (*frameUpdate)(void);
    u32 unk18;
};

struct GSgfxVF;
struct GSlayerCam {
    u32 pad;
    u32* data;
};

struct BlendState {
    u8 pad[0xbc];
};

enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <game/gsgfxlayer.h>
#include <game/gsgfxlayerinl.h>

struct GSgfxLayer : public GSgfxLayerInline {
public:
    void SetLayerVisibility(bool visible);
    void setRenderStateAndSelect(GSgfxVF* vf);
    void beginSurface(u16 count);
    void endSurface();

};

struct Vec {
    f32 x, y, z;
};

struct LensFlareElem {
    gc_be16 id;
    gc_be16 unk2;
    gc_be32 offset;
};

struct LensFlareData {
    gc_be32 magic;
    gc_be16 texCount;
    gc_be16 elemCount;
    gc_be32 flags;
    gc_be32 maxDist;
    gc_be32 fadeStart;
    gc_be32 glowStart;
    gc_bef32 glowStrength;
    gc_bef32 glowStrengthBack;
    gc_bef32 sizeRef;
    gc_bef32 minDist;
    gc_bef32 sunRadius;
};

struct LensFlareParam {
    u8 flags;
    u8 pad1;
    gc_be16 tex;
    gc_bef32 pos;
    gc_bef32 size;
    u8 r, g, b, a;
};

class LensFlare {
public:
    LensFlare() {
        m_visible = 0;
        m_sun.x = 0.0f;
        m_sun.y = 0.0f;
        m_sun.z = 0.0f;
        m_data = 0;
        m_elems = 0;
    }

    u8 m_visible;
    Vec m_sun;
    f32 m_scale;
    LensFlareData* m_data;
    LensFlareParam* m_elems;
    GStexture* m_textures[64];
};

extern "C" {
GSgfxLayer* GSgfxLayerFindByID(GCsptr id);
GStexture* GStextureLoad(PCARG(u32, void*) data);
void GStextureSetFilter(GStexture* tex, s32 minFilter, s32 magFilter, s32);
}
void GSgfxRenderModuleRegister(u8 priority, GSgfxRenderModule* module, void* user);

static void _lensFlareRender(GSgfxLayer* layer, GSgfxLayerPass pass);
struct GScamera;
struct GSvec : Vec {
    GSvec() {}
    void set(f32 _x, f32 _y, f32 _z) {
        x = _x;
        y = _y;
        z = _z;
    }
};
struct GSmtx44 {
    f32 m[4][4];
};
extern "C" GSmtx44 mtxIdent;
extern "C" {
GScamera* GScameraGetActiveCamera(void);
void* GScameraGetMatrixPtr(GScamera* camera);
void GScameraGetPosition(GScamera* camera, f32* position);
void GScameraLoadActiveCameraMatrix(s32 id);
bool GScolsys2Sun(Vec* start, Vec* end);
bool GScolsys2SunArray(bool* hits, GSvec* start, GSvec* ends, u32 num);
s32 GSgfxProjectFast(const Vec* in, Vec* out);
void GSgfxProjectSetupParameters(void);
GSgfxVF* GSgfxVFGetPredef(s32 id);
void GSmtx44Ortho(f32* mtx, f32, f32, f32, f32, f32, f32);
u16 GStextureGetXsize(GStexture* tex);
u16 GStextureGetYsize(GStexture* tex);
void PSVECAdd(const Vec* a, const Vec* b, Vec* ab);
void PSVECSubtract(const Vec* a, const Vec* b, Vec* a_b);
void PSVECScale(const Vec* src, Vec* dst, f32 scale);
f32 PSVECMag(const Vec* v);
void PSMTXConcat(const f32 (*a)[4], const f32 (*b)[4], f32 (*ab)[4]);
void PSMTXRotRad(f32 (*m)[4], char axis, f32 rad);
void PSMTXTransApply(const f32 (*src)[4], f32 (*dst)[4], f32 x, f32 y, f32 z);
double atan2(double y, double x);
}

static LensFlare* _lfLensFlarePtrs[4];
static bool gModuleInited;

extern "C" {

void GSlensFlareSetVisible(u32 id, bool visible) {
    if (gModuleInited) {
        if (id != 0) {
            u32 idx = id - 1;
            if (_lfLensFlarePtrs[idx] != 0) {
                if (visible != _lfLensFlarePtrs[idx]->m_visible) {
                    _lfLensFlarePtrs[idx]->m_visible = visible;
                    if (_lfLensFlarePtrs[idx]->m_data->flags & 8) {
                        GSgfxLayer* layer = GSgfxLayerFindByID(5);
                        if (layer != 0) {
                            layer->SetLayerVisibility(visible);
                        }
                    }
                }
            }
        }
    }
}

void GSlensFlareSetSunPosition(u32 id, Vec* pos) {
    if (gModuleInited) {
        if (id != 0) {
            u32 idx = id - 1;
            LensFlare* lf = _lfLensFlarePtrs[idx];
            if (lf != 0) {
                lf->m_sun.x = pos->x;
                lf->m_sun.y = pos->y;
                lf->m_sun.z = pos->z;
            }
        }
    }
}

void GSlensFlareFree(u32 id) {
    if (gModuleInited) {
        if (id != 0) {
            LensFlare** slot = &_lfLensFlarePtrs[id - 1];
            if (*slot != 0) {
                delete *slot;
                *slot = 0;
            }
        }
    }
}

u32 GSlensFlareLoad(u8* data) {
    LensFlare* lf;
    u32 i;
    GStexture* tex;
    s32 n;
    LensFlareElem* e;
    if (!gModuleInited) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (_lfLensFlarePtrs[i] == 0) {
            lf = (GC_NEW_NOTE(sizeof(LensFlare), 284) new LensFlare());
            if (lf == 0) {
                lf = 0;
            } else {
                lf->m_data = (LensFlareData*)data;
                if (lf->m_data->magic != 0x7B1EE3F2) {
                    delete lf;
                    lf = 0;
                } else {
                    lf->m_elems = (LensFlareParam*)((u8*)lf->m_data + 0x2c);
                    e = (LensFlareElem*)((u8*)lf->m_elems + (lf->m_data->elemCount << 4));
                    for (n = 0; n < lf->m_data->texCount; e++, n++) {
                        e->offset = e->offset + GC_ADDR32(data);
                        tex = GStextureLoad(PC_PTRV(e->offset));
                        GStextureSetFilter(tex, 2, 2, 0);
                        if (tex == 0) {
                            delete lf;
                            lf = 0;
                            goto done;
                        }
                        lf->m_textures[e->id] = tex;
                    }
                    lf->m_scale = 1.0f;
                }
            }
        done:
            _lfLensFlarePtrs[i] = lf;
            return (_lfLensFlarePtrs[i] != 0) ? i + 1 : 0;
        }
    }
    return 0;
}

void GSlensFlareInit(void) {
    memset(_lfLensFlarePtrs, 0, sizeof(_lfLensFlarePtrs));
    if (!gModuleInited) {
        GSgfxRenderModule module = {0, 0, _lensFlareRender, 0, 0, 0, 0xB29A48E1};
        GSgfxRenderModuleRegister(0x80, &module, 0);
        gModuleInited = true;
    }
}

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

static inline f32 OSu8tof32(u8 in) {
    u8 tmp = in;
    return __OSu8tof32(&tmp);
}

static inline f32 __OSu16tof32(register const u16* arg) {
    register f32 ret;
#ifdef __MWERKS__
    asm { psq_l ret, 0(arg), 1, 3 }
#else
    ret = PSQ_LOAD(arg, 0, 3);
#endif
    return ret;
}

static inline f32 OSu16tof32(u16 in) {
    u16 tmp = in;
    return __OSu16tof32(&tmp);
}

static inline void __OSf32tou8(register f32 arg, volatile register u8* out) {
#ifdef __MWERKS__
    asm { psq_st arg, 0(out), 1, 2 }
#else
    PSQ_STORE(out, 0, arg, 2);
#endif
}

static inline u8 OSf32tou8(f32 in) {
    f32 out;
    __OSf32tou8(in, (u8*)&out);
    return *(u8*)&out;
}

static inline u8 __OSf32tou8b(register f32 inF) {
    u8 tmp;
    register u8* tmpPtr = &tmp;
#ifdef __MWERKS__
    asm { psq_st inF, 0(tmpPtr), 1, 2 }
#else
    PSQ_STORE(tmpPtr, 0, inF, 2);
#endif
    return *tmpPtr;
}

static inline void OSf32tou8p(f32* in, u8* out) {
    *out = __OSf32tou8b(*in);
}

static inline void _lfVecScale(Vec* dst, const Vec* src, f32 k) {
    Vec t;
    PSVECScale(src, &t, k);
    *dst = t;
}

static inline void _lfScale(Vec* dst, const Vec* src, f32 k) {
    _lfVecScale(dst, src, k);
}

static inline void _lfSubTo(GSvec* out, const Vec* a, const Vec* b) {
    Vec v;
    PSVECSubtract(a, b, &v);
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}

static inline void _lfAddTo(GSvec* out, const Vec* a, const Vec* b) {
    Vec v;
    PSVECAdd(a, b, &v);
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}

static inline void _lfSub(GSvec* out, const Vec* sun, const Vec* dir, f32 k) {
    Vec u;
    _lfScale(&u, dir, k);
    _lfSubTo(out, sun, &u);
}

static inline void _lfAdd(GSvec* out, const Vec* sun, const Vec* dir, f32 k) {
    Vec u;
    _lfScale(&u, dir, k);
    _lfAddTo(out, sun, &u);
}

struct LfMtx {
    f32 m[3][4];
    f32 (*sdk())[4] { return m; }
};
struct LfStackEntry {
    u32 flags;
    LfMtx mtx;
};
struct LfStack {
    u32 pad;
    LfStackEntry* cur;
};
#define LF_STACK(l) (*(LfStack**)&(l)->matrixStack)
static inline void lfIdentity(LfStack* stack) {
    memcpy(&stack->cur->mtx, &mtxIdent, 0x30);
    stack->cur->flags |= 1;
}
static inline void LensTranslate(LfStack* stack, f32 x, f32 y, f32 z) {
    PSMTXTransApply(stack->cur->mtx.sdk(), stack->cur->mtx.sdk(), x, y, z);
    stack->cur->flags |= 1;
}
static inline void LensRotate(LfStack* stack, f32 x, f32 y, f32 z) {
    LfMtx rotation;
    PSMTXRotRad(rotation.sdk(), 'X', x);
    PSMTXConcat(stack->cur->mtx.sdk(), rotation.sdk(), stack->cur->mtx.sdk());
    PSMTXRotRad(rotation.sdk(), 'Y', y);
    PSMTXConcat(stack->cur->mtx.sdk(), rotation.sdk(), stack->cur->mtx.sdk());
    PSMTXRotRad(rotation.sdk(), 'Z', z);
    PSMTXConcat(stack->cur->mtx.sdk(), rotation.sdk(), stack->cur->mtx.sdk());
    stack->cur->flags |= 1;
}
static inline u8 lfF32toU8(register f32 arg) {
    f32 a;
    register f32* ptr = &a;
    u8 r;
#ifdef __MWERKS__
    asm { psq_st arg, 0(ptr), 1, 2 }
#else
    PSQ_STORE((u8*)ptr, 0, arg, 2);
#endif
    r = *(u8*)ptr;
    return r;
}
static inline void lfOSf32tou8(f32* in, u8* out) {
    *out = lfF32toU8(*in);
}
#ifdef __MWERKS__
#define LF_FIFO (*(PPCWGPipe*)GXFIFO_ADDR)
#else
#define LF_FIFO GXWGFifo
#endif
struct LfColor {
    u8 r, g, b, a;
};
static inline void DrawGlareVertex(f32 x, f32 y, LfColor& color, const f32& intensity, f32 visibility, f32 zero, f32 gain, f32 rounding) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = zero;
    f32 alpha = gain * intensity;
    alpha = alpha * visibility + rounding;
    lfOSf32tou8(&alpha, &color.a);
    LF_FIFO.u8 = color.r;
    LF_FIFO.u8 = color.g;
    LF_FIFO.u8 = color.b;
    LF_FIFO.u8 = color.a;
}
static inline f32 LensMagnitude(const Vec& value) {
    return PSVECMag(&value);
}
static inline f32 LensColorComponent(u8 component) {
    f32 result;
    result = __OSu8tof32(&component);
    return result;
}
static inline u8 LensColorByte(f32 component) {
    u8 result;
    lfOSf32tou8(&component, &result);
    return result;
}

#pragma peephole off
static void _lensFlareRender(GSgfxLayer* layer, GSgfxLayerPass pass) {
    s32 id = (*(s32*)&layer->id);
    u8 projReady = 0;
    u8 orthoReady = 0;
    u16 i;
    f32 dist, cx, cy;
    if (pass != 1 || (id != 6 && id != 5)) {
        return;
    }
    {
    for (i = 0; i < 4; i++) {
        LensFlare* lf = _lfLensFlarePtrs[i];
        LensFlareData* d;
        GSvec proj;
        GSvec scr;
        GSvec off;
        GSvec up;
        GSvec right;
        GSvec camPos;
        f32 x0, y0, x1, sz, fade, k, step, bright, refSize, farDist, baseSize;
        if (lf == 0) {
            continue;
        }
        if (lf->m_visible == 0) {
            continue;
        }
        d = lf->m_data;
        if ((*(s32*)&layer->type) == 1) {
            if (!(d->flags & 8)) {
                continue;
            }
        }
        if (!projReady) {
            GScamera* cam = GScameraGetActiveCamera();
            f32* m;
            if (cam == 0) {
                return;
            }
            GScameraLoadActiveCameraMatrix(-1);
            m = (f32*)GScameraGetMatrixPtr(cam);
            GScameraGetPosition(cam, (f32*)&camPos);
            f32 upY = m[5], upZ = m[9];
            up.set(m[1], upY, upZ);
            cx = 320.0f;
            cy = 240.0f;
            f32 rightY = m[4], rightZ = m[8];
            right.set(m[0], rightY, rightZ);
            GSgfxProjectSetupParameters();
            projReady = 1;
        }
        s32 status = GSgfxProjectFast(&lf->m_sun, &proj);
        if (status == 0) {
            continue;
        }
        scr.x = proj.x - cx;
        scr.y = proj.y - cy;
        scr.z = 0.0f;
        dist = PSVECMag(&scr);
        if (dist > (f32)d->maxDist) {
            continue;
        }
        bright = 1.0f;
        if (d->flags & 0x10) {
            if (d->flags & 0x20) {
                GSvec pts[21];
                bool hits[21];
                step = 0.2f * d->sunRadius;
                for (u16 j = 0; j < 5; j++) {
                    k = step * OSu16tof32(j);
                    _lfSub(&pts[j], &lf->m_sun, &up, k);
                    _lfAdd(&pts[j + 5], &lf->m_sun, &up, k);
                    _lfSub(&pts[j + 10], &lf->m_sun, &right, k);
                    _lfAdd(&pts[j + 15], &lf->m_sun, &right, k);
                }
                pts[20].x = lf->m_sun.x;
                pts[20].y = lf->m_sun.y;
                pts[20].z = lf->m_sun.z;
                if (GScolsys2SunArray(hits, &camPos, pts, 21) == 1) {
                    bright = hits[20] ? 0.0f : 2.0f;
                    for (u16 j = 0; j < 20; j++) {
                        bright += hits[j] ? 0.0f : 1.0f;
                    }
                    bright /= 22.0f;
                }
            } else {
                if (GScolsys2Sun(&lf->m_sun, &camPos) == 1) {
                    continue;
                }
            }
        }
        if (!orthoReady) {
            GScameraLoadActiveCameraMatrix(id);
            f32 projectionMatrix[4][4];
            GSmtx44Ortho((f32*)projectionMatrix, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -30000.0f);
            layer->orthographicProjection(projectionMatrix);
            lfIdentity(LF_STACK(layer));
            layer->projectionDepthRange(0.0f, 30000.0f);
            layer->pixelMode(true, true, false);
            layer->zCompare(false, 3);
            layer->cullMode(2);
            layer->primitiveType(0x98);
            layer->blendMode(1, 4, 1, true);
            orthoReady = 1;
        }
        if (status == 2) {
            refSize = 1.0f;
            LensFlareParam* sunElement = lf->m_elems;
            s32 sunCount = d->elemCount;
            while (sunCount--) {
                if (sunElement->flags & 1) {
                    refSize = sunElement->size;
                    break;
                }
                sunElement++;
            }
            farDist = dist;
            if (dist < d->minDist) {
                farDist = d->minDist;
            }
            if (dist < (f32)d->fadeStart) {
                fade = 1.0f;
            } else {
                u32 fadeRange = d->maxDist - d->fadeStart;
                fade = ((f32)fadeRange - (dist - (f32)d->fadeStart)) / (f32)fadeRange;
                if (fade < 0.0f) {
                    fade = 0.0f;
                } else if (fade > 1.0f) {
                    fade = 1.0f;
                }
            }
            u32 anchored = d->flags & 1;
            baseSize = d->sizeRef;
            layer->setRenderStateAndSelect(GSgfxVFGetPredef(5));
            LensFlareParam* e = lf->m_elems;
            s32 n = d->elemCount;
            while (n--) {
                GStexture* tex;
                u8 cr, cg, cb, ca;
                if ((*(s32*)&layer->type) == 1 && !(e->flags & 2)) {
                    e++;
                    continue;
                }
                GStexture* texture = lf->m_textures[e->tex];
                lfIdentity(LF_STACK(layer));
                sz = e->size;
                if (e->flags & 1) {
                    LensTranslate(LF_STACK(layer), proj.x, proj.y, 0.0f);
                } else {
                    PSVECScale(&scr, &off, 1.0f / e->pos);
                    if (anchored) {
                        f32 displacement;
                        if (e->pos > 0.0f && e->pos < 1.0f)
                            displacement = 1.0f / e->pos - 1.0f;
                        else
                            displacement = 1.0f - 1.0f / e->pos;
                        displacement *= 800.0f / farDist;
                        displacement *= baseSize / refSize - 1.0f;
                        sz *= 1.0f + displacement;
                    } else {
                        sz *= 1.0f + ((baseSize - 1.0f) * LensMagnitude(off)) / 800.0f;
                    }
                    LensTranslate(LF_STACK(layer), off.x + cx, off.y + cy, 0.0f);
                }
                x0 = -(sz * (GStextureGetXsize(texture) >> 1));
                y0 = -(sz * (GStextureGetYsize(texture) >> 1));
                x1 = sz * (GStextureGetXsize(texture) >> 1);
                f32 bottom = sz * (GStextureGetYsize(texture) >> 1);
                if (d->flags & 2) {
                    if (d->flags & 4) {
                        f32 angle = (f32)atan2(scr.y, scr.x);
                        LensRotate(LF_STACK(layer), 0.0f, 0.0f, -angle);
                    } else {
                        f32 angle = (f32)atan2(scr.y, scr.x);
                        LensRotate(LF_STACK(layer), 0.0f, 0.0f, angle);
                    }
                }
                f32 redValue = fade * LensColorComponent(e->r);
                u8 red = LensColorByte(redValue);
                f32 greenValue = fade * LensColorComponent(e->g);
                u8 green = LensColorByte(greenValue);
                f32 blueValue = fade * LensColorComponent(e->b);
                u8 blue = LensColorByte(blueValue);
                f32 alphaValue = bright * (lf->m_scale * (fade * LensColorComponent(e->a))) + 0.5f;
                u8 alpha = LensColorByte(alphaValue);
                layer->texSelect(0, texture);
                layer->beginSurface(4);
                f32 zero = 0.0f, one = 1.0f;
                GXWGFifo.f32 = x0; GXWGFifo.f32 = y0; GXWGFifo.f32 = zero;
                GXWGFifo.u8 = red; GXWGFifo.u8 = green; GXWGFifo.u8 = blue; GXWGFifo.u8 = alpha;
                GXWGFifo.f32 = zero; GXWGFifo.f32 = zero;
                GXWGFifo.f32 = x1; GXWGFifo.f32 = y0; GXWGFifo.f32 = zero;
                GXWGFifo.u8 = red; GXWGFifo.u8 = green; GXWGFifo.u8 = blue; GXWGFifo.u8 = alpha;
                GXWGFifo.f32 = one; GXWGFifo.f32 = zero;
                GXWGFifo.f32 = x0; GXWGFifo.f32 = bottom; GXWGFifo.f32 = zero;
                GXWGFifo.u8 = red; GXWGFifo.u8 = green; GXWGFifo.u8 = blue; GXWGFifo.u8 = alpha;
                GXWGFifo.f32 = zero; GXWGFifo.f32 = one;
                GXWGFifo.f32 = x1; GXWGFifo.f32 = bottom; GXWGFifo.f32 = zero;
                GXWGFifo.u8 = red; GXWGFifo.u8 = green; GXWGFifo.u8 = blue; GXWGFifo.u8 = alpha;
                GXWGFifo.f32 = one; GXWGFifo.f32 = one;
                layer->endSurface();
                e++;
            }
            if ((*(s32*)&layer->type) == 0) {
                if (dist < (f32)d->fadeStart) {
                    f32 glow;
                    if (dist < (f32)d->glowStart) {
                        glow = d->glowStrength;
                    } else {
                        u32 glareRange = d->fadeStart - d->glowStart;
                        glow = d->glowStrength * (((f32)glareRange - (dist - (f32)d->glowStart)) / (f32)glareRange);
                        if (glow < 0.0f) {
                            glow = 0.0f;
                        } else if (glow > 1.0f) {
                            glow = 1.0f;
                        }
                    }
                    {
    s32 glareShade = (s32)(255.0f * glow);
    layer->setRenderStateAndSelect(GSgfxVFGetPredef(0));
    lfIdentity(LF_STACK(layer));
    layer->beginSurface(4);
    f32 zero = 0.0f, gain = 255.0f, rounding = 0.5f, width = 640.0f, height = 480.0f;
    LfColor color;
    color.r = glareShade;
    color.g = glareShade;
    color.b = glareShade;
    DrawGlareVertex(zero, zero, color, lf->m_scale, bright, zero, gain, rounding);
    DrawGlareVertex(width, zero, color, lf->m_scale, bright, zero, gain, rounding);
    DrawGlareVertex(zero, height, color, lf->m_scale, bright, zero, gain, rounding);
    DrawGlareVertex(width, height, color, lf->m_scale, bright, zero, gain, rounding);
    layer->endSurface();
                    }
                }
            }
        } else if ((*(s32*)&layer->type) == 0) {
            f32 glow;
            PSVECSubtract(&camPos, &lf->m_sun, &scr);
            PSVECAdd(&camPos, &scr, &scr);
            if (GSgfxProjectFast(&scr, &proj) == 2) {
                scr.x = proj.x - cx;
                scr.y = proj.y - cy;
                scr.z = 0.0f;
                dist = PSVECMag(&scr);
                if (dist > 0.00001f && dist < (f32)d->maxDist && dist < (f32)d->fadeStart) {
                    if (dist < (f32)d->glowStart) {
                        glow = d->glowStrengthBack;
                    } else {
                        u32 glareRange = d->fadeStart - d->glowStart;
                        glow = d->glowStrengthBack * (((f32)glareRange - (dist - (f32)d->glowStart)) / (f32)glareRange);
                        if (glow < 0.0f) {
                            glow = 0.0f;
                        } else if (glow > 1.0f) {
                            glow = 1.0f;
                        }
                    }
                    {
    s32 glareShade = (s32)(255.0f * glow);
    layer->setRenderStateAndSelect(GSgfxVFGetPredef(0));
    lfIdentity(LF_STACK(layer));
    layer->beginSurface(4);
    f32 zero = 0.0f, gain = 255.0f, rounding = 0.5f, width = 640.0f, height = 480.0f;
    LfColor color;
    color.r = glareShade;
    color.g = glareShade;
    color.b = glareShade;
    DrawGlareVertex(zero, zero, color, lf->m_scale, bright, zero, gain, rounding);
    DrawGlareVertex(width, zero, color, lf->m_scale, bright, zero, gain, rounding);
    DrawGlareVertex(zero, height, color, lf->m_scale, bright, zero, gain, rounding);
    DrawGlareVertex(width, height, color, lf->m_scale, bright, zero, gain, rounding);
    layer->endSurface();
                    }
                }
            }
        }
    }
    }
}
#pragma peephole reset
