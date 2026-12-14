#pragma pool_strings off
#include <dolphin/types.h>
#include <game/gcptr.h>
#include <game/gcdata.h>

struct THPHeader {
    char magic[4];
    u32 version;
    u32 bufSize;
    u32 audioMaxSamples;
    f32 frameRate;
    u32 numFrames;
    u32 firstFrameSize;
    u32 movieDataSize;
    u32 compInfoDataOffsets;
    u32 offsetDataOffsets;
    u32 movieDataOffsets;
    u32 finalFrameDataOffsets;
};

struct THPFrameCompInfo {
    u32 numComponents;
    u8 frameComp[16];
};

struct THPVideoInfo {
    u32 xSize;
    u32 ySize;
    u32 videoType;
};

struct THPAudioInfo {
    u32 sndChannels;
    u32 sndFrequency;
    u32 sndNumSamples;
    u32 sndNumTracks;
};

struct THPReadBuffer {
    u8* ptr;
    s32 frameNumber;
    u8 isValid;
    u8 b9;
    u8 bA;
    s32 f0C;
};

struct THPTextureSet {
    u8* ytexture;
    u8* utexture;
    u8* vtexture;
    s32 frameNumber;
    u8 isValid;
    u8 used;
};

struct THPAudioBuffer {
    s16* buffer;
    s16* curPtr;
    u32 validSample;
    u8 pad;
};

struct THPPlayer {
    THPHeader header;
    THPFrameCompInfo compInfo;
    THPVideoInfo videoInfo;
    THPAudioInfo audioInfo;
    u8 cache[0x8000];
    s32 open;
    s32 f8064;
    s32 f8068;
    s32 f806C;
    s32 f8070;
    u8* thpWork;
    u8 state;
    u8 internalState;
    u8 playFlag;
    u8 audioExist;
    s32 dvdError;
    s32 videoError;
    u8 onMemory;
    u8 f8085;
    u8 paused;
    u8 visible;
    u8* movieData;
    s32 initOffset;
    s32 initReadSize;
    s32 initReadFrame;
    s64 retraceCount;
    s32 prevCount;
    s32 curCount;
    s32 videoDecodeCount;
    s32 curAudioTrack;
    s32 curVideoNumber;
    s32 curAudioNumber;
    s16 f80B8;
    s16 f80BA;
    THPTextureSet* dispTextureSet;
    THPAudioBuffer* playAudioBuffer;
    THPReadBuffer readBuffer[10];
    s32 f8164;
    s32 f8168;
    s32 f816C;
    THPTextureSet textureSet[3];
    s32 f81AC;
    u32 textureSetIndex;
    THPAudioBuffer audioBuffer[6];
    s32 f8214;
    s32 f8218;
    s32 sndStream0;
    s32 sndStream1;
    s16* audioWork0;
    s16* audioWork1;
    u8 f822C[4];
#ifdef __MWERKS__
    u8 f8230[0x50];
#else
    u64 f8230[10];
#endif
};

struct __GSmovieStreaming {
    s32 state;
    struct GStexture* tex;
    u32 id;
    u16 x;
    u16 y;
    void* mem;
    u8 f14;
    u8 f15;
    u8 loop;
    u8 startOffset;
    u16 token;
    u8 f1A;
    THPPlayer* player;
};

enum GSgfxLayerPass {
    GS_GFX_LAYER_PASS_0
};

enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <game/gsgfxlayer.h>
#include <game/ppcops.h>

struct GSgfxLayer : public GSgfxLayerData {
    void textureCopy(GSgfxLayerPass pass, struct GStexture* texture, bool clear, u8* clearColor, bool, bool, bool);
};

enum GSgfxLayerOffset {};

struct GSgfxRenderModule {
    void (*init)(void* user);
    void (*preUpdate)(f32 dt);
    void (*render)(GSgfxLayer* layer, GSgfxLayerPass pass);
    void (*renderFast)(void);
    void (*postUpdate)(f32 dt);
    void (*frameUpdate)(void);
    u32 unk18;
};

class GSgfxLayerConfig {
public:
    static void Remove(GSgfxLayerID id);
    static GSgfxLayerID Add(char* name, u32 width, u32 height, u32 count, GSgfxLayerType type, bool clearColor,
                            bool clearAlpha, bool clearDepth, GSgfxLayerID relative, GSgfxLayerOffset offset);
};

