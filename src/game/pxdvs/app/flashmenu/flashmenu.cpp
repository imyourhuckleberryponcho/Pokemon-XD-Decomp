#include <dolphin/types.h>
#include <game/gcptr.h>
#include <game/gcdata.h>
#pragma pool_strings off
#pragma peephole off

enum GSgfxLayerID { GSgfxLayerID0 };
struct tagWINDOW_WORK;
struct tagSPRITE_WORK {
    void* slot0;
    u8 pad4[0x8];
    void* slotC;
    u8 pad10[0x38];
    void* slot48;
    void* slot4C;
    s16 x;
    s16 y;
};

struct _DEFINETEXT;
struct _DEFINESPRITE {
    gc_be16 characterID;
    gc_be16 frameCount;
};
struct _DEFINEFONT2;
struct _PLACEOBJECT2;
struct _SHAPERECORD;
struct FLASHMATRIXF {
    f32 a, b, c, d, tx, ty;
};

struct FLASHMATRIX {
    gc_bes32 a, b, c, d, tx, ty;
};
struct FLASHCXFORM {
    gc_bes16 ra, rb, ga, gb, ba, bb, aa, ab;
};
struct _GRADIENTRECORD {
    u8 ratio;
    gc_be32 color;
};
struct _FILLGRADIENT {
    u8 recordCount;
    _GRADIENTRECORD records[8];
};
struct _FILLSTYLE {
    u8 flags;
    gc_be32 color;
    FLASHMATRIX gradientMatrix;
    _FILLGRADIENT gradient;
    gc_be32 bitmapID;
    FLASHMATRIX bitmapMatrix;
};
struct _MORPHGRADIENTRECORD {
    u8 firstRatio;
    u8 secondRatio;
    gc_be32 firstColor;
    gc_be32 secondColor;
};
struct _MORPHGRADIENT {
    u8 recordCount;
    _MORPHGRADIENTRECORD records[12];
    gc_be32 reserved;
};
struct _MORPHFILLSTYLE {
    u8 flags;
    gc_be32 firstColor;
    gc_be32 secondColor;
    FLASHMATRIX startGradientMatrix;
    FLASHMATRIX endGradientMatrix;
    _MORPHGRADIENT gradient;
};
struct _LINESTYLE;
struct _FILLSTYLEARRAY {
    gc_bes32 count;
    gc_ptr32(_FILLSTYLE) styles;
};
struct _LINESTYLEARRAY {
    gc_bes32 count;
    gc_ptr32(_LINESTYLE) styles;
};
struct _DEFINESHAPE {
    gc_be32 characterID;
    _FILLSTYLEARRAY fills;
    _LINESTYLEARRAY lines;
    gc_be32 reserved;
    gc_ptr32(_SHAPERECORD) records;
};
struct _DEFINEMORPHSHAPE {
    gc_be32 characterID;
    gc_be32 reserved;
    gc_bes32 morphFillCount;
    gc_ptr32(_MORPHFILLSTYLE) morphFillStyles;
    gc_bes32 morphLineCount;
    gc_ptr32(void) morphLineStyles;
    _FILLSTYLEARRAY fills;
    _LINESTYLEARRAY lines;
    gc_ptr32(_DEFINESHAPE) startShape;
    gc_ptr32(_DEFINESHAPE) endShape;
    gc_ptr32(_DEFINESHAPE) blendedShape;
};
struct _DEFINEEDITTEXT {
    u8 reserved0[4];
    gc_be32 color;
    gc_be16 characterID;
    gc_be16 flags;
    u8 reserved1[2];
    gc_be16 textHeight;
    u8 reserved2[12];
    gc_ptr32(u16) initialText;
};
extern "C" {
void* memcpy(void*, const void*, u32);
void* memset(void*, int, u32);
int strcmp(const char*, const char*);
extern "C++" {
void* operator new(size_t);
void* operator new[](size_t);
void operator delete(void*);
void operator delete[](void*);
}
}

extern "C" {
struct GSgfxLayer* GSgfxLayerFindByID(GCsint id);
void GSgfxLayerSetActive(int id);
u8 GSgfxVideoGetVsyncRate();
void* GSmemAlloc(u32 size);
void GSmemFree(void* p);
#ifdef __MWERKS__
s32 GSmsgPrint2(s32 layer, s32 x, s32 y, u32 color, u32 messageID);
#define FL_MSGCOLOR(x) (x)
#else
void GSmsgPrint2(int layer, s32 x, s32 y, void* text, s32 msgId);
#define FL_MSGCOLOR(x) FL_TEXTPTR(x)
#endif
void GSprimSetBlendMode(s32 mode);
#ifdef __MWERKS__
GCuptr GStextureLoad(void* tex);
#else
void* GStextureLoad(void* tex);
#endif
s32 flcalcBlend(s32 a, s32 b, f32 t);
s32 flcalcBlendColor(s32 a, s32 b, f32 t);
void flcalcConvFlashMatrix(FLASHMATRIXF* out, FLASHMATRIX* in);
void flcalcCreateCxform(FLASHCXFORM* out, s32 color);
void flcalcMatrixCopy(FLASHMATRIXF* dst, FLASHMATRIXF* src);
void flcalcMatrixScale(FLASHMATRIXF* out, FLASHMATRIXF* in, f32* scale);
void flcalcMatrixTranslate(FLASHMATRIXF* out, FLASHMATRIXF* in, f32* trans);
void flcalcMulCxform(FLASHCXFORM* out, FLASHCXFORM* a, FLASHCXFORM* b);
void flcalcMulMatrixf(FLASHMATRIXF* out, FLASHMATRIXF* a, FLASHMATRIXF* b);
void flcalcUnitCxform(void* cx);
void flcalcUnitMatrix(FLASHMATRIXF* m);
void flcalcUnitMatrix2(void* m);
void msgctrlSetValue(s32 id, GCuptr value);
u32 timeGetLastFrameTime();
void vectorGraph(u32 a0, void* fills, void* lines, _SHAPERECORD* rec, FLASHMATRIXF* parent, FLASHMATRIXF* mat, FLASHCXFORM* cx, u8 flags);
void vectroGraphSetBlendMode(s32 src, s32 dst);
s32 winSpriteGetLayerID(tagWINDOW_WORK* w, tagSPRITE_WORK* s);
}
struct GSgfxLayer;
void GSprimSetup2DRender(GSgfxLayer* layer);

#define AT(T, p, o) GC_AT(T, p, o)
#define NAT(T, p, o) (*(T*)((u8*)(p) + (o)))
#ifdef __MWERKS__
typedef u8* fl_slot;
typedef u16 fl_u16;
typedef s32 fl_s32;
#define FL_DEPTH_BYTES(n) ((n) << 6)
#define FL_DEPTH_SIZE 0x40
#define FL_SPRITE_SIZE 8
#define FL_GCCAST(T, x) ((T)x)
#define FL_TEXTPTR(x) ((void*)x)
#else
typedef gc_ptr32(u8) fl_slot;
typedef gc_be16 fl_u16;
typedef gc_bes32 fl_s32;
#define FL_DEPTH_BYTES(n) ((n) * (s32)sizeof(DepthEntry))
#define FL_DEPTH_SIZE ((s32)sizeof(DepthEntry))
#define FL_SPRITE_SIZE ((s32)sizeof(SpriteTab))
#define FL_GCCAST(T, x) (x)
#define FL_TEXTPTR(x) ((void*)(uintptr_t)(u32)(x))
#endif
#define NEEDFIX(m) (AT(u32, (m)->data, 0x14) == 0 && (m)->relocate != 0)

