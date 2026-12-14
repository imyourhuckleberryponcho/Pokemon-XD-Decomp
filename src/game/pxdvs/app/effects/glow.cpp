#ifndef __MWERKS__
#include <game/psq.h>
#endif
#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXEnum.h>
#include <libc/string.h>

#pragma pool_strings off

struct GSgfxVF;
struct GSgfxLight;
struct GSmtx;
struct GStexture {
    u8 unk0[7];
    u8 unk7;
};

enum GSgfxLayerPass {
    GS_GFX_LAYER_PASS_0
};
enum GSgfxLayerID {};
enum GSgfxLayerOffset {};
enum GSgfxLayerType {};
enum GSgfxCunitAlpha {};
enum GSgfxCunitSrc {};
enum GSgfxLightType {};
enum GSgfxDiffuseFunc {};
enum GSgfxTgenFunc {};
enum GSgfxTgenSrc {};
enum GlowTunitScale { GLOW_SCALE_ONE = 0, GLOW_SCALE_HALF = 3 };
enum GlowTunitCArg { GLOW_C_PREV = 0, GLOW_C_ZERO = 0xF };
enum GlowTunitAArg { GLOW_A_PREV = 0, GLOW_A_ZERO = 7 };

struct GSmtx44 {
    f32 m[4][4];
};

struct GSlayerCam {
    u32 pad;
    u32* data;
};

struct BlendState {
    u8 pad[0xbc];
};

#define LF(type, off) (*(type*)((u8*)this + (off)))

#include <game/gsgfxlayerinl.h>

struct GSgfxLayer : public GSgfxLayerInline {
public:
    void cunitChannelGen(u8 chan, GSgfxCunitAlpha alpha, GSgfxCunitSrc src0, GSgfxCunitSrc src1, u32 lights,
                         GSgfxLight** light, GSgfxLightType lightType, GSgfxDiffuseFunc diffuse);
    void tgenFunc(u8 index, GSgfxTgenFunc func, GSgfxTgenSrc src, GSmtx* mtx, bool normalize, GSmtx* post);
    GStexture* GetTextureCopy();
    void SetTextureCopy(GStexture* tex, bool clear, u8* clearColor);
    void beginSurface(u16 count);
    void endSurface();
    u16 tokenMark();

};

class GSgfxLayerConfig {
public:
    static void Remove(GSgfxLayerID id);
    static GSgfxLayerID Add(char* name, u32 width, u32 height, u32 count, GSgfxLayerType type, bool clearColor,
                            bool clearAlpha, bool clearDepth, GSgfxLayerID relative, GSgfxLayerOffset offset);
};

extern "C" {
GSgfxLayer* GSgfxLayerFindByID(GSgfxLayerID id);
void GSgfxTokenWaitForClear(u16 token);
void GSmtx44Ortho(f32* mtx, f32, f32, f32, f32, f32, f32);
GSgfxVF* GSgfxVFBuildTemp(s32, s32, s32, s32, s32, s32, s32, s32, s32);
}
extern "C" GSmtx44 mtxIdent;

class GSeffect {
public:
    bool m_active;
    bool m_visible;
    GSeffect* m_next;

    GSeffect();
    bool Start();
    void Stop();

    virtual bool _start();
    virtual void _stop();
    virtual bool _update(f32 dt);
    virtual void _render(GSgfxLayer* layer, GSgfxLayerPass pass);
    virtual void _fastRender();
    virtual ~GSeffect();
};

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
    return __OSu8tof32(&in);
}

static inline u8 __OSf32tou8(register f32 inF) {
    u32 tmp;
    register u32* tmpPtr = &tmp;
    register u8 ret;
#ifdef __MWERKS__
    asm {
        psq_st inF, 0(tmpPtr), 1, 2
        lbz ret, 0(tmpPtr)
    }
#else
    PSQ_STORE(tmpPtr, 0, inF, 2);
    ret = *(u8*)tmpPtr;
#endif
    return ret;
}