extern "C" {
u8 GSfsysCancel(u32 id);
s32 GSfsysReadStreaming(u32 id);
u32 GSfsysStreamGetCacheSize(void);
s32 GSfsysStreamGetData(u32 gid, u32 id, GCuptr dst, u32 size, u32 offset, void (*callback)(s32, void*, s32), void* arg, GCuptr c);
void GSfsysStreamSetLoopFlag(u32 gid, u32 id, u8 flag);
int GSgappCreate(s32 type, u8 priority, void* arg, void (*func)());
void GSgappSetName(int id, const char* name);
void GSgfxTokenWaitForClearAndReset(u16* tokenPtr);
void GSgfxVideoGetEFBSize(u16* w, u16* h);
void* GSmemAllocAlignFromEnd(u32 size, int align);
void GSmemFree(void* ptr);
void GSscratchSetValid();
void GSscratchSetInvalid();
void GSthreadSwitch(void);
int THPInit(void);
void THPGXRestore(void);
void THPGXSetRenderLayer(GSgfxLayer* layer);
void THPGXYuv2RgbSetup(void);
s16 THPGXYuv2RgbDraw(u8* y, u8* u, u8* v, s16 x, s16 yy, s16 texW, s16 texH, s16 polyW, s16 polyH);
u32 VIGetNextField(void);
u32 VIGetTvFormat(void);
u32 OSGetTick(void);
void DCInvalidateRange(void* addr, u32 nBytes);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32 level);
void* memset(void* dst, int val, u32 n);
void (*GSgfxVideoSetVSyncCallback(void (*func)(void)))(void);
s32 GSmovieGetStatus(u32 id);
void GSmovieStop(u32 id);
}
void GSgfxRenderWaitForDrawComplete();
void GSgfxRenderModuleRegister(u8 priority, GSgfxRenderModule* module, void* user);

extern "C" {
void _movieStreamDecode(__GSmovieStreaming* s);
void _movieStreamPrepareGetData(__GSmovieStreaming* s);
void _StreamQuit(__GSmovieStreaming* s);
u8 _StreamPlay(__GSmovieStreaming* s);
void _StreamInit(__GSmovieStreaming* s);
void _StreamInitFillStreamBuffer(__GSmovieStreaming* s);
}

static u8 _initFlag;
static int _movieDaemonHDL;
static u32 _maxStreaming;
static __GSmovieStreaming* _movieStreaming;
static __GSmovieStreaming* _activeMovieStreaming;
static u8 _movieValidScratch;
static void (*OldVIPostCallback)(void);
static u8 _readWaitFlag;
static GCsptr _readAddr;
static u32 _readOffset;
static u32 _readBytes;
static s32 _movieLayerUseCount;
static s32 _movieLayerID = -1;

static void _movieDaemon();
static inline void _movieReleaseTextureSets(THPPlayer* p) {
    u32 i;
    for (i = 0; i < 3; i++) {
        if (p->textureSet[i].used == 1) {
            p->textureSet[i].used = 0;
            p->textureSet[i].isValid = 0;
        }
    }
}

static void _movieBeforeRender(f32 dt);
static void _movieRender(GSgfxLayer* layer, GSgfxLayerPass pass);
static u8 _THPPlayerSetBuffer(__GSmovieStreaming* s);
static void _movieStreamTHPPlayerPrepareGetDataCallback(s32, void* arg, s32);
static void _PlayControl(u32);

static inline __GSmovieStreaming* _movieGetStream(u32 id) {
    __GSmovieStreaming* s;
    u32 i;
    for (i = 0; i < _maxStreaming; i++) {
        s = &_movieStreaming[i];
        if (s->state != 0 && id == s->id) {
            return s;
        }
    }
    return 0;
}

static inline __GSmovieStreaming* _movieSearchStream(u32 id) {
    u32 i;
    for (i = 0; i < _maxStreaming; i++) {
        if (_movieStreaming[i].state != 0 && id == _movieStreaming[i].id) {
            return &_movieStreaming[i];
        }
    }
    return 0;
}

static inline __GSmovieStreaming* _movieFindActive(u32 id) {
    if (_initFlag == 0) {
        return 0;
    }
    return _movieGetStream(id);
}

static inline bool _movieIsActive(u32 id) {
    if (_initFlag == 0) {
        return false;
    }
    if (_movieSearchStream(id) == 0) {
        return false;
    }
    return true;
}

static inline void _movieFreeStream(__GSmovieStreaming* s) {
    s32 level = OSDisableInterrupts();
    s->state = 0;
    s->id = 0;
    if (s->player != 0) {
        GSmemFree(s->player);
        s->player = 0;
    }
    OSRestoreInterrupts(level);
}