struct Mtx6 {
    f32 m[6];
};

struct CharEntry {
    u8 type;
    u8 pad1[3];
    void* data;
};

struct DepthEntry {
    u16 charId;
    u8 pad2[2];
    u8 matrix[0x18];
    f32 ratio;
    u8 cxform[0x10];
    s32 clipDepth;
    u8* place;
    u16* names;
    u8 flags;
    u8 pad3D[3];
};

struct SpriteTab {
    u16 frames;
    DepthEntry* depth;
};
#ifdef __MWERKS__
#define FL_SPRITE_DEPTH(id) (*(DepthEntry**)((u8*)sprites + (u32)(id) * 8 + 4))
#define FL_SPRITE_DEPTH_OF(m, id) (*(DepthEntry**)((u8*)(m)->sprites + (u32)(id) * 8 + 4))
#else
#define FL_SPRITE_DEPTH(id) (sprites[id].depth)
#define FL_SPRITE_DEPTH_OF(m, id) ((m)->sprites[id].depth)
#endif

struct LabelNode {
    u16 frame;
    char* name;
    LabelNode* next;
    LabelNode() : name(0), next(0) {}
};

struct FlashHeader;
struct FlashMenu {
    FlashHeader* GetHeader() { return (FlashHeader*)data; }
    u8* GetDictData(u16 id) { return (u8*)dict[id].data; }
    s32 pos;
    s32 startPos;
    u8* data;
    s32 frame;
    u16 curDepth;
    s16 pad12;
    s32 inSprite;
    s32 spriteId;
    u16 spriteFrame;
    u8 relocate;
    u8 pad1F;
    s32 drawCount;
    u8 loopFlag;
    u8 stopFlag;
    u8 pad26[2];
    u32 loopStart;
    u32 loopEnd;
    s32 totalFrames;
    s32 userArg;
    CharEntry* dict;
    DepthEntry* depth;
    SpriteTab* sprites;
    u32 curTime;
    f32 fps;
    struct {
        s32 id;
        void* tex;
    } tex[30];
    LabelNode* labels;

    FlashMenu();
    ~FlashMenu();
    void* GetGStexture(s32 id);
    void Draw(tagWINDOW_WORK* w, tagSPRITE_WORK* s);
    void Update();
    s32 Init(void* d, u32 arg);
    void Release();
    void InitDataPointer();
    void DrawText(_DEFINETEXT* t, FLASHMATRIXF* parent, FLASHMATRIXF* m, FLASHCXFORM* cx, u8 flags);
    void DrawSprite(_DEFINESPRITE* sp, FLASHMATRIXF* parent, FLASHCXFORM* cx, u16 depthIdx, u8 flags);
    void DrawSub(GSgfxLayerID id, tagWINDOW_WORK* w, tagSPRITE_WORK* s);
    u8 ParseTag(u32 tag, u32 len, bool a, bool b, bool c);
    void ParsePlaceObject2(bool b);
    u16 GetFrameFromLabel(char* name);
    void ParaseTextRecord(_DEFINETEXT* t);
    void ParseDefineFont2Sub(_DEFINEFONT2* f);
    void ParseDefineMorphShapeSub(_DEFINEMORPHSHAPE* m);
    void ParsePlaceObject2Sub(_PLACEOBJECT2* p);
    void ParseDefineShapeSub(_DEFINESHAPE* s);
    void BlendShapeRecord(_SHAPERECORD* out, _SHAPERECORD* a, _SHAPERECORD* b, f32 t);
    u32 GetPlayFrame();
    void SetPlayFrame(u32 f);
    inline void ResetPlacements();
    inline void ResetSpriteDisplay(u32 sprite, u32 d);
    inline void ResetDisplays();
    inline void AdvanceFrame();
    inline void ResetPlayback();
    inline void ParseMovie(u8* p);
    void SetSpriteFrameCount(u32 sprite, u16 count) { sprites[sprite].frames = count; }

    inline void ReplayCurrentFrame();
    inline void AdvanceSpriteFrame(u16 characterId, u16 d);
    inline DepthEntry* GetRootDisplay(u32 d) { return &depth[d]; }
    inline CharEntry* GetDisplayDefinition(const DepthEntry& display) { return &dict[display.charId]; }
    inline void DrawMorphShape(const CharEntry* definition, f32 ratio, FLASHMATRIXF* parentMatrix, FLASHMATRIXF& objectMatrix,
                               FLASHCXFORM& localTransform, u8 flags);
    inline u8* fixup(u8*& p, u8* base) {
        if (AT(u32, data, 0x14) == 0 && relocate != 0) {
            u8* value = base + (u32)p;
            p = value;
            return value;
        }
        return p;
    }
#ifndef __MWERKS__
    inline u8* fixup(fl_slot& p, u8* base) {
        if (AT(u32, data, 0x14) == 0 && relocate != 0) {
            p = base + (u32)p;
        }
        return p;
    }
#endif
    inline void fixPtr(void** p, u8* base) {
        if (NEEDFIX(this)) *p = base + (u32)*p;
    }
};

struct FlashHeader {
    u8 pad0[6];
    fl_u16 frames;
    u8 pad8[0x10];
    fl_u16 numChars;
    fl_u16 numDepth;
};

struct FlTagName {
    s32 id;
    const char* name;
};
static FlTagName _fltagnametable[41] = {
    { 0, "stagEnd" },
    { 1, "stagShowFrame" },
    { 2, "stagDefineShape" },
    { 3, "stagFreeCharacter" },
    { 4, "stagPlaceObject" },
    { 5, "stagRemoveObject" },
    { 6, "stagDefineBits" },
    { 7, "stagDefineButton" },
    { 8, "stagJPEGTables" },
    { 9, "stagSetBackgroundColor" },
    { 0xA, "stagDefineFont" },
    { 0xB, "stagDefineText" },
    { 0xC, "stagDoAction" },
    { 0xD, "stagDefineFontInfo" },
    { 0xE, "stagDefineSound" },
    { 0xE, "stagDefineSound" },
    { 0x11, "stagDefineButtonSound" },
    { 0x12, "stagSoundStreamHead" },
    { 0x13, "stagSoundStreamBlock" },
    { 0x14, "stagDefineBitsLossless" },
    { 0x15, "stagDefineBitsJPEG2" },
    { 0x16, "stagDefineShape2" },
    { 0x17, "stagDefineButtonCxform" },
    { 0x18, "stagProtect" },
    { 0x1A, "stagPlaceObject2" },
    { 0x1C, "stagRemoveObject2" },
    { 0x20, "stagDefineShape3" },
    { 0x21, "stagDefineText2" },
    { 0x22, "stagDefineButton2" },
    { 0x23, "stagDefineBitsJPEG3" },
    { 0x24, "stagDefineBitsLossless2" },
    { 0x25, "stagDefineEditText" },
    { 0x27, "stagDefineSprite" },
    { 0x28, "stagNameCharacter" },
    { 0x2B, "stagFrameLabel" },
    { 0x2D, "stagSoundStreamHead2" },
    { 0x2E, "stagDefineMorphShape" },
    { 0x30, "stagDefineFont2" },
    { 0x38, "stagExportAssets" },
    { 0x39, "stagImportAssets" },
    { -1, 0 },
};

