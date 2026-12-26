#include <game/pcret.h>
#ifndef __MWERKS__
#include <game/psq.h>
#include <game/pcret.h>
#include <game/gsmodelview.h>
#endif
#include <dolphin/types.h>
#include "game/gc_fused.h"
#include <game/gcptr.h>
#include <game/hsdarchive.h>
#include <game/gcdata.h>

#pragma pool_strings off

struct GSbound;
struct GSmtx;
struct GStexture;
struct HSD_AObj;
struct HSD_Joint;
struct GSvec;
struct GSgfxColAu8;
struct HSD_JObj;

class GSgfxMatrixStack {
public:
    void push(GSmtx* m);
    void pop();
};

enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <game/gsgfxlayer.h>

struct GSgfxLayer : public GSgfxLayerData {
};

class GSgfxLight {
public:
    u8 pad[0x80];
    GSgfxLight();
    void MakeDiff(GSgfxColAu8* color, GSvec* pos, bool infinite);
    void MakeSpec(GSgfxColAu8* color, GSvec* dir, f32 shininess, GSvec* half);
};

extern "C" {
void* memset(void*, int, u32);
GStexture* GStextureLoad(GStexture* tex);
s32 HSD_ArchiveParse(HSD_Archive* archive, u8* src, u32 size);
void* HSD_ArchiveGetPublicAddress(HSD_Archive* archive, const char* symbol);
HSD_JObj* HSD_JObjLoadJoint(HSD_Joint* j);
void HSD_JObjAddAnimAll(HSD_JObj* j, void* a, void* b, void* c);
void HSD_JObjReqAnimAll(HSD_JObj* j, f32 frame);
void HSD_JObjAnimAll(HSD_JObj* j);
void HSD_AObjSetFlags(HSD_AObj* a, u32 flags);
void HSD_AObjClearFlags(HSD_AObj* a, u32 flags);
void HSD_AObjSetRate(HSD_AObj* a, f32 rate);
void HSD_ForeachAnim(void* object, u32 type, u32 mask, void* func, u32 callback_type, ...);
void _modelGetEndFrame(HSD_AObj* aobj, f32* endFrame);
u16 shapeGenerateIndex();
u8 shapeLoad(u16 id, void* data);
extern GSvec zeroVector;
extern GSvec zAxisVector;
void GSboundCreate(GSbound* b, PCARG(int, void*) a);
void GSboundFree(GSbound* b);
void GSboundReset(GSbound* b);
void GSboundAlwaysInView(GSbound* b, int v);
int GSboundIsInViewFast(GSbound* b);
bool GSgfxTokenCleared(u16 token);
void GSgfxTokenWaitForClear(u16 token);
u8 GSgfxVideoGetVsyncRate();
u32 GSmemGetSize(void* p);
void GStextureFree(GStexture* t);
void HSD_JObjUnref(HSD_JObj* j);
f32 HSD_Randf();
u8 particleEnginePrepareRender(void* h);
u8 particleEnginePrepareUpdate(void* h);
u32 shapeGetUsedMemorySize(u16 id);
void shapeRelease(u16 id);
#ifdef __MWERKS__
void* __nw__FUl(u32);
void __dl__FPv(void*);
#else
#define __nw__FUl(n) (operator new(n))
#define __dl__FPv(p) (operator delete(p))
#endif
}
void GSboundDraw(GSbound* b, GSgfxLayer* layer);
void* operator new[](size_t);
void operator delete[](void*);

struct Vec3 {
    f32 x, y, z;
};
struct Quat {
    f32 x, y, z, w;
};

struct _EmitParams {
    f32 life;
    f32 speed;
    Vec3 pos;
    Vec3 vel;
    Vec3 xpos;
    Quat xrot;
    Vec3 xscale;
    _EmitParams() {
        life = 0.0f;
        speed = 0.0f;
    }
};

struct _particleData;
struct _peEmitter {
    gc_be32 flags;
    u8 pad4[8];
    gc_bef32 base;
    gc_bef32 range;
    u8 pad14[8];
    gc_bef32 mode;
    u8 pad20[0x138 - 0x20];
    gc_ptr32(_particleData) children;
};

struct _peModelData {
    gc_be32 flags;
    u8 pad4[0x48];
    gc_ptr32(HSD_JObj) jobj;
};

struct _peDataBlock {
    u8 pad0[0x78];
    gc_ptr32(void) buf78;
    gc_ptr32(void) buf7c;
};