static inline __GSmovieStreaming* _movieGetNewStream() {
    s32 level = OSDisableInterrupts();
    __GSmovieStreaming* s = 0;
    u32 i;
    for (i = 0; i < _maxStreaming; i++) {
        s = &_movieStreaming[i];
        if (s->state == 0) {
            s->player = (THPPlayer*)GSmemAllocAlignFromEnd(GC_SIZE(sizeof(THPPlayer), 33408), 0x20);
            if (s->player == 0) {
                s = 0;
            } else {
                s->state = 1;
            }
            break;
        }
    }
    OSRestoreInterrupts(level);
    return s;
}

static inline bool _movieStreamInit(u32 id) {
    return (u8)GSfsysReadStreaming(id) != 0;
}

static inline void _movieLayerDecrementUse() {
    if (--_movieLayerUseCount == 0) {
        GSgfxLayerConfig::Remove((GSgfxLayerID)_movieLayerID);
        _movieLayerID = -1;
    }
}

static inline void _movieLayerIncrementUse() {
    if (_movieLayerUseCount == 0) {
        _movieLayerID = GSgfxLayerConfig::Add("movie", 0x2000, 0, 4, (GSgfxLayerType)0, false, false, false,
                                              (GSgfxLayerID)-1, (GSgfxLayerOffset)3);
    }
    _movieLayerUseCount++;
}

static inline bool _movieReadStart(__GSmovieStreaming* s) {
    s32 level = OSDisableInterrupts();
    bool started;
    if ((u8)GSfsysStreamGetData(s->id, 0, _readAddr, 0x8000, _readOffset,
                                _movieStreamTHPPlayerPrepareGetDataCallback, s, 0) == 1) {
        _readWaitFlag = 0;
        started = true;
    } else {
        started = false;
    }
    OSRestoreInterrupts(level);
    return started;
}

static inline void _movieStop(u32 id) {
    if (_initFlag != 0) {
        __GSmovieStreaming* s = _movieGetStream(id);
        if (s != 0) {
            THPPlayer* p;
            GSgfxRenderWaitForDrawComplete();
            if (s->tex != 0) {
                _movieLayerDecrementUse();
            }
            GSfsysCancel(s->id);
            p = s->player;
            if (p->state != 0) {
                p->internalState = 0;
                p->state = 0;
                if (p->audioExist != 0) {
                    _StreamQuit(s);
                }
                p->dvdError = 0;
                p->videoError = 0;
            }
            GSmemFree(s->mem);
            if (s == _activeMovieStreaming) {
                _activeMovieStreaming = 0;
            }
            _movieFreeStream(s);
            if (_movieValidScratch == 1) {
                bool any = false;
                u32 i;
                for (i = 0; i < _maxStreaming; i++) {
                    if (_movieStreaming[i].state != 0) {
                        any = true;
                    }
                }
                if (!any) {
                    GSscratchSetValid();
                    _movieValidScratch = 0;
                    GSgfxVideoSetVSyncCallback(OldVIPostCallback);
                    OldVIPostCallback = 0;
                }
            }
        }
    }
}