static u8 _drawflag = 1;

void* FlashMenu::GetGStexture(s32 id) {
    for (int i = 0; i < 30; i++) {
        if (tex[i].id == id) return tex[i].tex;
    }
    return 0;
}

FlashMenu::~FlashMenu() {}

FlashMenu::FlashMenu() {
    curDepth = 0;
    relocate = 0;
    drawCount = 0;
}

inline void FlashMenu::ReplayCurrentFrame() {
    const u32 currentFrame = curTime;
    if (AT(u16, data, 6) <= currentFrame)
        return;

    pos = startPos;
    frame = currentFrame;
    u8* tag = data + pos;
    inSprite = 0;
    while (true) {
        if (ParseTag(AT(u32, tag, 0), AT(u32, tag, 4), false, false, false))
            break;
        tag = data + pos;
    }
}

inline void FlashMenu::ResetPlacements() {
    s32 i;
    DepthEntry* d = depth;
    FlashHeader* hdr = (FlashHeader*)data;
    for (i = 0; i < hdr->numDepth; i++) {
        d->ratio = 0.0f;
        d->clipDepth = 0;
        d->place = 0;
        flcalcUnitCxform(d->cxform);
        ++d;
    }
}

inline void FlashMenu::AdvanceFrame() {
    u32 next = curTime;
    if (stopFlag == 0) {
        u32 rate = GSgfxVideoGetVsyncRate();
        u32 dt = timeGetLastFrameTime();
        if (dt >= 10) dt = 1;
        if (dt == 0) fps = (f32)rate;
        else fps = (f32)rate / (f32)dt;
        next += dt;
        if (next > loopEnd) {
            if (loopFlag != 0) {
                next = loopStart;
                ResetPlacements();
            } else {
                next = loopEnd;
            }
        }
        curTime = next;
    }
}

void FlashMenu::Draw(tagWINDOW_WORK* w, tagSPRITE_WORK* s) {
    if (dict != 0) {
        int i = winSpriteGetLayerID(w, s);
        GSgfxLayerSetActive(i);
        GSgfxLayerFindByID(i);
        DrawSub((GSgfxLayerID)i, w, s);
        AdvanceFrame();
        GSgfxLayerSetActive(7);
    }
}

#pragma push
#pragma optimize_for_size on
static inline void flResetDepthEntries(DepthEntry* d, FlashHeader* hdr) {
    int j;
    for (j = 0; j < hdr->numDepth; d++, j++) {
        d->clipDepth = 0;
        d->place = 0;
        d->charId = 0;
        d->ratio = 0.0f;
        flcalcUnitCxform(d->cxform);
        flcalcUnitMatrix2(d->matrix);
    }
}

inline void FlashMenu::ResetSpriteDisplay(u32 sprite, u32 d) {
    SpriteTab* st = (SpriteTab*)((u8*)sprites + sprite * FL_SPRITE_SIZE);
    st->depth[d].charId = 0;
    st->depth[d].ratio = 0.0f;
    st->depth[d].clipDepth = 0;
    st->depth[d].place = 0;
    st->depth[d].flags = 0;
    flcalcUnitMatrix2(st->depth[d].matrix);
    flcalcUnitCxform(st->depth[d].cxform);
}

inline void FlashMenu::ResetDisplays() {
    s32 i;
    DepthEntry* d = depth;
    FlashHeader* hdr = (FlashHeader*)data;
    s32 j;
    for (i = 0; i < hdr->numDepth; i++) {
        d->clipDepth = 0;
        d->place = 0;
        d->charId = 0;
        d->ratio = 0.0f;
        flcalcUnitCxform(d->cxform);
        flcalcUnitMatrix2(d->matrix);
        ++d;
    }
    for (i = 0; i < hdr->numChars; i++) {
        for (j = 0; j < hdr->numDepth; j++) {
            ResetSpriteDisplay(i, j);
        }
    }
}

void FlashMenu::Update() {
    u32 t;
    if (dict == 0) {
        return;
    }
    ResetDisplays();
    GSprimSetup2DRender(0);
    GSprimSetBlendMode(1);
    t = curTime;
    if (AT(u16, data, 6) > t) {
        u8* p;
        pos = startPos;
        frame = t;
        p = data + pos;
        inSprite = 0;
        for (;;) {
            if (ParseTag(AT(u32, p, 0), AT(u32, p, 4), false, false, false) != 0) break;
            p = data + pos;
        }
    }
    drawCount = 0;
}
#pragma pop

inline void FlashMenu::ResetPlayback() {
    FlashHeader* hdr = (FlashHeader*)data;
    u16 nChars;
    u16 nDepth;

    curTime = 0;
    fps = 0.0f;

    for (nDepth = 0; nDepth < hdr->numDepth; nDepth++)
        for (nChars = 0; nChars < hdr->numChars; nChars++)
            depth[nDepth].names[nChars] = 0;
}

inline void FlashMenu::ParseMovie(u8* p) {
    s32 i;
    inSprite = 0;
    frame = 0;
    relocate = 1;

    for (i = 0; i < 30; i++) {
        tex[i].id = 0;
        tex[i].tex = 0;
    }

    InitDataPointer();
    ResetPlayback();

    while (true) {
        u32 tag = AT(u32, p, 0);
        u32 len = AT(u32, p, 4);
        FlTagName* t = _fltagnametable;
        while (true) {
            if (t->id == (s32)tag)
                break;
            if (t->id < 0)
                break;
            t++;
        }
        if (ParseTag(tag, len, true, false, true))
            break;
        p = data + pos;
    }
}

s32 FlashMenu::Init(void* d, u32 arg) {
    s32 cnt;
    FlashHeader* hdr = (FlashHeader*)d;
    FlashHeader* fh;
    s32 depthCnt;
    GSgfxLayer* layer;
    u16 nChars;
    s32 i;
    s32 j;
    u16 nDepth;
    s32 fr;

    layer = (GSgfxLayer*)GSgfxLayerFindByID(7);
    userArg = arg;
    GSprimSetup2DRender(layer);
    GSprimSetBlendMode(1);

    dict = (CharEntry*)GSmemAlloc(GC_SIZE(200 * sizeof(CharEntry), 200 * 8));

    if (hdr->numChars == 0) {
        hdr->numChars = 0x28;
        nChars = 0x28;
    } else {
        nChars = hdr->numChars;
    }

    if (hdr->numDepth == 0) {
        hdr->numDepth = 0x28;
        nDepth = 0x28;
    } else {
        nDepth = hdr->numDepth;
    }

    cnt = nChars;
    sprites = (SpriteTab*)GSmemAlloc(GC_SIZE((cnt * sizeof(SpriteTab) + 31) & ~31, (cnt * 8 + 31) & ~31));
    for (i = 0; i < nChars; i++) {
        sprites[i].depth = 0;
        sprites[i].depth = new DepthEntry[nDepth];
        for (j = 0; j < nDepth; j++) {
            sprites[i].depth[j].names = 0;
            sprites[i].depth[j].names = new u16[nChars];
        }
    }

    depthCnt = nDepth;
    depth = (DepthEntry*)GSmemAlloc(GC_SIZE((FL_DEPTH_BYTES(depthCnt) + 31) & ~31, ((depthCnt << 6) + 31) & ~31));
    for (j = 0; j < nDepth; j++) {
        depth[j].names = 0;
        depth[j].names = new u16[nChars];
    }

    labels = 0;
    pos = 0x30;
    frame = 0;
    relocate = 0;

    for (i = 0; i < cnt; i++)
        SetSpriteFrameCount(i, 0);

    startPos = pos;
    data = (u8*)hdr;
    fh = (FlashHeader*)data;
    ParseMovie((u8*)fh + pos);

    if (relocate && AT(void*, fh, 0x14) == 0)
        AT(void*, fh, 0x14) = data;

    fr = frame;
    loopStart = 0;
    loopEnd = fr - 1;
    loopFlag = 0;
    stopFlag = 0;
    totalFrames = fr;
    return fr;
}