struct peEmitterNode {
    u8 pad0[0x20];
    void* f20;
    u8 pad24[4];
    void* f28;
    void* f2c;
    u8 pad30[0xCC];
    gc_be32* flagsPtr;
    void* f100;

    peEmitterNode() {
        f20 = 0;
        f28 = 0;
        f2c = 0;
        flagsPtr = 0;
        f100 = 0;
    }
    void Init(_peEmitter* e);
    void Release();
    void SetLastLoop();
    void Start(peEmitterNode* parent, _peEmitter* e, _EmitParams* p);
    void Stop(_peEmitter* e);
    u8 Update(peEmitterNode* parent, _peEmitter* e, f32 dt);
    void Render(_peEmitter* e);
};

struct _particleData;

struct peBankParams {
    f32 f[10];
};

struct _gpdResourceItem {
    u8 id;
    u8 flags;
    gc_be16 size;
    gc_bes32 type;
    gc_ptr32(void) data;
};

struct _gpdHeader {
    gc_be32 magic;
    gc_be32 version;
    gc_be16 dataCount;
    gc_be16 count;
    u8 refCount;
    u8 pad0d[3];
    _gpdResourceItem items[1];
};

struct peBank {
    _gpdHeader* file;
    peEmitterNode node;
    struct _particleData* data;
    f32 params[10];
    u32 flags;
    u32 renderMask;
    u16 token;
    u16 maxParticles;
#ifdef __MWERKS__
    GSbound* boundPtr() { return (GSbound*)((u8*)this + 0x140); }
#else
    GSbound* boundPtr() { return (GSbound*)bound; }
#endif
#ifdef __MWERKS__
    u8 bound[0x20];
#else
    union {
        u8 bound[sizeof(GSmodelBoundView)];
        GSmodelBoundView boundView;
    };
#endif
    void* engine;
    peBank* next;
};

#ifndef __MWERKS__
extern "C" f32* peBankPCParams(void* b) { return ((peBank*)b)->params; }
extern "C" u32* peBankPCFlags(void* b) { return &((peBank*)b)->flags; }
extern "C" void** peBankPCEngine(void* b) { return &((peBank*)b)->engine; }
extern "C" u8** peBankPCNext(void* b) { return (u8**)&((peBank*)b)->next; }
extern "C" u32* peBankPCRenderMask(void* b) { return &((peBank*)b)->renderMask; }
#endif

struct _particleData {
    gc_be32 pad0;
    gc_bes32 type;
    union {
        gc_ptr32(_peEmitter) emitter;
        gc_ptr32(_peModelData) model;
        gc_ptr32(_peDataBlock) block;
    };
    gc_ptr32(_particleData) next;
};

peBank* g_currentBank;
extern "C" {
GSbound* g_currentBound;
}
u16 g_bank_token;
extern "C" GSgfxLayer* g_current_layer;
extern "C" s32 g_render_pass;
extern "C" GSmtx* g_CameraMatrix;
extern "C" peBank* g_particleBanks;
extern "C" {
_EmitParams* g_emitParams;
}
extern "C" {
u16 g_maxEmitParams;
}
peBank* g_emitParamsBank;

struct ParticleDebugStats {
    u32 emitMem;
    u32 bankMem;
    u32 pad8;
    u32 pad0c;
    u32 shapeMem;
    u32 total;
    u32 pad18[3];
};
extern "C" ParticleDebugStats g_particle_debug_stats;

extern "C" {
static inline u16 __OSf32tou16(register f32 inF) {
    f32 tmp;
    register f32* tmpPtr = &tmp;
#ifdef __MWERKS__
    asm { psq_st inF, 0(tmpPtr), 1, 3 }
#else
    PSQ_STORE(tmpPtr, 0, inF, 3);
#endif
    return *(u16*)tmpPtr;
}

static inline void OSf32tou16(f32* in, u16* out) {
    *out = __OSf32tou16(*in);
}

inline u16 GScast_float_to_u16(f32 f) {
    u16 r;
    OSf32tou16(&f, &r);
    return r;
}

inline f32 GSrandf() {
    return HSD_Randf();
}
}

static const char gpdSceneDataSymbol[] = "scene_data";

static bool _peConvertFileData(_gpdHeader* h, _gpdResourceItem* items, _particleData* data, const char* name);
static inline u16 _peBankCalculateMaxParticles(_particleData* data, f32 scale);
static void _peFreeInternalBankData(_particleData* data);