static inline u8 OSf32tou8(f32 in) {
    return __OSf32tou8(in);
}

class glowEffect : public GSeffect {
public:
    glowEffect();
    virtual ~glowEffect();
    virtual void _render(GSgfxLayer* layer, GSgfxLayerPass pass);
    void _renderOffset(GSgfxLayer* layer);
    void _renderScale(GSgfxLayer* layer);

    f32 m_strength;
    u8 m_samples;
    u8 m_additive;
    u8 m_flag;
    u8 m_mode;
    u8 m_passes;

    static GSgfxLayerID texture_layer_id;
    static u16 token;
    static u8 layer_reference;
};

GSgfxLayerID glowEffect::texture_layer_id = (GSgfxLayerID)-1;
u16 glowEffect::token;
u8 glowEffect::layer_reference;

glowEffect::~glowEffect() {
    Stop();
    if (layer_reference != 0) {
        if (--layer_reference == 0) {
            GSgfxLayer* layer = GSgfxLayerFindByID(texture_layer_id);
            if (token != 0) {
                GSgfxTokenWaitForClear(token);
                token = 0;
            }
            if (layer != 0) {
                layer->SetTextureCopy(0, false, 0);
            }
            GSgfxLayerConfig::Remove(texture_layer_id);
            texture_layer_id = (GSgfxLayerID)-1;
        }
    }
}