void FlashMenu::Release() {
    FlashHeader* hdr = GetHeader();
    u16 i;
    if (dict != 0) {
        if (dict != 0) GSmemFree(dict);
        dict = 0;
    }
    for (i = 0; i < hdr->numChars; i++) {
        if (sprites[i].depth != 0) {
            for (u16 j = 0; j < hdr->numDepth; j++) {
                if (sprites[i].depth[j].names != 0) {
                    delete[] sprites[i].depth[j].names;
                    sprites[i].depth[j].names = 0;
                }
            }
            delete[] sprites[i].depth;
            sprites[i].depth = 0;
        }
    }
    if (sprites != 0) {
        if (sprites != 0) GSmemFree(sprites);
        sprites = 0;
    }
    for (i = 0; i < hdr->numDepth; i++) {
        if (depth[i].names != 0) {
            delete[] depth[i].names;
            depth[i].names = 0;
        }
    }
    if (depth != 0) {
        if (depth != 0) GSmemFree(depth);
        depth = 0;
    }
    LabelNode* n = labels;
    do {
        LabelNode* cur = n;
        if (cur != 0) {
            n = cur->next;
            delete cur;
        }
    } while (n != 0);
}

void FlashMenu::InitDataPointer() {
    CharEntry* c = dict;
    DepthEntry* d = depth;
    FlashHeader* hdr = GetHeader();
    s32 i;
    s32 sprite;
    s32 dpt;
    for (i = 0; i < 0xC8; i++) {
        c->type = 0;
        c->data = 0;
        ++c;
    }
    for (i = 0; i < hdr->numDepth; i++) {
        d->clipDepth = 0;
        d->place = 0;
        d->charId = 0;
        d->ratio = 0.0f;
        d->flags = 0;
        flcalcUnitCxform(d->cxform);
        flcalcUnitMatrix2(d->matrix);
        ++d;
    }
    for (sprite = 0; sprite < hdr->numChars; sprite++) {
        for (dpt = 0; dpt < hdr->numDepth; dpt++) {
            ResetSpriteDisplay(sprite, dpt);
        }
    }
}

void FlashMenu::DrawText(_DEFINETEXT* t, FLASHMATRIXF* parent, FLASHMATRIXF* m, FLASHCXFORM* cx, u8 flags) {
    u8* font;
    u8* glyph;
    u8 mat[0x18];
    u8 mat2[0x18];
    u8 cxf[0x10];
    f32 scale[2];
    f32 trans[2];
    u8* rec = AT(u8*, t, 0x2C);
    u8* r;
    u16 fontId = 0;
    s16 x = 0;
    s16 y = 0;
    u16 height = 0;
    s32 color = 0;
    s32 advance = 0;
    s32 adv;
    flcalcMatrixCopy((FLASHMATRIXF*)mat, m);
    while (1) {
        switch (rec[0]) {
        case 0:
            break;
        case 1: {
            u8* r = AT(u8*, rec, 4);
            u8 f = r[0];
            if ((f & 8) != 0) fontId = AT(u16, r, 2);
            if ((f & 4) != 0) color = AT(s32, r, 0xC);
            if ((f & 1) != 0) {
                x = AT(s16, r, 4);
                x /= 20;
            }
            if ((f & 2) != 0) {
                y = AT(s16, r, 6);
                y /= 20;
            }
            if ((f & 8) != 0) {
                height = AT(u16, r, 8);
                height /= 20;
            }
            break;
        }
        case 2: {
            r = AT(u8*, rec, 4);
            font = GetDictData(fontId);
            glyph = AT(u8*, r, 4);
            if (font != 0) {
                for (int i = 0; i < AT(u8, r, 0); i++) {
                    flcalcCreateCxform((FLASHCXFORM*)cxf, color);
                    flcalcMulCxform((FLASHCXFORM*)cxf, (FLASHCXFORM*)cxf, cx);
                    adv = AT(s32, glyph + i * 8, 4);
                    flcalcMatrixCopy((FLASHMATRIXF*)mat, m);
                    if (parent != 0) flcalcMatrixCopy((FLASHMATRIXF*)mat2, parent);
                    else flcalcUnitMatrix((FLASHMATRIXF*)mat2);
                    f32 sc = (f32)adv;
                    sc *= 0.0009765625f;
                    scale[1] = sc;
                    scale[0] = sc;
                    flcalcMatrixScale((FLASHMATRIXF*)mat, (FLASHMATRIXF*)mat, scale);
                    trans[0] = (f32)x;
                    trans[1] = (f32)y;
                    flcalcMatrixTranslate((FLASHMATRIXF*)mat, (FLASHMATRIXF*)mat, trans);
                    s32 cur = advance;
                    NAT(f32, mat, 0x10) += (f32)cur;
                    advance += height;
                    u8* shape = ((fl_slot*)AT(u8**, font, 0x1C))[AT(u32, glyph + i * 8, 0)];
                    if (AT(u32, AT(u8*, shape, 0x18), 8) != 0) {
                        vectorGraph(userArg, shape + 4, shape + 0xC, AT(_SHAPERECORD*, shape, 0x18), (FLASHMATRIXF*)mat2, (FLASHMATRIXF*)mat, (FLASHCXFORM*)cxf, flags);
                    }
                }
            }
            break;
        }
        }
        u8* next = AT(u8*, rec, 8);
        if (next == 0) break;
        rec = next;
    }
}

static inline void ResetSpritePlacements(SpriteTab* spriteState, FlashHeader* header) {
    for (u32 depthIndex = 0; depthIndex < header->numDepth; depthIndex++) {
        spriteState->depth[depthIndex].ratio = 0.0f;
        spriteState->depth[depthIndex].clipDepth = 0;
        spriteState->depth[depthIndex].place = NULL;
        flcalcUnitCxform(spriteState->depth[depthIndex].cxform);
    }
}

inline void FlashMenu::AdvanceSpriteFrame(u16 characterId, u16 d) {
    u16 frameCount = sprites[characterId].frames;

    if (!stopFlag && frameCount != 0) {
        u16 elapsed;
        u16 spriteFrame = depth[d].names[characterId];
        elapsed = (u16)timeGetLastFrameTime();
        GSgfxVideoGetVsyncRate();
        spriteFrame += elapsed;
        if (spriteFrame >= frameCount) {
            spriteFrame = 0;
            ResetSpritePlacements(&sprites[characterId], GetHeader());
        }
        depth[d].names[characterId] = spriteFrame;
    }
}