extern "C" {

static inline bool _movieStreamingInit(void) {
    _maxStreaming = 4;
    _movieStreaming = (__GSmovieStreaming*)GSmemAllocAlignFromEnd(GC_SIZE(_maxStreaming * sizeof(__GSmovieStreaming), _maxStreaming * 32), 0x20);
    if (_movieStreaming == 0) {
        return false;
    }
    __GSmovieStreaming* s;
    u32 i;
    for (i = 0; i < _maxStreaming; i++) {
        s = &_movieStreaming[i];
        s->id = 0;
        s->state = 0;
        s->player = 0;
    }
    return true;
}

void GSmovieInit(void) {
    GSgfxRenderModule module = {0, _movieBeforeRender, _movieRender, 0, 0, 0, 0xB29A48E1};
    if (_initFlag != 1) {
        if (_movieStreamingInit()) {
            _movieDaemonHDL = GSgappCreate(1, 0x1E, 0, _movieDaemon);
            GSgappSetName(_movieDaemonHDL, "GSmovieDaemon");
            _activeMovieStreaming = 0;
            _movieValidScratch = 0;
            GSgfxRenderModuleRegister(8, &module, 0);
            _initFlag = 1;
        }
    }
}

void GSmoviePlay(u32 id, s8 onMemory, s8 loop, struct GStexture* tex) {
    if (_initFlag != 0) {
        s32 status = GSmovieGetStatus(id);
        switch (status) {
        case 2:
            if (_initFlag != 0) {
                __GSmovieStreaming* s = _movieGetStream(id);
                if (s != 0) {
                    s->player->paused = 0;
                }
            }
            break;
        case 1:
            break;
        default:
            {
            __GSmovieStreaming* s = _movieGetNewStream();
            if (s != 0) {
                THPPlayer* p;
                s->state = 1;
                s->tex = tex;
                s->id = id;
                s->mem = 0;
                s->f14 = 0;
                s->f15 = 1;
                s->loop = loop;
                s->startOffset = 0;
                s->token = 0;
                s->f1A = 0;
                p = s->player;
                memset(&p->videoInfo, 0, sizeof(THPVideoInfo));
                memset(&p->audioInfo, 0, sizeof(THPAudioInfo));
                p->open = 1;
                p->f8064 = 0;
                p->f8068 = 0;
                p->f806C = 0;
                p->f8070 = 0;
                p->thpWork = 0;
                p->state = 0;
                p->internalState = 0;
                p->playFlag = 0;
                p->audioExist = 0;
                p->dvdError = 0;
                p->videoError = 0;
                p->onMemory = onMemory;
                p->f8085 = 0;
                p->paused = 0;
                p->visible = 1;
                p->movieData = 0;
                p->initOffset = 0;
                p->initReadSize = 0;
                p->initReadFrame = 0;
                p->retraceCount = 0;
                p->prevCount = 0;
                p->curCount = 0;
                p->videoDecodeCount = 0;
                p->curAudioTrack = 0;
                p->curVideoNumber = 0;
                p->curAudioNumber = 0;
                p->f80B8 = 0;
                p->f80BA = 0;
                p->dispTextureSet = 0;
                p->playAudioBuffer = 0;
                p->f8164 = 0;
                p->f8168 = 0;
                p->f816C = 0;
                p->f81AC = 0;
                p->textureSetIndex = 0;
                p->f8214 = 0;
                p->f8218 = 0;
                p->sndStream0 = -1;
                p->sndStream1 = -1;
                p->audioWork0 = 0;
                p->audioWork1 = 0;
                memset(p->f8230, 0, 0x48);
                if (!_movieStreamInit(id)) {
                    _movieFreeStream(s);
                }
                if (s->tex != 0) {
                    _movieLayerIncrementUse();
                }
            }
            }
        }
    }
}

s32 GSmoviePlayCheck(u32 id) {
    __GSmovieStreaming* s;
    if (_initFlag == 0) {
        return 0;
    }
    s = _movieGetStream(id);
    if (s == 0) {
        return 0;
    }
    return 1;
}

s32 GSmovieGetStatus(u32 id) {
    __GSmovieStreaming* s;
    if (_initFlag == 0) {
        return -2;
    }
    s = _movieGetStream(id);
    if (s == 0) {
        return -1;
    }
    THPPlayer* p = s->player;
    if (p->paused == 1) {
        return 2;
    }
    switch (p->state) {
    case 5:
        return -2;
    case 3:
        return 0;
    default:
    case 4:
        return 1;
    }
}
}

extern "C" void GSmoviePlayWait(u32 id) {
    if (_initFlag != 0) {
        while (1) {
            __GSmovieStreaming* s = _movieGetStream(id);
            if (s == 0) {
                break;
            }
            switch (s->state) {
            case 0:
            case 9:
            case 10:
            case 11:
                return;
            }
            GSthreadSwitch();
        }
    }
}

extern "C" void GSmovieStop(u32 id) {
    if (_initFlag != 0) {
        __GSmovieStreaming* s = _movieGetStream(id);
        if (s != 0) {
            THPPlayer* p;
            GSgfxRenderWaitForDrawComplete();
            if (s->tex != 0) {
                _movieLayerDecrementUse();
            }
            GSfsysCancel(s->id);
            p = s->player;
            if (p->state != 0) {
                p->internalState = 0;
                p->state = 0;
                if (p->audioExist != 0) {
                    _StreamQuit(s);
                }
                p->dvdError = 0;
                p->videoError = 0;
            }
            GSmemFree(s->mem);
            if (s == _activeMovieStreaming) {
                _activeMovieStreaming = 0;
            }
            _movieFreeStream(s);
            if (_movieValidScratch == 1) {
                bool any = false;
                u32 i;
                for (i = 0; i < _maxStreaming; i++) {
                    if (_movieStreaming[i].state != 0) {
                        any = true;
                    }
                }
                if (!any) {
                    GSscratchSetValid();
                    _movieValidScratch = 0;
                    GSgfxVideoSetVSyncCallback(OldVIPostCallback);
                    OldVIPostCallback = 0;
                }
            }
        }
    }
}