void glowEffect::_render(GSgfxLayer* layer, GSgfxLayerPass pass) {
    if (texture_layer_id != (GSgfxLayerID)-1) {
        if ((*(GSgfxLayerID*)&layer->id) == 6 && pass == 1) {
            GSgfxLayer* src = GSgfxLayerFindByID(texture_layer_id);
            if (src != 0) {
                GStexture* tex = src->GetTextureCopy();
                if (tex != 0) {
                    f32 mtx[16];
                    GSmtx44Ortho(mtx, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -30000.0f);
                    (*(s32*)&layer->hw.projType) = 1;
                    ((f32*)layer->hw.proj)[0] = mtx[0];
                    ((f32*)layer->hw.proj)[1] = mtx[3];
                    ((f32*)layer->hw.proj)[2] = mtx[5];
                    ((f32*)layer->hw.proj)[3] = mtx[7];
                    ((f32*)layer->hw.proj)[4] = mtx[10];
                    ((f32*)layer->hw.proj)[5] = mtx[11];
                    GSlayerCam* cam = (*(GSlayerCam**)&layer->matrixStack);
                    memcpy(cam->data + 1, &mtxIdent, 0x30);
                    cam->data[0] |= 1;
                    (*(f32*)&layer->hw.fogNear) = 0.0f;
                    (*(f32*)&layer->hw.fogFar) = 30000.0f;
                    if ((*(u8*)&layer->hw.fogEnable)) {
                        if ((*(u8*)&layer->hw.fogRangeEnable)) {
                            (*(u32*)&layer->dirty[0].pe) |= 0x100;
                            (*(u32*)&layer->dirty[1].pe) |= 0x100;
                        }
                        (*(u32*)&layer->dirty[0].pe) |= 0x40;
                        (*(u32*)&layer->dirty[0].groups) |= 0x40;
                        (*(u32*)&layer->dirty[1].pe) |= 0x40;
                        (*(u32*)&layer->dirty[1].groups) |= 0x40;
                    }
                    (*(u32*)&layer->dirty[0].geom) |= 0x20;
                    (*(u32*)&layer->dirty[0].groups) |= 1;
                    (*(u32*)&layer->dirty[1].geom) |= 0x20;
                    (*(u32*)&layer->dirty[1].groups) |= 1;
                    s32 dst = 1;
                    if (m_additive != 0) {
                        dst = 5;
                    }
                    if ((*(s32*)&layer->curPass) != 1) {
                        (*(s32*)&layer->curPass) = 1;
                        layer->curFifo = &layer->passes[layer->curPass];
                    }
                    (*(s32*)&layer->hw.blend[0]) = 1;
                    (*(s32*)&layer->hw.blend[1]) = 4;
                    (*(s32*)&layer->hw.blend[2]) = dst;
                    (*(s32*)&layer->hw.blend[3]) = 5;
                    (*(u32*)&layer->dirty[0].pe) |= 1;
                    (*(u32*)&layer->dirty[0].groups) |= 0x40;
                    (*(u32*)&layer->dirty[1].pe) |= 1;
                    (*(u32*)&layer->dirty[1].groups) |= 0x40;
                    (*(u8*)&layer->hw.colorUpdate) = 1;
                    (*(u8*)&layer->hw.alphaUpdate) = 1;
                    (*(u8*)&layer->hw.zUpdate) = 0;
                    (*(u32*)&layer->dirty[0].pe) |= 4;
                    (*(u32*)&layer->dirty[0].groups) |= 0x40;
                    (*(u32*)&layer->dirty[1].pe) |= 4;
                    (*(u32*)&layer->dirty[1].groups) |= 0x40;
                    (*(s32*)&layer->hw.alphaComp0) = 7;
                    (*(u8*)&layer->hw.alphaRef0) = 0;
                    (*(s32*)&layer->hw.alphaCmpOp) = 0;
                    (*(s32*)&layer->hw.alphaComp1) = 7;
                    (*(u8*)&layer->hw.alphaRef1) = 0;
                    (*(u8*)&layer->hw.zCompLoc) = 1;
                    (*(u32*)&layer->dirty[0].pe) |= 0x10;
                    (*(u32*)&layer->dirty[0].groups) |= 0x40;
                    (*(u32*)&layer->dirty[1].pe) |= 0x10;
                    (*(u32*)&layer->dirty[1].groups) |= 0x40;
                    (*(u8*)&layer->hw.zEnable) = 0;
                    (*(s32*)&layer->hw.zFunc) = 3;
                    (*(u32*)&layer->dirty[0].pe) |= 8;
                    (*(u32*)&layer->dirty[0].groups) |= 0x40;
                    (*(u32*)&layer->dirty[1].pe) |= 8;
                    (*(u32*)&layer->dirty[1].groups) |= 0x40;
                    (*(s32*)&layer->hw.cullMode) = 2;
                    (*(u32*)&layer->dirty[0].raster) |= 2;
                    (*(u32*)&layer->dirty[0].groups) |= 2;
                    (*(u32*)&layer->dirty[1].raster) |= 2;
                    (*(u32*)&layer->dirty[1].groups) |= 2;
                    if ((*(void**)&layer->dirty[0].tex[0]) != tex || (*(void**)&layer->dirty[1].tex[0]) != tex || tex->unk7 != 0) {
                        (*(void**)&layer->dirty[0].tex[0]) = tex;
                        (*(u32*)&layer->dirty[0].texMask) |= 1;
                        (*(void**)&layer->dirty[1].tex[0]) = tex;
                        (*(u32*)&layer->dirty[1].texMask) |= 1;
                    }
                    (*(u32*)&layer->unk1998) = 0x80;
                    switch (m_mode) {
                    case 1:
                        _renderScale(layer);
                        break;
                    case 0:
                    default:
                        _renderOffset(layer);
                        break;
                    }
                    token = layer->tokenMark();
                }
            }
        }
    }
}

static inline void _glowHead(s16 x, s16 y, u8 alpha) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.u8 = 0xFF;
    GXWGFifo.u8 = 0xFF;
    GXWGFifo.u8 = 0xFF;
    GXWGFifo.u8 = alpha;
}

static inline void _glowTex2(f32 a, f32 b) {
    GXWGFifo.f32 = a;
    GXWGFifo.f32 = b;
}