static inline FLASHCXFORM* GetPlacementColorTransform(DepthEntry& display) {
    return (FLASHCXFORM*)display.cxform;
}

static inline void BlendMorphGradientFill(_FILLSTYLEARRAY& fills, s32 fillIndex, const _MORPHFILLSTYLE& entry, f32 ratio) {
    const _MORPHGRADIENT* morphGradient = &entry.gradient;
    _FILLGRADIENT* fillGradient = &fills.styles[fillIndex].gradient;

    for (s32 recordIndex = 0; recordIndex < morphGradient->recordCount; ++recordIndex) {
        fillGradient->records[recordIndex].ratio = (u8)flcalcBlend(morphGradient->records[recordIndex].firstRatio,
                                                                  morphGradient->records[recordIndex].secondRatio, ratio);
        fillGradient->records[recordIndex].color = flcalcBlendColor(morphGradient->records[recordIndex].firstColor,
                                                                    morphGradient->records[recordIndex].secondColor, ratio);
    }

    FLASHMATRIX& matrix = fills.styles[fillIndex].gradientMatrix;

    matrix.a = flcalcBlend(entry.startGradientMatrix.a, entry.endGradientMatrix.a, ratio);
    matrix.b = flcalcBlend(entry.startGradientMatrix.b, entry.endGradientMatrix.b, ratio);
    matrix.c = flcalcBlend(entry.startGradientMatrix.c, entry.endGradientMatrix.c, ratio);
    matrix.d = flcalcBlend(entry.startGradientMatrix.d, entry.endGradientMatrix.d, ratio);
    matrix.tx = flcalcBlend(entry.startGradientMatrix.tx, entry.endGradientMatrix.tx, ratio);
    matrix.ty = flcalcBlend(entry.startGradientMatrix.ty, entry.endGradientMatrix.ty, ratio);
}

inline void FlashMenu::DrawMorphShape(const CharEntry* definition, f32 ratio, FLASHMATRIXF* parentMatrix,
                                      FLASHMATRIXF& objectMatrix, FLASHCXFORM& localTransform, u8 flags) {
    _DEFINESHAPE blendedShape;
    const _DEFINEMORPHSHAPE* morphShape = static_cast<const _DEFINEMORPHSHAPE*>(definition->data);
    memset(&blendedShape, 0, sizeof(blendedShape));

    blendedShape.fills.count = morphShape->fills.count;
    blendedShape.fills.styles = morphShape->fills.styles;
    blendedShape.lines.count = morphShape->lines.count;
    blendedShape.lines.styles = morphShape->lines.styles;

    const _MORPHFILLSTYLE* entry;

    for (s32 fillIndex = 0; fillIndex < morphShape->morphFillCount; fillIndex++) {
        entry = &morphShape->morphFillStyles[fillIndex];

        if (entry->flags == 0) {
            blendedShape.fills.styles[fillIndex].color = flcalcBlendColor(entry->firstColor, entry->secondColor, ratio);
        } else if (entry->flags & 0x10) {
            BlendMorphGradientFill(blendedShape.fills, fillIndex, *entry, ratio);
        }
    }

    BlendShapeRecord(morphShape->blendedShape->records, morphShape->startShape->records, morphShape->endShape->records, ratio);
    vectorGraph(userArg, &blendedShape.fills, &blendedShape.lines, morphShape->blendedShape->records, parentMatrix, &objectMatrix,
                &localTransform, flags);
}

static inline void DrawEditText(FLASHMATRIXF* parentMatrix, const _DEFINEEDITTEXT* editText, FLASHMATRIXF* objectMatrix) {
    FLASHMATRIXF messageMatrix;
    u32 color;
    u16 heightPixels;

    if (editText->initialText != NULL) {
        heightPixels = editText->textHeight / 20;
        color = editText->color;
        if (parentMatrix != NULL)
            flcalcMulMatrixf(&messageMatrix, objectMatrix, parentMatrix);
        else
            messageMatrix = *objectMatrix;

        msgctrlSetValue(0x37, (u32)editText->initialText);
        switch (heightPixels) {
        case 13:
            GSmsgPrint2(7, (s32)messageMatrix.tx, (s32)messageMatrix.ty, FL_MSGCOLOR(color), 0x4278);
            break;
        case 22:
            GSmsgPrint2(7, (s32)messageMatrix.tx, (s32)messageMatrix.ty, FL_MSGCOLOR(color), 0x4275);
            break;
        case 18:
        default:
            GSmsgPrint2(7, (s32)messageMatrix.tx, (s32)messageMatrix.ty, FL_MSGCOLOR(color), 0x4276);
            break;
        }
    }
}

void FlashMenu::DrawSprite(_DEFINESPRITE* sprite, FLASHMATRIXF* parentMatrix, FLASHCXFORM* parentColorTransform, u16 d,
                           u8 parentFlags) {
    FlashHeader* header = (FlashHeader*)data;
    const u32 flags = parentFlags;
    CharEntry* definition;
    DepthEntry* display;
    FLASHMATRIXF multipliedMatrix;
    FLASHMATRIXF objectMatrix;
    FLASHCXFORM localTransform;
    _DEFINESPRITE* childSprite;
    DepthEntry* childDisplay;
    u8 placementFlags;
    _DEFINESHAPE* shape;

    for (u32 depthIndex = 0; depthIndex < header->numDepth; depthIndex++) {
        display = &sprites[sprite->characterID].depth[depthIndex];

        if (display->place == NULL)
            continue;

        definition = GetDisplayDefinition(*display);
        flcalcConvFlashMatrix(&objectMatrix, (FLASHMATRIX*)display->matrix);
        curDepth = (u16)depthIndex;
        f32 ratio = sprites[sprite->characterID].depth[depthIndex].ratio;
        flcalcMulMatrixf(&multipliedMatrix, &objectMatrix, parentMatrix);
        flcalcMulCxform(&localTransform, GetPlacementColorTransform(*display), parentColorTransform);
        display->flags = display->flags | *display->place | flags;

        if (definition->type & 1) {
            DrawMorphShape(definition, ratio, parentMatrix, objectMatrix, localTransform, display->flags);
        }

        if (4 & definition->type) {
            if ((_DEFINESPRITE*)definition->data != sprite) {
                childSprite = (_DEFINESPRITE*)definition->data;
                ReplayCurrentFrame();

                childDisplay = &sprites[sprite->characterID].depth[depthIndex];

                flcalcConvFlashMatrix(&objectMatrix, (FLASHMATRIX*)childDisplay->matrix);
                flcalcMulMatrixf(&multipliedMatrix, &objectMatrix, parentMatrix);
                flcalcMulCxform(&localTransform, GetPlacementColorTransform(*childDisplay), parentColorTransform);
                DrawSprite(childSprite, &multipliedMatrix, &localTransform, (u16)depthIndex, display->flags);
            }
        }

        if (definition->type & 2) {
            placementFlags = display->flags;
            shape = (_DEFINESHAPE*)definition->data;

            if (_drawflag)
                vectorGraph(userArg, &shape->fills, &shape->lines, shape->records, parentMatrix, &objectMatrix, &localTransform,
                            placementFlags);
            drawCount++;
        }

        if (definition->type & 0x10)
            DrawEditText(parentMatrix, (_DEFINEEDITTEXT*)definition->data, &objectMatrix);

        if (definition->type & 0x20)
            DrawText((_DEFINETEXT*)definition->data, parentMatrix, &objectMatrix, parentColorTransform, display->flags);
    }

    AdvanceSpriteFrame(sprite->characterID, d);
}