extern "C" {

s32 peBankIsInfinite(peBank* bank) {
    if (bank == 0) {
        return 0;
    }
    if (bank->flags & 1) {
        return *bank->node.flagsPtr & 1;
    }
    return 0;
}

f32 peBankGetLife(peBank* bank) {
    if (bank == 0) {
        return 0.0f;
    }
    if (bank->flags & 1) {
        return *(f32*)((u8*)&bank->node + 4);
    }
    return 0.0f;
}

void peBankStopLoop(peBank* bank) {
    u8 inf;
    if (bank == 0) {
        inf = 0;
    } else if (!(bank->flags & 1)) {
        inf = 0;
    } else {
        inf = *bank->node.flagsPtr & 1;
    }
    if (inf) {
        bank->node.SetLastLoop();
    }
}

void peBankStop(peBank* bank) {
    if (bank != 0 && (bank->flags & 1)) {
        g_currentBank = bank;
        g_currentBound = (bank->flags & 0x10) ? (GSbound*)bank->bound : 0;
        bank->node.Stop(bank->data->emitter);
        bank->flags = 0;
    }
}

static inline GSgfxLayerID peGetLayerID(GSgfxLayer* layer) {
    return layer->id;
}

void peBankRender(peBank* bank) {
    u32 mask;
    if (bank == 0) return;
    if (!(bank->flags & 1)) return;
    if (!(bank->flags & 4)) return;
    if (!(bank->flags & 8)) return;
    mask = 1 << peGetLayerID(g_current_layer);
    if (g_render_pass == 1) mask <<= 16;
    if (bank->renderMask & mask) return;
    g_currentBank = bank;
    g_currentBound = (bank->flags & 0x10) ? (GSbound*)bank->bound : 0;
    if (!particleEnginePrepareRender(bank->engine)) return;
    bank->renderMask |= mask;
    (*(GSgfxMatrixStack**)&g_current_layer->matrixStack)->push(g_CameraMatrix);
    g_bank_token = 0;
    bank->node.Render(bank->data->emitter);
    if (g_bank_token != 0) bank->token = g_bank_token;
    if ((bank->flags & 0x10) && (bank->flags & 0x20) && (*(s32*)&g_current_layer->id) == 4 && g_render_pass == 1) {
        GSboundDraw((GSbound*)bank->bound, g_current_layer);
    }
    (*(GSgfxMatrixStack**)&g_current_layer->matrixStack)->pop();
}

void peBankUpdate(peBank* bank, f32 dt) {
    if (bank != 0 && (bank->flags & 1) && !(bank->flags & 2)) {
        if (bank->token != 0 && GSgfxTokenCleared(bank->token)) {
            bank->token = 0;
        }
        if (particleEnginePrepareUpdate(bank->engine)) {
            g_currentBank = bank;
            if (bank->flags & 0x10) {
                g_currentBound = (GSbound*)bank->bound;
                GSboundReset(g_currentBound);
                GSboundAlwaysInView(g_currentBound, 0);
            } else {
                g_currentBound = 0;
            }
            if ((f32)bank->node.Update(0, bank->data->emitter, dt) <= 0.0f) {
                bank->node.Stop(bank->data->emitter);
                bank->flags = 0;
                return;
            }
            if (g_currentBound == 0 || GSboundIsInViewFast(g_currentBound)) {
                bank->flags |= 8;
            } else {
                bank->flags &= ~8;
            }
        }
    }
}

s32 peBankStart(peBank* bank) {
    static _EmitParams params;
    if (bank == 0) {
        return 0;
    }
    params.life = 1.0f;
    peBankStop(bank);
    g_currentBank = bank;
    g_currentBound = 0;
    _peEmitter* em = bank->data->emitter;
    bank->flags = 5;
    if (em->flags & 0x20000) {
        bank->flags |= 0x10;
        g_currentBound = (GSbound*)bank->bound;
        GSboundReset(g_currentBound);
        GSboundAlwaysInView(g_currentBound, 0);
    }
    bank->node.Start(0, bank->data->emitter, &params);
    bank->token = 0;
    return 1;
}

void peBankFree(peBank* bank) {
    if (bank != 0) {
        peBankStop(bank);
        if (bank->token != 0) {
            GSgfxTokenWaitForClear(bank->token);
            bank->token = 0;
        }
        bank->node.Release();
        bank->file->refCount--;
        GSboundFree((GSbound*)bank->bound);
        if (bank != 0 && g_maxEmitParams != 0 && bank == g_emitParamsBank) {
            _EmitParams* ep = g_emitParams;
            g_particle_debug_stats.total -= g_particle_debug_stats.emitMem;
            g_particle_debug_stats.emitMem = 0;
            if (ep != 0) {
#ifdef __MWERKS__
                operator delete[]((u8*)ep - 0x10);
#else
                delete[] ep;
#endif
            }
            g_emitParams = 0;
            g_emitParamsBank = 0;
            g_maxEmitParams = 0;
            for (peBank* b = g_particleBanks; b != 0; b = b->next) {
                if (b != bank) {
                    u16 n = b->maxParticles;
                    if (n > g_maxEmitParams) {
                        g_emitParamsBank = b;
                        g_maxEmitParams = (n + 9) & ~9;
                    }
                }
            }
            u16 m = g_maxEmitParams;
            if (m != 0) {
                g_emitParams = (GC_NEW_NOTE(sizeof(_EmitParams) * (m), 72 * (m) + 16) new _EmitParams[m]);
                g_particle_debug_stats.emitMem += g_maxEmitParams * sizeof(_EmitParams);
                g_particle_debug_stats.total += g_maxEmitParams * sizeof(_EmitParams);
            }
        }
        peBank* b = g_particleBanks;
        peBank* prev = 0;
        while (b != 0) {
            if (b == bank) {
                break;
            }
            prev = b;
            b = b->next;
        }
        if (prev != 0) {
            prev->next = b->next;
        } else {
            g_particleBanks = b->next;
        }
        b->next = 0;
        u32 sz = GSmemGetSize(bank);
        g_particle_debug_stats.bankMem -= sz;
        g_particle_debug_stats.total -= sz;
        if (bank != 0) {
            __dl__FPv(bank);
        }
    }
}

peBank* peBankCreate(_gpdHeader* file) {
    if (file == 0) {
        return 0;
    }
    peBank* bank = (GC_NEW_NOTE(sizeof(peBank), 360) new peBank);
    if (bank == 0) {
        return 0;
    }
    u32 sz = GSmemGetSize(bank);
    g_particle_debug_stats.bankMem += sz;
    g_particle_debug_stats.total += sz;
    GSboundCreate((GSbound*)bank->bound, 0);
    char* bankData = (char*)file + 0x10;
    bankData += file->count * sizeof(_gpdResourceItem);
    _particleData* data = (_particleData*)bankData;
    bank->file = file;
    file->refCount++;
    memset(&bank->node, 0, sizeof(bank->node));
    bank->data = data;
    bank->params[0] = 0.0f;
    bank->params[1] = 0.0f;
    bank->params[2] = 0.0f;
    bank->params[3] = 0.0f;
    bank->params[4] = 0.0f;
    bank->params[5] = 0.0f;
    bank->params[6] = 1.0f;
    bank->params[7] = 1.0f;
    bank->params[8] = 1.0f;
    bank->params[9] = 1.0f;
    bank->flags = 0;
    bank->renderMask = 0;
    bank->token = 0;
    bank->engine = 0;
    peBank* b = g_particleBanks;
    if (b != 0) {
        while (b->next != 0) {
            b = b->next;
        }
        b->next = bank;
    } else {
        g_particleBanks = bank;
    }
    bank->next = 0;
    g_currentBank = bank;
    bank->node.f20 = bank->params;
    bank->node.Init(data->emitter);
    bank->maxParticles = _peBankCalculateMaxParticles(data, 4.0f / (f32)GSgfxVideoGetVsyncRate());
    if (bank != 0 && bank->maxParticles > g_maxEmitParams) {
        if (g_emitParams != 0) {
            u32 old = g_particle_debug_stats.emitMem;
            g_particle_debug_stats.total -= old;
            g_particle_debug_stats.emitMem = 0;
            if (g_emitParams != 0) {
#ifdef __MWERKS__
                operator delete[]((u8*)g_emitParams - 0x10);
#else
                delete[] g_emitParams;
#endif
            }
        }
        u16 maximum = bank->maxParticles;
        g_maxEmitParams = ((maximum + 9) / 10) * 10;
        g_emitParamsBank = bank;
        g_emitParams = (GC_NEW_NOTE(sizeof(_EmitParams) * (g_maxEmitParams), 72 * (g_maxEmitParams) + 16) new _EmitParams[g_maxEmitParams]);
        g_particle_debug_stats.emitMem += g_maxEmitParams * sizeof(_EmitParams);
        g_particle_debug_stats.total += g_maxEmitParams * sizeof(_EmitParams);
    }
    return bank;
}

void peBankFreeFile(_gpdHeader* fileData) {
    gc_ptr32(GStexture)* textures;
    u32 index;
    u32 textureCount;
    u16 shape;
    u32 size;
    char* bankData;
    _gpdResourceItem* resource;
    _gpdHeader* file;
    u32 resourceCount;
    file = fileData;
    if (file->magic != 0x1F056DA || file->version != 0x30002) return;
    if (file->refCount) return;
    bankData = (char*)file + 0x10;
    bankData += file->count * sizeof(_gpdResourceItem);
    _peFreeInternalBankData((_particleData*)bankData);
    resource = file->items;
    resourceCount = file->count;
    while (resourceCount) {
        if ((resource->flags & 0x40) == 0x40) {
            switch (resource->type) {
            case 0:
                GStextureFree((GStexture*)resource->data);
                break;
            case 3:
                shape = (s32)(u32)resource->data - 1;
                size = shapeGetUsedMemorySize(shape);
                g_particle_debug_stats.shapeMem -= size;
                g_particle_debug_stats.total -= size;
                shapeRelease(shape);
                break;
            case 2:
                textureCount = ((gc_be32*)resource->data)[0];
                textures = (gc_ptr32(GStexture)*)((gc_be32*)resource->data + 1);
                for (index = 0; index < textureCount; index++, textures++) {
                    if (*textures) GStextureFree(*textures);
                }
                break;
            }
        }
        resource++;
        resourceCount--;
    }
}

_gpdHeader* peBankLoadFile(_gpdHeader* fileData) {
    char* data = (char*)fileData;
    _gpdHeader* file = (_gpdHeader*)data;
    const char* base = data;
    data += 0x10;
    _gpdResourceItem* resources = (_gpdResourceItem*)data;
    data += file->count * sizeof(_gpdResourceItem);
    if (_peConvertFileData(file, resources, (_particleData*)data, base)) {
        return file;
    }
    return 0;
}

}