static inline void _moviePauseSet(u32 id, u8 v) {
    if (_initFlag != 0) {
        __GSmovieStreaming* t = _movieSearchStream(id);
        if (t != 0) {
            t->player->paused = v;
        }
    }
}

extern "C" void GSmovieAllPause(void) {
    u32 i;
    for (i = 0; i < _maxStreaming; i++) {
        __GSmovieStreaming* s = &_movieStreaming[i];
        if (s->state != 0) {
            _moviePauseSet(s->id, 1);
        }
    }
}

extern "C" void GSmovieAllContinue(void) {
    u32 i;
    for (i = 0; i < _maxStreaming; i++) {
        __GSmovieStreaming* s = &_movieStreaming[i];
        if (s->state != 0) {
            _moviePauseSet(s->id, 0);
        }
    }
}

static void _movieRender(GSgfxLayer* layer, GSgfxLayerPass pass) {
    if (pass == 0) {
        __GSmovieStreaming* s;
        u32 i;
        for (i = 0; i < _maxStreaming; i++) {
            s = &_movieStreaming[i];
            if (s->state != 0) {
                THPPlayer* p = s->player;
                if (p->visible != 0) {
                    if (s->tex == 0) {
                        if ((*(s32*)&layer->id) != 2) {
                            continue;
                        }
                    } else if (_movieLayerID != (*(s32*)&layer->id)) {
                        continue;
                    }
                    if (p->state != 0 && p->dispTextureSet != 0) {
                        THPTextureSet* t;
                        THPGXSetRenderLayer(layer);
                        THPGXYuv2RgbSetup();
                        t = p->dispTextureSet;
                        s->token = THPGXYuv2RgbDraw(t->ytexture, t->utexture, t->vtexture, s->x, s->y,
                                                    (s16)p->videoInfo.xSize, (s16)p->videoInfo.ySize,
                                                    (s16)p->videoInfo.xSize, (s16)p->videoInfo.ySize);
                        THPGXRestore();
                    }
                    if (s->tex != 0) {
                        layer->textureCopy(pass, s->tex, false, 0, true, true, true);
                    }
                }
            }
        }
    }
}

static inline THPPlayer * movieStreamPlayer(__GSmovieStreaming * p) { return p->player; }

static void _movieBeforeRender(f32 dt) {
    __GSmovieStreaming* s;
    u8 any = 0;
    u32 i;
    for (i = 0; i < _maxStreaming; i++) {
        s = &_movieStreaming[i];
        if (s->state != 0) {
            if (_movieIsActive(s->id)) {
                any = 1;
                switch (s->player->state) {
                case 4:
                    break;
                case 3:
                case 5:
                    s->state = 10;
                    break;
                }
            }
        }
    }
    if (any == 1) {
        for (i = 0; i < _maxStreaming; i++) {
            __GSmovieStreaming* s = &_movieStreaming[i];
            if (s->state != 0) {
                THPPlayer* p = movieStreamPlayer(s);
                GSgfxTokenWaitForClearAndReset(&s->token);
                _movieReleaseTextureSets(p);
            }
        }
    }
}

extern "C" void* GSmovieStreamPreFunc(u32 id) {
    __GSmovieStreaming* s;
    if (_initFlag == 0) {
        return 0;
    }
    s = _movieGetStream(id);
    if (s == 0) {
        return 0;
    }
    return s->player;
}

#ifndef __MWERKS__
static void _movieHeaderToNative(THPPlayer* p) {
    u8* h = (u8*)p;
    u32 o;
    for (o = 0x04; o < 0x34; o += 4) {
        GC_FIX32(*(u32*)(h + o));
    }
    for (o = 0x44; o < 0x60; o += 4) {
        GC_FIX32(*(u32*)(h + o));
    }
}
#endif

extern "C" void GSmovieStreamPostFunc(u32 id, u32 fileId) {
    if (_initFlag != 0) {
        __GSmovieStreaming* s = _movieGetStream(id);
        if (s != 0) {
#ifndef __MWERKS__
            _movieHeaderToNative(s->player);
#endif
            s->state = 3;
            GSfsysStreamSetLoopFlag(id, fileId, s->loop);
        }
    }
}

static inline bool _movieStreamCheckComponents(__GSmovieStreaming* s) {
    u32 i;
    THPPlayer* p = s->player;
    p->audioExist = 0;
    for (i = 0; i < p->compInfo.numComponents; i++) {
        switch (p->compInfo.frameComp[i]) {
        case 0:
            break;
        case 1:
            p->audioExist = 1;
            break;
        default:
            return false;
        }
    }
    p->state = p->internalState = 0;
    p->playFlag = 0;
    return true;
}