void FlashMenu::DrawSub(GSgfxLayerID layer, tagWINDOW_WORK* window, tagSPRITE_WORK* sprite) {
    u8* header = data;

    vectroGraphSetBlendMode(4, 5);

    for (u32 depthIndex = 0; depthIndex < AT(u16, header, 0x1A); ++depthIndex) {
        DepthEntry* display = GetRootDisplay(depthIndex);
        FLASHMATRIXF objectMatrix;

        if (display->place == NULL)
            continue;

        curDepth = (u16)depthIndex;
        CharEntry* definition = GetDisplayDefinition(*GetRootDisplay(depthIndex));
        FLASHCXFORM* colorTransform = GetPlacementColorTransform(*GetRootDisplay(depthIndex));
        flcalcConvFlashMatrix(&objectMatrix, (FLASHMATRIX*)GetRootDisplay(depthIndex)->matrix);
        display->flags = display->flags | *display->place;
        objectMatrix.tx += sprite->x;
        objectMatrix.ty += sprite->y;
        if (display->flags & 0x40)
            vectroGraphSetBlendMode(2, 5);

        if (definition->type & 1) {
            f32 ratio = GetRootDisplay(depthIndex)->ratio;

            DrawMorphShape(definition, ratio, NULL, objectMatrix, *colorTransform, display->flags);
        }

        if (definition->type & 4) {
            _DEFINESPRITE* childSprite = (_DEFINESPRITE*)definition->data;

            ReplayCurrentFrame();

            DrawSprite(childSprite, &objectMatrix, colorTransform, (u16)depthIndex, display->flags);
        }

        if (definition->type & 2) {
            u8 placementFlags = display->flags;
            _DEFINESHAPE* shape = (_DEFINESHAPE*)definition->data;

            if (_drawflag)
                vectorGraph(userArg, &shape->fills, &shape->lines, shape->records, NULL, &objectMatrix, colorTransform, placementFlags);
            drawCount++;
        }

        if (definition->type & 0x10)
            DrawEditText(NULL, (_DEFINEEDITTEXT*)definition->data, &objectMatrix);

        if (definition->type & 0x20)
            DrawText((_DEFINETEXT*)definition->data, NULL, &objectMatrix, colorTransform, display->flags);
    }
}

#define SPD_OF(m) ((DepthEntry*)FL_SPRITE_DEPTH_OF(m, (m)->spriteId))
static inline u16 GetSpriteDisplayFrame(FlashMenu* m, u16 id) {
    return m->depth[m->curDepth].names[id];
}