static inline u16 _peBankCalculateMaxParticles(_particleData* data, f32 scale) {
    if (data->type != 0) {
        return 0;
    }
    _peEmitter* e = data->emitter;
    f32 v = GC_FUSED(e->range, GSrandf()) + e->base;
    u16 n;
    if (e->mode <= 0.00001f) {
        n = GScast_float_to_u16(0.5f + v);
    } else {
        v *= scale;
        n = GScast_float_to_u16(0.5f + v);
    }
    if (n == 0) {
        n = 1;
    }
    for (_particleData* c = e->children; c != 0; c = c->next) {
        u16 m = _peBankCalculateMaxParticles(c, scale);
        if (m > n) {
            n = m;
        }
    }
    if (n > 1000) {
        n = 1000;
    }
    return n;
}

static void _peFreeInternalBankData(_particleData* data) {
    void* p = data->emitter;
    if (p == 0) {
        return;
    }
    switch (data->type) {
    case 0:
        if (p == 0) {
            break;
        }
        for (_particleData* c = ((_peEmitter*)p)->children; c != 0; c = c->next) {
            _peFreeInternalBankData(c);
        }
        break;
    case 2: {
        _peModelData* m = (_peModelData*)p;
        if (m == 0 || (m->flags & 0x40) || m->jobj == 0) {
            return;
        }
        HSD_JObjUnref(m->jobj);
        return;
    }
    case 4: {
        _peDataBlock* b = (_peDataBlock*)p;
        if (b->buf78 != 0) {
            g_particle_debug_stats.bankMem -= 0x80;
            g_particle_debug_stats.total -= 0x80;
            __dl__FPv(b->buf78);
            b->buf78 = 0;
        }
        if (b->buf7c != 0) {
            g_particle_debug_stats.bankMem -= 0x80;
            g_particle_debug_stats.total -= 0x80;
            __dl__FPv(b->buf7c);
            b->buf7c = 0;
        }
        break;
    }
    }
}