void glowEffect::_renderOffset(GSgfxLayer* layer) {
    f32 weights[2];
    weights[0] = 0.24197073f;
    weights[1] = 0.053990968f;
    f32 size = 0.25f * OSu8tof32(m_samples);
    f32 zero = 0.0f;
    f32 one = 1.0f;

    (*(GSgfxVF**)&layer->curVF) = GSgfxVFBuildTemp(0, 2, 0, 0, 1, 5, 4, 1, 4);
    layer->cunitChannelCount(1);
    layer->cunitChannelGen(0, (GSgfxCunitAlpha)1, (GSgfxCunitSrc)1, (GSgfxCunitSrc)1, 0, 0, (GSgfxLightType)2,
                           (GSgfxDiffuseFunc)0);
    layer->tgenUnitCount(4);
    layer->tunitStageCount(4);

    for (u8 stage = 0; stage < 4; stage++) {
        layer->tgenFunc(stage, (GSgfxTgenFunc)1, (GSgfxTgenSrc)(stage + 4), 0, false, 0);
        layer->tunitColorOp(stage, 0, 0, (m_flag && stage == 3) ? GLOW_SCALE_HALF : GLOW_SCALE_ONE, stage == 3, 0);
        layer->tunitAlphaOp(stage, 0, 0, (m_flag && stage == 3) ? GLOW_SCALE_HALF : GLOW_SCALE_ONE, stage == 3, 0);
        layer->tunitColorArg(stage, 8, 0xF, 0xF, stage != 0 ? GLOW_C_PREV : GLOW_C_ZERO);
        layer->tunitAlphaArg(stage, 7, 5, 4, stage != 0 ? GLOW_A_PREV : GLOW_A_ZERO);
        layer->tunitMapping(stage, GX_TEXCOORD0 + stage, GX_TEXMAP0, 0);
    }

    layer->beginSurface((u16)((m_passes << 2) * (m_passes + 1)));

    for (u8 i = 0; i < m_passes; i++) {
        f32 dx = size * OSu8tof32(i + 1) * 0.0015625f;
        f32 dy = size * OSu8tof32(i + 1) * 0.0020833334f;
        u8 alpha = __OSf32tou8(0.25f * (m_strength * weights[i] * 255.0f) + 0.5f);

        _glowHead(0, 0, alpha);
        _glowTex2(-dx, zero);
        _glowTex2(zero, -dy);
        _glowTex2(dx, zero);
        _glowTex2(zero, dy);
        _glowHead(640, 0, alpha);
        _glowTex2(one - dx, zero);
        _glowTex2(one, -dy);
        _glowTex2(one + dx, zero);
        _glowTex2(one, dy);
        _glowHead(640, 480, alpha);
        _glowTex2(one - dx, one);
        _glowTex2(one, one - dy);
        _glowTex2(one + dx, one);
        _glowTex2(one, one + dy);
        _glowHead(0, 480, alpha);
        _glowTex2(-dx, one);
        _glowTex2(zero, one - dy);
        _glowTex2(dx, one);
        _glowTex2(zero, one + dy);

        for (u8 j = 0; j < m_passes; j++) {
            alpha = __OSf32tou8(0.25f * (m_strength * weights[i] * weights[j] * 255.0f) + 0.5f);
            f32 dy2 = size * OSu8tof32(j + 1) * 0.0020833334f;

            _glowHead(0, 0, alpha);
            _glowTex2(-dx, -dy2);
            _glowTex2(-dx, dy2);
            _glowTex2(dx, -dy2);
            _glowTex2(dx, dy2);
            _glowHead(640, 0, alpha);
            _glowTex2(one - dx, -dy2);
            _glowTex2(one - dx, dy2);
            _glowTex2(one + dx, -dy2);
            _glowTex2(one + dx, dy2);
            _glowHead(640, 480, alpha);
            _glowTex2(one - dx, one - dy2);
            _glowTex2(one - dx, one + dy2);
            _glowTex2(one + dx, one - dy2);
            _glowTex2(one + dx, one + dy2);
            _glowHead(0, 480, alpha);
            _glowTex2(-dx, one - dy2);
            _glowTex2(-dx, one + dy2);
            _glowTex2(dx, one - dy2);
            _glowTex2(dx, one + dy2);
        }
    }

    layer->endSurface();
}