static inline void RegisterBitmapTexture(FlashMenu* m, u8* t, void* tx, bool c) {
#ifdef __MWERKS__
    if (c && GStextureLoad(tx) != 0) {
#else
    if (c && (tx = GStextureLoad(tx)) != 0) {
#endif
        u16 id = AT(u16, t, 2);
        for (s32 i = 0; i < 30; ++i) {
            if (m->tex[i].id == id) {
                break;
            }
            if (m->tex[i].id == 0) {
                m->tex[i].id = id;
                m->tex[i].tex = tx;
                break;
            }
        }
    }
}

static inline void ParseRemoveObject2Tag(FlashMenu* m) {
    u16 d = AT(u16, m->data, m->pos);
    if (m->inSprite != 0) {
        if (m->spriteFrame <= GetSpriteDisplayFrame(m, (u16)m->spriteId)) {
            DepthEntry* e = &SPD_OF(m)[d];
            e->clipDepth = 0;
            e->place = 0;
        }
    } else {
        m->depth[d].clipDepth = 0;
        m->depth[d].place = 0;
    }
}

static inline void ParseDefineEditTextTag(FlashMenu* m) {
    u16 id;
    u16 fl;
    u8* t = m->data + m->pos;
    id = AT(u16, t, 8);
    fl = AT(u16, t, 0xA);
    m->dict[id].type = 0x10;
    m->dict[id].data = t;
    if (fl & 0x80) {
        fl_u16* s;
        if (AT(u32, m->data, 0x14) == 0 && m->relocate != 0) {
            s = (fl_u16*)(t + AT(u32, t, 0x1C));
            AT(fl_u16*, t, 0x1C) = s;
        } else {
            s = AT(fl_u16*, t, 0x1C);
        }
        while (1) {
            if (*s == 0) {
                break;
            }
            s++;
        }
    }
}

static inline void ParseDefineSpriteTag(FlashMenu* m) {
    u16 id;
    u8* t = m->data + m->pos;
    id = AT(u16, t, 0);
    m->dict[id].type = 4;
    m->dict[id].data = t;
    m->inSprite++;
    m->spriteId = AT(u16, t, 0);
    m->sprites[m->spriteId].frames = AT(u16, t, 2);
}

u8 FlashMenu::ParseTag(u32 tag, u32 len, bool a, bool b, bool c) {
    u8* t;
    u8* x;
    u8 done = 0;
    if (tag != 0) pos += 8;
    switch (tag) {
    case 0:
        spriteFrame = 0;
        if (--inSprite < 0) done = 1;
        else pos += 8;
        break;
    case 1: {
        s32 raw = AT(s32, data, pos);
        if (c != 0 && inSprite == 0) frame++;
        u16 v = raw;
        if (inSprite != 0) {
            spriteFrame = v;
        } else if (a == 0 && v > (u16)curTime) {
            done = 1;
        }
        break;
    }
    case 2:
    {
        _DEFINESHAPE* sh = (_DEFINESHAPE*)(data + pos);
        if (c != 0) ParseDefineShapeSub(sh);
    }
        break;
    case 11: {
        fl_u16* t = (fl_u16*)(data + pos);
        u16 idx = *t;
        dict[idx].type = 0x20;
        dict[idx].data = t;
        ParaseTextRecord((_DEFINETEXT*)t);
        break;
    }
    case 12: {
        fl_slot* t = (fl_slot*)(data + pos);
        u8* r;
        if (AT(u32, data, 0x14) == 0 && relocate != 0) {
            r = (u8*)t + (u32)*t;
            *t = r;
        } else {
            r = *t;
        }
        for (;;) {
            if (r == 0) break;
            x = AT(u8*, r, 4);
            if (x != 0 && AT(u32, data, 0x14) == 0 && relocate != 0) AT(u8*, r, 4) = (u8*)t + (u32)x;
            u32 n = AT(u32, r, 8);
            if (n != 0) {
                u8* nx;
                if (AT(u32, data, 0x14) == 0 && relocate != 0) {
                    nx = AT(u8*, r, 8) = (u8*)t + n;
                } else {
                    nx = AT(u8*, r, 8);
                }
                r = nx;
            } else {
                r = (u8*)n;
            }
        }
        break;
    }
    case 20: {
        u8* t = data + ((pos + 0x1F) & 0xFFFFFFE0);
        if (c != 0) {
            void* tx;
            if (AT(u32, data, 0x14) == 0 && relocate != 0) {
                tx = t + AT(u32, t, 0x10);
                AT(void*, t, 0x10) = tx;
            } else {
                tx = AT(void*, t, 0x10);
            }
            RegisterBitmapTexture(this, t, tx, c);
        }
        break;
    }
    case 22:
    {
        _DEFINESHAPE* sh = (_DEFINESHAPE*)(data + pos);
        if (c != 0) ParseDefineShapeSub(sh);
    }
        break;
    case 26:
        ParsePlaceObject2(c);
        break;
    case 28:
        ParseRemoveObject2Tag(this);
        break;
    case 32:
    {
        _DEFINESHAPE* sh = (_DEFINESHAPE*)(data + pos);
        if (c != 0) ParseDefineShapeSub(sh);
    }
        break;
    case 33: {
        fl_u16* t = (fl_u16*)(data + pos);
        u16 idx = *t;
        dict[idx].type = 0x20;
        dict[idx].data = t;
        ParaseTextRecord((_DEFINETEXT*)t);
        break;
    }
    case 36: {
        t = data + ((pos + 0x1F) & 0xFFFFFFE0);
        if (c != 0) {
            void* tx;
            if (AT(u32, data, 0x14) == 0 && relocate != 0) {
                tx = t + AT(u32, t, 0x10);
                AT(void*, t, 0x10) = tx;
            } else {
                tx = AT(void*, t, 0x10);
            }
            RegisterBitmapTexture(this, t, tx, c);
        }
        break;
    }
    case 37:
        ParseDefineEditTextTag(this);
        break;
    case 39:
        ParseDefineSpriteTag(this);
        break;
    case 43: {
        t = data + pos;
        fl_slot* name = (fl_slot*)t;
        if (AT(u32, data, 0x14) == 0 && relocate != 0) *name = t + (u32)*name;
        if (c != 0) {
            LabelNode* n = labels;
            if (n != 0) {
                while (1) {
                    if (n->next == 0) {
                        n->next = (GC_NEW_NOTE(sizeof(LabelNode), 12) new LabelNode);
                        LabelNode* nn = n->next;
                        nn->frame = frame;
                        nn->name = (char*)*name;
                        break;
                    }
                    n = n->next;
                }
            } else {
                labels = (GC_NEW_NOTE(sizeof(LabelNode), 12) new LabelNode);
                labels->frame = frame;
                labels->name = (char*)*name;
            }
        }
        break;
    }
    case 48:
        ParseDefineFont2Sub((_DEFINEFONT2*)(data + pos));
        break;
    case 46:
        ParseDefineMorphShapeSub((_DEFINEMORPHSHAPE*)(data + pos));
        break;
    }
    pos += len;
    return done;
}

void FlashMenu::ParsePlaceObject2(bool b) {
    ParsePlaceObject2Sub((_PLACEOBJECT2*)(data + pos));
}

u16 FlashMenu::GetFrameFromLabel(char* name) {
    LabelNode* n = labels;
    if (n != 0) {
        LabelNode* c = n;
        for (;;) {
            if (c == 0) break;
            if (strcmp(name, c->name) == 0) return c->frame;
            c = c->next;
        }
    }
    return 0;
}

void FlashMenu::ParaseTextRecord(_DEFINETEXT* t) {
    u8* rec;
    s32 count;
    s32 i;

    rec = fixup(AT(u8*, t, 0x2C), (u8*)t);
    while (1) {
        switch (rec[0]) {
        case 0:
            break;
        case 1:
            fixup(AT(u8*, rec, 4), (u8*)t);
            break;
        case 2: {
            u8* run = fixup(AT(u8*, rec, 4), (u8*)t);
            fixup(AT(u8*, run, 4), (u8*)t);
            count = run[0];
            for (i = 0; i < count; i++) {
            }
            break;
        }
        }
        if (AT(u8*, FL_GCCAST(s32, rec), 8) == 0) {
            return;
        }
        rec = fixup(AT(u8*, rec, 8), (u8*)t);
    }
}

void FlashMenu::ParseDefineFont2Sub(_DEFINEFONT2* f) {
    u16 n = AT(u16, f, 4);
    u16 id = AT(u16, f, 0);
    dict[id].type = 8;
    dict[id].data = f;
    if (n != 0) {
        if (AT(u32, f, 0x14) != 0) {
            for (int i = 0; i < n; i++) {}
        }
        fl_slot* glyphs;
        if (NEEDFIX(this)) {
            glyphs = (fl_slot*)((u8*)f + AT(u32, f, 0x1C));
            AT(u8***, f, 0x1C) = (u8***)glyphs;
        } else {
            glyphs = (fl_slot*)AT(u8**, f, 0x1C);
        }
        for (int i = 0; i < n; glyphs++, i++) {
            u8* g;
            if (NEEDFIX(this)) {
                g = (u8*)f + (u32)*glyphs;
                *glyphs = g;
            } else {
                g = *glyphs;
            }
            ParseDefineShapeSub((_DEFINESHAPE*)g);
        }
        u8* t = AT(u8*, f, 0x10);
        if (t != 0) {
            if (NEEDFIX(this)) AT(u8*, f, 0x10) = (u8*)f + (u32)t;
            for (int i = 0; i < n; i++) {}
        }
    }
}

static inline void ParseMorphGradient(u8* gradient) {
    u16 count = gradient[0];
    for (s32 i = 0; i < count; i++) {
    }
}

void FlashMenu::ParseDefineMorphShapeSub(_DEFINEMORPHSHAPE* m) {
    u8* entry;
    s32 i;

    if ((u32)AT(s32, m, 8) != 0) {
        for (i = 0; i < AT(s32, m, 8); i++) {
            entry = fixup(AT(u8*, m, 0xC), (u8*)m) + i * 0xD4;
            if (entry[0] & 0x10) {
                ParseMorphGradient(entry + 0x3C);
            }
        }
    }
    fixup(AT(u8*, m, 0x14), (u8*)m);
    if ((u32)AT(s32, m, 0x10) != 0) {
        for (i = 0; i < AT(s32, m, 0x10); i++) {
        }
    }
    fixup(AT(u8*, m, 0x1C), (u8*)m);
    fixup(AT(u8*, m, 0x24), (u8*)m);
    ParseDefineShapeSub((_DEFINESHAPE*)fixup(AT(u8*, m, 0x28), (u8*)m));
    ParseDefineShapeSub((_DEFINESHAPE*)fixup(AT(u8*, m, 0x2C), (u8*)m));
    ParseDefineShapeSub((_DEFINESHAPE*)fixup(AT(u8*, m, 0x30), (u8*)m));
    u32 id = AT(u32, m, 0);
    dict[id].type = 1;
    dict[id].data = m;
}

static inline void ApplyPlacement(FlashMenu* m, _PLACEOBJECT2* p) {
    u32 d = AT(u32, p, 8);
    if (m->inSprite != 0) {
        if (m->spriteFrame <= GetSpriteDisplayFrame(m, (u16)m->spriteId)) {
            DepthEntry* e = &SPD_OF(m)[d];
            e->clipDepth = 0;
            e->place = (u8*)p;
        }
    } else {
        m->depth[d].clipDepth = 0;
        m->depth[d].place = (u8*)p;
    }
}

static inline void ApplyPlacementCharacter(FlashMenu* m, _PLACEOBJECT2* p) {
    u16 ch = AT(u32, p, 4);
    u32 d = AT(u32, p, 8);
    if (m->inSprite != 0) {
        if (m->spriteFrame <= GetSpriteDisplayFrame(m, (u16)m->spriteId)) {
            SPD_OF(m)[d].charId = ch;
        }
    } else {
        m->depth[d].charId = ch;
    }
}

static inline void ApplyPlacementMatrix(FlashMenu* m, _PLACEOBJECT2* p) {
    u32 d = AT(u32, p, 8);
    if (m->inSprite != 0) {
        if (m->spriteFrame <= GetSpriteDisplayFrame(m, (u16)m->spriteId)) {
            memcpy(SPD_OF(m)[d].matrix, (u8*)p + 0xC, 0x18);
        }
    } else {
        memcpy(m->depth[d].matrix, (u8*)p + 0xC, 0x18);
    }
}

static inline void ApplyPlacementColorTransform(FlashMenu* m, _PLACEOBJECT2* p) {
    u32 d = AT(u32, p, 8);
    if (m->inSprite != 0) {
        if (m->spriteFrame <= GetSpriteDisplayFrame(m, (u16)m->spriteId)) {
            memcpy(SPD_OF(m)[d].cxform, (u8*)p + 0x24, 0x10);
        }
    } else {
        memcpy(m->depth[d].cxform, (u8*)p + 0x24, 0x10);
    }
}

static inline void ApplyPlacementRatio(FlashMenu* m, _PLACEOBJECT2* p) {
    u32 ratio = AT(u32, p, 0x34);
    u32 d = AT(u32, p, 8);
    if (m->inSprite != 0) {
        if (m->spriteFrame <= GetSpriteDisplayFrame(m, (u16)m->spriteId)) {
            DepthEntry* e = &SPD_OF(m)[d];
            e->ratio = (f32)ratio / 65536.0f;
        }
    } else {
        m->depth[d].ratio = (f32)ratio / 65536.0f;
    }
}

void FlashMenu::ParsePlaceObject2Sub(_PLACEOBJECT2* p) {
    u8 fl = AT(u8, p, 0);
    ApplyPlacement(this, p);
    if (fl & 2) {
        ApplyPlacementCharacter(this, p);
    }
    if (fl & 4) {
        ApplyPlacementMatrix(this, p);
    }
    if (fl & 8) {
        ApplyPlacementColorTransform(this, p);
    }
    if (fl & 0x10) {
        ApplyPlacementRatio(this, p);
    }
    if ((fl & 0x20) && NEEDFIX(this)) {
        AT(u8*, p, 0x38) = (u8*)p + AT(u32, p, 0x38);
    }
}

#pragma push
static inline bool IsHorizontalEdge(s32 dx, s32 dy) {
    if (dx != 0 && dy == 0) {
        return true;
    }
    return false;
}

void FlashMenu::ParseDefineShapeSub(_DEFINESHAPE* s) {
    s32 hasGrad;
    s32 gradCount;
    u8* fill;
    s32 fillCount;
    s32 i;
    u8* rec;

    fillCount = AT(s32, s, 4);
    fill = fixup(AT(u8*, s, 8), (u8*)s);
    hasGrad = fill[0] & 0x10;
    for (i = 0; i < fillCount; i++) {
        if (hasGrad) {
            s32 j;
            gradCount = fill[0x20];
            for (j = 0; j < gradCount; j++) {
            }
        }
        fill += 0x80;
    }

    s32 lineCount = AT(s32, s, 0xC);
    fixup(AT(u8*, s, 0x10), (u8*)s);
    for (s32 j = 0; j < lineCount; j++) {
    }

    rec = fixup(AT(u8*, s, 0x18), (u8*)s);
    {
        u32 id = AT(u32, s, 0);
        dict[id].type = 2;
        dict[id].data = s;
    }

    while (1) {
        if (AT(u8*, rec, 8) == 0) {
            break;
        }
        switch (rec[0]) {
        case 1: {
            u8* d = fixup(AT(u8*, rec, 4), (u8*)s);
            if (d[0] & 0x10) {
                s32 j;
                s32 newFillCount = AT(s32, d, 0x10);
                fill = fixup(AT(u8*, d, 0x14), (u8*)s);
                for (j = 0; j < newFillCount; j++, fill += 0x80) {
                }
                s32 newLineCount = AT(s32, d, 0x18);
                fixup(AT(u8*, d, 0x1C), (u8*)s);
                for (j = 0; j < newLineCount; j++) {
                }
            }
            break;
        }
        case 2: {
            u8* d = fixup(AT(u8*, rec, 4), (u8*)s);
            s32 dx = AT(s32, d, 4);
            s32 dy = AT(s32, d, 8);
            if (!IsHorizontalEdge(dx, dy)) {
                break;
            }
            break;
        }
        case 0:
            break;
        case 3:
            fixup(AT(u8*, rec, 4), (u8*)s);
            break;
        }
        rec = fixup(AT(u8*, rec, 8), (u8*)s);
    }
}
#pragma pop

void FlashMenu::BlendShapeRecord(_SHAPERECORD* out, _SHAPERECORD* a, _SHAPERECORD* b, f32 t) {
    u8 loop = 1;
    u8 skip = 0;
    do {
        switch (AT(u8, a, 0)) {
        case 0:
            loop = 0;
            break;
        case 1: {
            u8* ra = AT(u8*, a, 4);
            u8* rb = AT(u8*, b, 4);
            u8* ro = AT(u8*, out, 4);
            if ((ra[0] & 1) != 0) {
                AT(s32, ro, 4) = flcalcBlend(AT(s32, ra, 4), AT(s32, rb, 4), t);
                AT(s32, ro, 8) = flcalcBlend(AT(s32, ra, 8), AT(s32, rb, 8), t);
                if (AT(u8, b, 0) != 1) skip = 1;
            } else {
                skip = 1;
            }
            break;
        }
        case 2: {
            u8* ra = AT(u8*, a, 4);
            u8* rb = AT(u8*, b, 4);
            u8* ro = AT(u8*, out, 4);
            AT(s32, ro, 4) = flcalcBlend(AT(s32, ra, 4), AT(s32, rb, 4), t);
            AT(s32, ro, 8) = flcalcBlend(AT(s32, ra, 8), AT(s32, rb, 8), t);
            break;
        }
        case 3: {
            u8* ra = AT(u8*, a, 4);
            u8* rb = AT(u8*, b, 4);
            u8* ro = AT(u8*, out, 4);
            AT(s32, ro, 0) = flcalcBlend(AT(s32, ra, 0), AT(s32, rb, 0), t);
            AT(s32, ro, 4) = flcalcBlend(AT(s32, ra, 4), AT(s32, rb, 4), t);
            AT(s32, ro, 8) = flcalcBlend(AT(s32, ra, 8), AT(s32, rb, 8), t);
            AT(s32, ro, 0xC) = flcalcBlend(AT(s32, ra, 0xC), AT(s32, rb, 0xC), t);
            break;
        }
        }
        a = AT(_SHAPERECORD*, a, 8);
        out = AT(_SHAPERECORD*, out, 8);
        if (skip == 0) b = AT(_SHAPERECORD*, b, 8);
        skip = 0;
        if (AT(u32, a, 8) == 0) loop = 0;
    } while (loop != 0);
}

u32 FlashMenu::GetPlayFrame() {
    return curTime;
}

void FlashMenu::SetPlayFrame(u32 f) {
    curTime = f;
}