#ifdef __MWERKS__
#define PB_VOIDP(x) ((const void*)(x))
#else
#define PB_VOIDP(x) ((const void*)(uintptr_t)(u32)(x))
#endif
static inline bool isOffset(const void* v) {
    return v && (u32)v < 0x80000000;
}

#define PF(p, off) (*(gc_be32*)((u8*)(p) + (off)))

static inline void fix(gc_be32* slot, u32 base) {
    u32 v = *slot;
    *slot = isOffset((const void*)v) ? v + base : v;
}

struct _peT1 {
    gc_be32 flags;
    u8 p4[0x40];
    union {
        struct {
            gc_bef32 a, b, c, d;
        } f;
        gc_bes16 s[4];
    } q;
    gc_bes32 res;
};

struct _peT6 {
    gc_be32 flags;
    u8 p4[0x18];
    gc_bes32 res;
};

struct _peT3 {
    u8 p0[0x60];
    gc_bes32 res;
};

struct _peT2 {
    gc_be32 flags;
    u8 p4[0x48];
    gc_bes32 res;
    gc_bef32 endFrame;
    gc_bef32 frame;
};

struct _peT4 {
    gc_be32 flags;
    u8 p4[0x68];
    u8 color[4];
    gc_bef32 shine;
    gc_bes32 res;
    gc_ptr32(GSgfxLight) diff;
    gc_ptr32(GSgfxLight) spec;
};