void glowEffect::_renderScale(GSgfxLayer* layer) {
    f32 weights[4];
    weights[0] = 0.17603268f;
    weights[1] = 0.12098537f;
    weights[2] = 0.0647588f;
    weights[3] = 0.026995484f;
    f32 size = 0.25f * OSu8tof32(m_samples);

    (*(GSgfxVF**)&layer->curVF) = GSgfxVFBuildTemp(0, 2, 0, 0, 1, 5, 2, 1, 4);
    layer->cunitChannelCount(1);
    layer->cunitChannelGen(0, (GSgfxCunitAlpha)1, (GSgfxCunitSrc)1, (GSgfxCunitSrc)1, 0, 0, (GSgfxLightType)2,
                           (GSgfxDiffuseFunc)0);
    layer->tgenUnitCount(2);
    layer->tunitStageCount(2);

    for (u8 stage = 0; stage < 2; stage++) {
        layer->tgenFunc(stage, (GSgfxTgenFunc)1, (GSgfxTgenSrc)(stage + 4), 0, false, 0);
        layer->tunitColorOp(stage, 0, 0, (m_flag && stage == 1) ? GLOW_SCALE_HALF : GLOW_SCALE_ONE, stage == 1, 0);
        layer->tunitAlphaOp(stage, 0, 0, (m_flag && stage == 1) ? GLOW_SCALE_HALF : GLOW_SCALE_ONE, stage == 1, 0);
        layer->tunitColorArg(stage, 8, 0xF, 0xF, stage != 0 ? GLOW_C_PREV : GLOW_C_ZERO);
        layer->tunitAlphaArg(stage, 7, 5, 4, stage != 0 ? GLOW_A_PREV : GLOW_A_ZERO);
        layer->tunitMapping(stage, GX_TEXCOORD0 + stage, GX_TEXMAP0, 0);
    }

    layer->beginSurface(m_passes * 8);

    for (u8 i = 0; i < 2 * m_passes; i++) {
        f32 oy;
        f32 ox;
        ox = size * OSu8tof32(i + 1) * 0.0015625f;
        oy = size * OSu8tof32(i + 1) * 0.0020833334f;
        u8 alpha = __OSf32tou8(255.0f * (m_strength * weights[i]) + 0.5f);

        _glowHead(0, 0, alpha);
        _glowTex2(-ox, -oy);
        _glowTex2(ox, oy);
        _glowHead(640, 0, alpha);
        f32 t = 1.0f + ox;
        _glowTex2(t, -oy);
        t = 1.0f - ox;
        _glowTex2(t, oy);
        _glowHead(640, 480, alpha);
        _glowTex2(1.0f + ox, 1.0f + oy);
        _glowTex2(1.0f - ox, 1.0f - oy);
        _glowHead(0, 480, alpha);
        _glowTex2(-ox, 1.0f + oy);
        _glowTex2(ox, 1.0f - oy);
    }

    layer->endSurface();
}

glowEffect::glowEffect() {
    m_strength = 1.0f;
    m_samples = 12;
    m_additive = 1;
    m_flag = 0;
    m_mode = 1;
    m_passes = 1;
    if (texture_layer_id == (GSgfxLayerID)-1) {
        texture_layer_id = GSgfxLayerConfig::Add("glow effect", 0, 0x400, 1, (GSgfxLayerType)0, false, false, false,
                                                 (GSgfxLayerID)6, (GSgfxLayerOffset)1);
        GSgfxLayer* layer = GSgfxLayerFindByID(texture_layer_id);
        if (layer != 0) {
            layer->SetTextureCopy((GStexture*)0xFEFEFEFE, false, 0);
        }
    }
    layer_reference++;
}