static inline u32 _THPPlayerCalcNeedMemory(__GSmovieStreaming* s) {
    u32 size;
    THPPlayer* p = s->player;
    if (p->onMemory != 0) {
        size = (p->header.movieDataSize + 0x1F) & ~0x1F;
    } else {
        size = 0;
    }
    size += ((p->header.bufSize + 0x1F) & ~0x1F) * 10;
    size += ((p->videoInfo.xSize * p->videoInfo.ySize + 0x1F) & ~0x1F) * 3;
    size += ((p->videoInfo.xSize * p->videoInfo.ySize / 4 + 0x1F) & ~0x1F) * 3;
    size += ((p->videoInfo.xSize * p->videoInfo.ySize / 4 + 0x1F) & ~0x1F) * 3;
    if (p->audioExist != 0) {
        size += ((p->header.audioMaxSamples * 4 + 0x1F) & ~0x1F) * 6;
        size += ((GC_F2U32(0.5f + (f32)(p->audioInfo.sndFrequency * 60) / 1000.0f) + 0x1F) * 2 & ~0x3F) *
                p->audioInfo.sndChannels;
    }
    return size + 0x1000;
}

static inline bool _movieStreamPrepareStart(__GSmovieStreaming* s, bool loop, s32 startOffset) {
    THPPlayer* p = s->player;
    if (p->state == 0) {
        p->initOffset = p->header.movieDataOffsets;
        p->initReadSize = p->header.firstFrameSize;
        p->initReadFrame = 0;
        p->f806C = p->initReadSize;
        if (p->audioExist != 0) {
            if (startOffset < 0 || startOffset >= p->audioInfo.sndNumTracks) {
                return false;
            }
            p->curAudioTrack = startOffset;
        }
        p->playFlag = loop & 1;
        p->videoDecodeCount = 0;
        p->curVideoNumber = -1;
        p->curAudioNumber = 0;
        return true;
    }
    return false;
}

static inline u32 _movieReadState(__GSmovieStreaming* s) {
    THPPlayer* p = s->player;
    if (_readWaitFlag == 0) {
        return 2;
    }
    if (_readBytes >= p->header.movieDataSize) {
        return 1;
    }
    return 0;
}

static inline bool _movieStreamPlay(__GSmovieStreaming* s) {
    THPPlayer* p = s->player;
    if (p->state == 1 || p->state == 4) {
        p->state = 2;
        p->prevCount = 0;
        p->curCount = 0;
        p->retraceCount = -1;
        if (OldVIPostCallback == 0) {
            OldVIPostCallback = GSgfxVideoSetVSyncCallback((void (*)(void))_PlayControl);
        }
        return true;
    }
    return false;
}

static void _movieDaemon() {
    u32 i;
    __GSmovieStreaming* s;
    THPPlayer* p;
    u16 w;
    u16 h;
    for (i = 0; i < _maxStreaming; i++) {
        s = &_movieStreaming[i];
        if (s->state == 0) {
            continue;
        }
        p = s->player;
        if (p->f8085 == 1) {
            p->f8085 = 0;
            _StreamPlay(s);
        }
        _movieStreamPrepareGetData(s);
        switch (s->state) {
        case 3:
            if (p->header.version != 0x11000) {
                _movieStop(s->id);
                break;
            }
            _movieStreamCheckComponents(s);
            s->mem = GSmemAllocAlignFromEnd(_THPPlayerCalcNeedMemory(s), 0x20);
            if (s->mem == 0) {
                _movieStop(s->id);
                break;
            }
            _THPPlayerSetBuffer(s);
            if (p->audioInfo.sndNumTracks != 1) {
#ifdef __MWERKS__
                s->startOffset = OSGetTick() % p->audioInfo.sndNumTracks;
#else
                s->startOffset = p->audioInfo.sndNumTracks != 0 ? OSGetTick() % p->audioInfo.sndNumTracks : OSGetTick();
#endif
            } else {
                s->startOffset = 0;
            }
            if (s->tex == 0) {
                GSgfxVideoGetEFBSize(&w, &h);
                s->x = (w - p->videoInfo.xSize) / 2;
                s->y = (h - p->videoInfo.ySize) / 2;
                if (_activeMovieStreaming == 0) {
                    _activeMovieStreaming = s;
                }
            } else {
                s->x = 0;
                s->y = 0;
            }
            if (_movieValidScratch == 0) {
                GSscratchSetInvalid();
                THPInit();
            }
            _movieValidScratch = 1;
            s->state = 2;
        case 2:
            if (!_movieStreamPrepareStart(s, s->loop == 1, s->startOffset)) {
                s->state = 10;
                break;
            }
            if (p->onMemory != 0) {
                _readWaitFlag = 0;
                _readAddr = (GCsptr)p->movieData;
                _readOffset = 0;
                _readBytes = 0;
                s->state = 6;
            } else {
                s->state = 7;
                break;
            }
        case 6:
            if (_movieReadStart(s) != 1) {
                break;
            }
            s->state = 5;
        case 5:
            switch (_movieReadState(s)) {
            case 0:
                s->state = 6;
                break;
            case 1:
                s->state = 7;
                break;
            case 2:
                break;
            }
            break;
        case 7:
            _movieStreamDecode(s);
            if (s->f14 != 0) {
                p->state = 1;
                p->internalState = 0;
                p->dispTextureSet = 0;
                p->playAudioBuffer = 0;
                if (p->audioExist != 0) {
                    _StreamInit(s);
                    _StreamInitFillStreamBuffer(s);
                }
                _movieStreamPlay(s);
                s->state = 9;
            }
            break;
        case 9:
            _movieStreamDecode(s);
            break;
        case 10:
            s->state = 11;
            _movieStop(s->id);
            break;
        }
    }
}