static bool _peConvertFileData(_gpdHeader* h, _gpdResourceItem* items, _particleData* data, const char* name) {
    if (h->magic != 0x1F056DA || h->version != 0x30002) {
        return false;
    }
    if (h->refCount != 0) {
        return true;
    }
    u32 n = h->count;
    u32 m = h->dataCount;
    _gpdResourceItem* it = items;
    HSD_JObj* jobj;
    u32 id;
    gc_be32* e;
    for (; n != 0; it++, n--) {
        it->data = PC_PTR(void*, isOffset(it->data) ? (u32)it->data + (u32)name : (u32)it->data);
        it->flags &= ~0x40;
        switch (it->type) {
        case 0: {
            GStexture* tex = GStextureLoad((GStexture*)it->data);
            if (tex != 0) {
                it->flags |= 0x40;
            }
            it->data = tex;
            break;
        }
        case 1: {
            HSD_Archive archive;
            u8 f = it->flags;
            HSD_ArchiveParse(&archive, (u8*)it->data, (it->size << 5) - (f & 0x17));
            void* addr = HSD_ArchiveGetPublicAddress(&archive, gpdSceneDataSymbol);
            if (addr != 0) {
                it->flags |= 0x40;
            }
            it->data = addr;
            break;
        }
        case 2: {
            if (it->data == 0) {
                break;
            }
            gc_be32* arr = (gc_be32*)it->data;
            u32 cnt = arr[0];
            e = arr + 1;
            u32 i = 0;
            for (; i < cnt; i++, e++) {
                *e = isOffset(PB_VOIDP(*e)) ? (u32)*e + (u32)it->data : (u32)*e;
                *e = (u32)GStextureLoad(PC_PTR(GStexture*, (u32)*e));
            }
            it->flags |= 0x40;
            break;
        }
        case 3: {
            u16 idx = shapeGenerateIndex() + 1;
            if (idx != 0) {
                id = idx - 1;
                if (shapeLoad(id, it->data)) {
                    u32 mem = shapeGetUsedMemorySize(id);
                    g_particle_debug_stats.shapeMem += mem;
                    g_particle_debug_stats.total += mem;
                    it->flags |= 0x40;
                } else {
                    idx = 0;
                }
            }
            it->data = (void*)(u32)idx;
            break;
        }
        }
    }
    while (m != 0) {
        fix((gc_be32*)&data->emitter, (u32)name);
        fix((gc_be32*)&data->next, (u32)name);
        void* p = data->emitter;
        if (p == 0) {
            data++;
            m--;
            continue;
        }
        switch (data->type) {
        case 0:
            fix(&PF(p, 0x138), (u32)name);
            fix(&PF(p, 0x14), (u32)name);
            fix(&PF(p, 0x130), (u32)name);
            fix(&PF(p, 0x134), (u32)name);
            fix(&PF(p, 0xB8), (u32)name);
            fix(&PF(p, 0xBC), (u32)name);
            fix(&PF(p, 0xC0), (u32)name);
            fix(&PF(p, 0xD0), (u32)name);
            fix(&PF(p, 0xD4), (u32)name);
            fix(&PF(p, 0xD8), (u32)name);
            fix(&PF(p, 0xE8), (u32)name);
            fix(&PF(p, 0xEC), (u32)name);
            fix(&PF(p, 0xF0), (u32)name);
            fix(&PF(p, 0x10C), (u32)name);
            fix(&PF(p, 0x110), (u32)name);
            fix(&PF(p, 0x114), (u32)name);
            fix(&PF(p, 0x124), (u32)name);
            fix(&PF(p, 0x128), (u32)name);
            fix(&PF(p, 0x12C), (u32)name);
            break;
        case 1: {
            _peT1* t = (_peT1*)p;
            u32 k = h->count;
            _gpdResourceItem* r = items;
            for (; k != 0; r++, k--) {
                if (t->res == r->id) {
                    if (r->type == 2) {
                        t->flags |= 0x100000;
                        t->res = ((r->flags & 0x40) == 0x40) ? (s32)(u32)r->data : 0;
                    } else {
                        t->flags &= ~0x100000;
                        t->res = ((r->flags & 0x40) == 0x40) ? (s32)(u32)r->data : 0;
                    }
                    break;
                }
            }
            if (k == 0) {
                t->res = 0;
            }
            fix(&PF(p, 0x34), (u32)name);
            fix(&PF(p, 0x14), (u32)name);
            fix(&PF(p, 0x18), (u32)name);
            fix(&PF(p, 0x38), (u32)name);
            fix(&PF(p, 0x3C), (u32)name);
            if (PF(p, 0x3C) == 0) {
                t->flags &= ~0x2000000;
            }
            fix(&PF(p, 0x40), (u32)name);
            if (!(t->flags & 8)) {
                f32 scale = 1024.0f;
                f32 a = t->q.f.a;
                f32 b = t->q.f.b;
                t->q.s[0] = (s16)(scale * a);
                t->q.s[1] = (s16)(scale * b);
                f32 c = t->q.f.c;
                f32 d = t->q.f.d;
                t->q.s[2] = (s16)(scale * c);
                t->q.s[3] = (s16)(scale * d);
                t->q.f.d = 0.0f;
                t->q.f.c = 0.0f;
                t->flags |= 8;
            }
            break;
        }
        case 6: {
            _peT6* t = (_peT6*)p;
            u32 k = h->count;
            _gpdResourceItem* r = items;
            for (; k != 0; r++, k--) {
                if (t->res == r->id) {
                    if (r->type == 2) {
                        t->flags |= 0x400;
                        if (t->flags & 0x2000) {
                            t->flags &= ~0x40000;
                        }
                        t->res = ((r->flags & 0x40) == 0x40) ? (s32)(u32)r->data : 0;
                    } else {
                        t->flags &= ~0x400;
                        t->res = ((r->flags & 0x40) == 0x40) ? (s32)(u32)r->data : 0;
                    }
                    break;
                }
            }
            if (k == 0) {
                t->res = 0;
            }
            fix(&PF(p, 0x8), (u32)name);
            fix(&PF(p, 0xC), (u32)name);
            if (PF(p, 0xC) == 0) {
                t->flags &= ~0x40000;
            }
            fix(&PF(p, 0x10), (u32)name);
            break;
        }
        case 3: {
            _peT3* t = (_peT3*)p;
            u32 k = h->count;
            _gpdResourceItem* r = items;
            for (; k != 0; r++, k--) {
                if (t->res == r->id) {
                    t->res = ((r->flags & 0x40) == 0x40) ? (s32)(u32)r->data : 0;
                    break;
                }
            }
            if (k == 0) {
                t->res = 0;
            }
            fix(&PF(p, 0x30), (u32)name);
            fix(&PF(p, 0x14), (u32)name);
            fix(&PF(p, 0x18), (u32)name);
            fix(&PF(p, 0x34), (u32)name);
            break;
        }
        case 2: {
            _peT2* t = (_peT2*)p;
            u32 k = h->count;
            _gpdResourceItem* r = items;
            for (; k != 0; r++, k--) {
                if (t->res == r->id) {
                    if ((t->flags & 0x40) && r->type == 3) {
                        t->res = ((r->flags & 0x40) == 0x40) ? (s32)(u32)r->data : 0;
                        break;
                    }
                    if (r->type == 1) {
                        void* d = ((r->flags & 0x40) == 0x40) ? (void*)r->data : 0;
                        if (d == 0) {
                            break;
                        }
#ifdef __MWERKS__
                        u32** scene = (u32**)**(u32**)d;
#define PE_SCENE(k) ((void*)scene[k])
#define PE_FIRST(p) (*(void**)(p))
#else

                        u8* scene = (u8*)PC_PTR(void*, gc_rd32((const u8*)PC_PTR(void*, gc_rd32((const u8*)d))));
#define PE_SCENE(k) PC_PTR(void*, gc_rd32(scene + 4 * (k)))
#define PE_FIRST(p) PC_PTR(void*, gc_rd32((const u8*)(p)))
#endif
                        jobj = HSD_JObjLoadJoint((HSD_Joint*)PE_SCENE(0));
                        if (jobj != 0) {
                            t->res = (GCsptr)jobj;
                            t->frame = 0.0f;
                            t->endFrame = 0.0f;
                            void* a = 0;
                            void* b = 0;
                            void* c = 0;
                            if (PE_SCENE(1) != 0) {
                                a = PE_FIRST(PE_SCENE(1));
                            }
                            if (PE_SCENE(2) != 0) {
                                b = PE_FIRST(PE_SCENE(2));
                            }
                            if (PE_SCENE(3) != 0) {
                                c = PE_FIRST(PE_SCENE(3));
                            }
#undef PE_SCENE
#undef PE_FIRST
                            HSD_JObjAddAnimAll(jobj, a, b, c);
                            if (t->flags & 4) {
                                HSD_ForeachAnim(jobj, 6, 0xFFFF, (void*)HSD_AObjSetFlags, 3, 0x20000000);
                            } else {
                                HSD_ForeachAnim(jobj, 6, 0xFFFF, (void*)HSD_AObjClearFlags, 3, 0x20000000);
                            }
                            HSD_ForeachAnim(jobj, 6, 0xFFFF, (void*)HSD_AObjSetRate, 1, 0.0);
                            HSD_ForeachAnim(jobj, 6, 0xFFFF, (void*)_modelGetEndFrame, 2, &t->endFrame);
                            HSD_JObjReqAnimAll(jobj, 0.0f);
                            HSD_JObjAnimAll(jobj);
                            t->endFrame = t->endFrame / 60.0f;
                        } else {
                            t->res = 0;
                        }
                        break;
                    }
                    t->res = 0;
                    break;
                }
            }
            if (k == 0) {
                t->res = 0;
            }
            fix(&PF(p, 0x34), (u32)name);
            fix(&PF(p, 0x38), (u32)name);
            fix(&PF(p, 0x3C), (u32)name);
            fix(&PF(p, 0x40), (u32)name);
            fix(&PF(p, 0x44), (u32)name);
            fix(&PF(p, 0x48), (u32)name);
            break;
        }
        case 4: {
            _peT4* t = (_peT4*)p;
            u32 k = h->count;
            _gpdResourceItem* r = items;
            for (; k != 0; r++, k--) {
                if (t->res == r->id) {
                    t->res = ((r->flags & 0x40) == 0x40) ? (s32)(u32)r->data : 0;
                    break;
                }
            }
            if (k == 0) {
                t->res = 0;
            }
            fix(&PF(p, 0x4C), (u32)name);
            fix(&PF(p, 0x50), (u32)name);
            fix(&PF(p, 0x34), (u32)name);
            fix(&PF(p, 0x38), (u32)name);
            fix(&PF(p, 0x3C), (u32)name);
            fix(&PF(p, 0x40), (u32)name);
            fix(&PF(p, 0x44), (u32)name);
            fix(&PF(p, 0x48), (u32)name);
            if (t->flags & 0x200) {
                GSgfxLight* l = new GSgfxLight;
                if (l != 0) {
                    g_particle_debug_stats.bankMem += 0x80;
                    g_particle_debug_stats.total += 0x80;
                    l->MakeDiff((GSgfxColAu8*)t->color, &zeroVector, false);
                    t->diff = l;
                    if (t->flags & 0x400) {
                        l = new GSgfxLight;
                        if (l != 0) {
                            g_particle_debug_stats.bankMem += 0x80;
                            g_particle_debug_stats.total += 0x80;
                            l->MakeSpec((GSgfxColAu8*)t->color, &zAxisVector, t->shine, 0);
                            t->spec = l;
                        } else {
                            t->flags &= ~0x400;
                        }
                    }
                } else {
                    t->flags &= ~0x600;
                }
            }
            break;
        }
        }
        data++;
        m--;
    }
    return true;
}