static inline bool ProperTimingForStart(__GSmovieStreaming* s) {
    u32 t = s->player->videoInfo.videoType;
    if (t & 1) {
        if (VIGetNextField() == 0) {
            return true;
        }
    } else if (t & 2) {
        if (VIGetNextField() == 1) {
            return true;
        }
    } else {
        return true;
    }
    return false;
}

static inline bool ProperTimingForGettingNextFrame(__GSmovieStreaming* s) {
    THPPlayer* p = s->player;
    u32 t = p->videoInfo.videoType;
    if (t & 1) {
        if (VIGetNextField() == 0) {
            return true;
        }
    } else if (t & 2) {
        if (VIGetNextField() == 1) {
            return true;
        }
    } else {
        s32 x = (s32)(100.0f * p->header.frameRate);
        if (VIGetTvFormat() == 1) {
            p->curCount = (s32)((p->retraceCount * x) / 5000);
        } else {
            p->curCount = (s32)((p->retraceCount * x) / 5994);
        }
        if (p->prevCount != p->curCount) {
            p->prevCount = p->curCount;
            return true;
        }
    }
    return false;
}

static inline THPTextureSet* _getNextUseTextureSet(__GSmovieStreaming* s) {
    THPPlayer* p = s->player;
    THPTextureSet* t = &p->textureSet[p->textureSetIndex];
    if (t->isValid == 0 || t->used == 1) {
        return 0;
    }
    p->textureSetIndex++;
    if (p->textureSetIndex >= 3) {
        p->textureSetIndex = 0;
    }
    return t;
}

static void _PlayControlExec(__GSmovieStreaming* s) {
    THPTextureSet* tex;
    THPPlayer* p = s->player;
    if (p->paused != 1) {
        tex = (THPTextureSet*)-1;
        if (p->state == 2) {
            if (p->dvdError != 0 || p->videoError != 0) {
                p->internalState = 5;
                p->state = 5;
                return;
            }
            p->retraceCount++;
            if (p->retraceCount == 0) {
                if (ProperTimingForStart(s)) {
                    if (p->audioExist != 0) {
                        if (p->curVideoNumber - p->curAudioNumber <= 1) {
                            tex = _getNextUseTextureSet(s);
                            p->curVideoNumber++;
                        } else {
                            if (_StreamPlay(s) == 0) {
                                p->internalState = 5;
                                p->state = 5;
                                return;
                            }
                            p->internalState = 2;
                        }
                    } else {
                        tex = _getNextUseTextureSet(s);
                    }
                } else {
                    p->retraceCount = -1;
                }
            } else {
                if (p->audioExist != 0 && p->retraceCount == 1 && p->internalState != 2) {
                    if (_StreamPlay(s) == 0) {
                        p->internalState = 5;
                        p->state = 5;
                        return;
                    }
                    p->internalState = 2;
                }
                if (ProperTimingForGettingNextFrame(s)) {
                    if (p->audioExist != 0) {
                        if (p->curVideoNumber - p->curAudioNumber <= 1) {
                            tex = _getNextUseTextureSet(s);
                            p->curVideoNumber++;
                        }
                    } else {
                        tex = _getNextUseTextureSet(s);
                    }
                }
            }
            if (tex != 0 && tex != (THPTextureSet*)-1) {
                if (p->dispTextureSet != 0) {
                    p->dispTextureSet->used = 1;
                }
                p->dispTextureSet = tex;
            }
            if (!(p->playFlag & 1)) {
                if (p->audioExist != 0) {
                    u32 frames = p->curAudioNumber + p->initReadFrame;
                    if (frames == p->header.numFrames && p->playAudioBuffer == 0) {
                        p->internalState = 3;
                        p->state = 3;
                    }
                } else {
                    u32 n;
                    if (p->dispTextureSet != 0) {
                        n = p->dispTextureSet->frameNumber + p->initReadFrame;
                    } else {
                        n = p->initReadFrame - 1;
                    }
                    if (n == p->header.numFrames - 1 && tex == 0) {
                        p->internalState = 3;
                        p->state = 3;
                    }
                }
            }
        }
    }
}

static void _PlayControl(u32) {
    u32 i;
    if (OldVIPostCallback != 0) {
        OldVIPostCallback();
    }
    for (i = 0; i < _maxStreaming; i++) {
        if (_movieStreaming[i].state != 0) {
            _PlayControlExec(&_movieStreaming[i]);
        }
    }
}

static u8 _THPPlayerSetBuffer(__GSmovieStreaming* s) {
    u8* work;
    THPPlayer* p = s->player;
    if (p->state == 0) {
        int i;
        u32 texSize;
        u32 ySize, uvSize;
        work = (u8*)s->mem;
        if (p->onMemory != 0) {
            p->movieData = work;
            work += p->header.movieDataSize;
        }
        for (i = 0; i < 10; i++) {
            p->readBuffer[i].ptr = work;
            p->readBuffer[i].isValid = 0;
            p->readBuffer[i].b9 = 0;
            if (p->audioExist != 0) {
                p->readBuffer[i].bA = 0;
            } else {
                p->readBuffer[i].bA = 1;
            }
            p->readBuffer[i].f0C = 0;
            work += (p->header.bufSize + 0x1F) & ~0x1F;
        }
        texSize = p->videoInfo.xSize * p->videoInfo.ySize;
        ySize = (texSize + 0x1F) & ~0x1F;
        uvSize = ((texSize >> 2) + 0x1F) & ~0x1F;
        for (i = 0; i < 3; i++) {
            p->textureSet[i].ytexture = work;
            DCInvalidateRange(work, ySize);
            work += ySize;
            p->textureSet[i].utexture = work;
            DCInvalidateRange(work, uvSize);
            work += uvSize;
            p->textureSet[i].vtexture = work;
            DCInvalidateRange(work, uvSize);
            work += uvSize;
            p->textureSet[i].isValid = 0;
            p->textureSet[i].used = 0;
        }
        if (p->audioExist != 0) {
            for (i = 0; i < 6; i++) {
                p->audioBuffer[i].buffer = (s16*)work;
                p->audioBuffer[i].curPtr = (s16*)work;
                p->audioBuffer[i].validSample = 0;
                p->audioBuffer[i].pad = 0;
                work += (p->header.audioMaxSamples * 4 + 0x1F) & ~0x1F;
            }
            p->audioWork0 = (s16*)work;
            work += ((GC_F2U32(0.5f + (f32)(p->audioInfo.sndFrequency * 60) / 1000.0f) + 0x1F) * 2) & ~0x3F;
            if (p->audioInfo.sndChannels == 2) {
                p->audioWork1 = (s16*)work;
                work += ((GC_F2U32(0.5f + (f32)(p->audioInfo.sndFrequency * 60) / 1000.0f) + 0x1F) * 2) & ~0x3F;
            }
        }
        p->thpWork = work;
        return 1;
    }
    return 0;
}

static void _movieStreamTHPPlayerPrepareGetDataCallback(s32, void* arg, s32) {
    __GSmovieStreaming* s = (__GSmovieStreaming*)arg;
    THPPlayer* p = s->player;
    _readOffset += 0x8000;
    if (_readOffset >= p->header.movieDataSize) {
        _readOffset = 0;
    }
    if (_readOffset >= GSfsysStreamGetCacheSize()) {
        _readOffset = 0;
    }
    _readAddr += 0x8000;
    _readBytes += 0x8000;
    if (_readBytes >= p->header.movieDataSize) {
        _readWaitFlag = 1;
    } else {
        bool started = _movieReadStart(s);
        if (!started) {
            _readWaitFlag = 1;
        }
    }
}
