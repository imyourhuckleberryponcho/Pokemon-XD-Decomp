#include <dolphin/types.h>
#include <game/gcdata.h>
#include <dolphin/gx/GXEnum.h>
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
struct GSgfxParseCallbackList;
struct GSgfxParseCallbacks;
enum GSgfxPrimType { GSgfxPrimType_draft_dummy };
struct GSgfxVF;
struct _HSD_VtxDescList;

extern "C" {

static u32 _dlPrimType = 0x90;

extern "C" {
struct GSgfxParseCallbackList {
    void (*begin)(GSgfxPrimType prim, u16 count, u32 attrs, void* user);
    void (*beginVertex)(void* user);
    void (*vertexAttr)(u32 attr, void* data, void* user);
    void (*endVertex)(void* user);
    void (*end)(void* user);
};
struct GSgfxParseCallbacks {
    u8 _draft[1];
};
struct GSgfxVF {
    u8 _draft[1];
};
struct _HSD_VtxDescList {
    gc_enum32(GXAttr) attr;
    gc_enum32(GXAttrType) attr_type;
    gc_enum32(GXCompCnt) comp_cnt;
    gc_enum32(GXCompType) comp_type;
    u8 frac;
    gc_be16 stride;
    gc_ptr32(void) vertex;
};

extern "C" {
asm void DCFlushRange(register void* addr, register u32 nBytes);
struct GSgfxDL;
void GSgfxDLBegin(GSgfxDL* dl, GSgfxVF* vf, u16 surfaces, u16 verts);
void GSgfxDLBeginSurface(u16 count);
void GSgfxDLCreate(void* p0, s32 prim, void* p2, u16 count);
void GSgfxDLEnd();
void GSgfxDLFree(void *p0);
void GSgfxParseDisplayList(_HSD_VtxDescList* desc, u8* ptr, u32 size, GSgfxParseCallbackList* callbacks, void* user);
void GSlogWrite(const char*, ...);
void* GSmemAllocAlign(u32 size, u32 align);
void GSmemFree(void* ptr);
s32 GSmemShrink(void*, s32);
void GXBeginDisplayList(void* list, u32 size);
u32 GXEndDisplayList(void);
void GXResetWriteGatherPipe(void);
void* memset(void* dst, int val, size_t n);
}
extern "C++" {
static u16 _dlCalculateStride(GSgfxVF* p0);
static u8* _dlParseSurface(GSgfxPrimType prim, _HSD_VtxDescList* desc, u8* ptr, u16 count, GSgfxParseCallbackList* callbacks, void* user);
static u8* _dlParseVertex(_HSD_VtxDescList* p0, unsigned char* p1, GSgfxParseCallbackList* p2, void* p3);
}
struct GSgfxDL {
    u16 flags;
    u16 stride;
    u8* data;
    u32 size;
    GSgfxVF* vf;
};
struct GSgfxVFHead {
    u32 unk0;
    u32 vat;
};

static void* _dlCurPtr;
s8 gsgfx_dl_buildingDList;
}

extern "C" {
union DLWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
};
#ifdef __MWERKS__
#define DLFifo (*(volatile DLWGPipe*)0xCC008000)
#else
#define DLFifo GXWGFifo
#endif

}

extern "C++" {
extern "C++" {
#pragma peephole off
#pragma push
#pragma opt_lifetimes off
#pragma pop
#pragma peephole reset
}

extern "C++" {
struct DLVtxAttrFmt {
    u32 attr;
    s32 cnt;
    s32 type;
    s32 frac;
};
struct DLVtxDesc {
    s32 attr;
    s32 type;
};

static u16 _dlCalculateStride(GSgfxVF* vf) {
    DLVtxAttrFmt* fmt = (DLVtxAttrFmt*)((u8*)vf + 8);
    DLVtxDesc* desc = (DLVtxDesc*)((u8*)vf + 0x1B8);
    u16 stride = 0;
    u16 n;

    for (; desc->attr != 0xFF; fmt++, desc++) {
        switch (desc->type) {
        case 1:
            switch (fmt->attr) {
            case 0:
                stride += 1;
                break;
            case 9:
                if (fmt->cnt == 0) {
                    n = 2;
                } else if (fmt->cnt == 1) {
                    n = 3;
                }
                switch (fmt->type) {
                case 0:
                case 1:
                    stride += n;
                    break;
                case 2:
                case 3:
                    stride += n * 2;
                    break;
                case 4:
                    stride += n * 4;
                    break;
                }
                break;
            case 10:
                if (fmt->cnt == 0) {
                    n = 3;
                }
                switch (fmt->type) {
                case 1:
                    stride += n;
                    break;
                case 3:
                    stride += n * 2;
                    break;
                case 4:
                    stride += n * 4;
                    break;
                }
                break;
            case 11:
            case 12:
                switch (fmt->type) {
                case 0:
                case 3:
                    stride += 2;
                    break;
                case 1:
                case 4:
                    stride += 3;
                    break;
                case 2:
                case 5:
                    stride += 4;
                    break;
                }
                break;
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
                if (fmt->cnt == 0) {
                    n = 1;
                } else if (fmt->cnt == 1) {
                    n = 2;
                }
                switch (fmt->type) {
                case 0:
                case 1:
                    stride += n;
                    break;
                case 2:
                case 3:
                    stride += n * 2;
                    break;
                case 4:
                    stride += n * 4;
                    break;
                }
                break;
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
                break;
            }
            break;
        case 2:
            stride += 1;
            break;
        case 3:
            stride += 2;
            break;
        }
    }
    return stride;
}

enum GSgfxParseFlags {
    GS_GFX_PARSE_ATTRIBUTE_PNMTXIDX = 0x1,
    GS_GFX_PARSE_ATTRIBUTE_POSITION = 0x2,
    GS_GFX_PARSE_ATTRIBUTE_NORMAL = 0x4,
    GS_GFX_PARSE_ATTRIBUTE_NBT = 0x8,
    GS_GFX_PARSE_ATTRIBUTE_COLOR0 = 0x10,
    GS_GFX_PARSE_ATTRIBUTE_COLOR1 = 0x20,
    GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX = 0x40,
    GS_GFX_PARSE_ATTRIBUTE_TEX0 = 0x80,
    GS_GFX_PARSE_ATTRIBUTE_TEX1 = 0x100,
    GS_GFX_PARSE_ATTRIBUTE_TEX2 = 0x200,
    GS_GFX_PARSE_ATTRIBUTE_TEX3 = 0x400,
    GS_GFX_PARSE_ATTRIBUTE_TEX4 = 0x800,
    GS_GFX_PARSE_ATTRIBUTE_TEX5 = 0x1000,
    GS_GFX_PARSE_ATTRIBUTE_TEX6 = 0x2000,
    GS_GFX_PARSE_ATTRIBUTE_TEX7 = 0x4000,
    GS_GFX_PARSE_FORMAT_U8 = 0x10000,
    GS_GFX_PARSE_FORMAT_S8 = 0x20000,
    GS_GFX_PARSE_FORMAT_U16 = 0x40000,
    GS_GFX_PARSE_FORMAT_S16 = 0x80000,
    GS_GFX_PARSE_FORMAT_F32 = 0x100000,
    GS_GFX_PARSE_FORMAT_RGB565 = 0x200000,
    GS_GFX_PARSE_FORMAT_RGB8 = 0x400000,
    GS_GFX_PARSE_FORMAT_RGBX8 = 0x800000,
    GS_GFX_PARSE_FORMAT_RGBA4 = 0x1000000,
    GS_GFX_PARSE_FORMAT_RGBA6 = 0x2000000,
    GS_GFX_PARSE_FORMAT_RGBA8 = 0x4000000,
    GS_GFX_PARSE_COMPONENTS_1 = 0x10000000,
    GS_GFX_PARSE_COMPONENTS_2 = 0x20000000,
    GS_GFX_PARSE_COMPONENTS_3 = 0x40000000,
    GS_GFX_PARSE_COMPONENTS_4 = 0x80000000
};

static u8* _dlParseVertex(_HSD_VtxDescList* desc, u8* ptr, GSgfxParseCallbackList* callbacks, void* user) {
    GXCompType compType;
    u32 size;
    u32 attrFlag;
    GSgfxParseFlags formatFlag;
    u32 compFlag;
    u16 index;
    void* data;

    switch (desc->attr) {
    case GX_VA_PNMTXIDX:
    case GX_VA_TEX0MTXIDX:
    case GX_VA_TEX1MTXIDX:
    case GX_VA_TEX2MTXIDX:
    case GX_VA_TEX3MTXIDX:
    case GX_VA_TEX4MTXIDX:
    case GX_VA_TEX5MTXIDX:
    case GX_VA_TEX6MTXIDX:
    case GX_VA_TEX7MTXIDX:
        data = ptr;
        formatFlag = GS_GFX_PARSE_FORMAT_U8;
        compFlag = GS_GFX_PARSE_COMPONENTS_1;
        switch (desc->attr) {
        case GX_VA_PNMTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_PNMTXIDX; break;
        case GX_VA_TEX0MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        case GX_VA_TEX1MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        case GX_VA_TEX2MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        case GX_VA_TEX3MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        case GX_VA_TEX4MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        case GX_VA_TEX5MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        case GX_VA_TEX6MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        case GX_VA_TEX7MTXIDX: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEXMTXIDX; break;
        }
        ptr += 1;
        break;
    case GX_VA_POS:
    case GX_VA_NRM:
    case GX_VA_CLR0:
    case GX_VA_CLR1:
    case GX_VA_TEX0:
    case GX_VA_TEX1:
    case GX_VA_TEX2:
    case GX_VA_TEX3:
    case GX_VA_TEX4:
    case GX_VA_TEX5:
    case GX_VA_TEX6:
    case GX_VA_TEX7:
    case GX_VA_NBT:
        if (desc->attr == GX_VA_CLR0 || desc->attr == GX_VA_CLR1) {
            attrFlag = (desc->attr == GX_VA_CLR0) ? GS_GFX_PARSE_ATTRIBUTE_COLOR0 : GS_GFX_PARSE_ATTRIBUTE_COLOR1;
            compType = (GXCompType)(s32)desc->comp_type;
            compFlag = GS_GFX_PARSE_COMPONENTS_1;
            switch (compType) {
            case GX_RGB565: formatFlag = GS_GFX_PARSE_FORMAT_RGB565; break;
            case GX_RGB8: formatFlag = GS_GFX_PARSE_FORMAT_RGB8; break;
            case GX_RGBX8: formatFlag = GS_GFX_PARSE_FORMAT_RGBX8; break;
            case GX_RGBA4: formatFlag = GS_GFX_PARSE_FORMAT_RGBA4; break;
            case GX_RGBA6: formatFlag = GS_GFX_PARSE_FORMAT_RGBA6; break;
            case GX_RGBA8: formatFlag = GS_GFX_PARSE_FORMAT_RGBA8; break;
            }
        } else {
            u32 scalarFlag;
            GXCompType rawType = (GXCompType)(s32)desc->comp_type;
            switch (rawType) {
            case GX_U8: scalarFlag = GS_GFX_PARSE_FORMAT_U8; break;
            case GX_S8: scalarFlag = GS_GFX_PARSE_FORMAT_S8; break;
            case GX_U16: scalarFlag = GS_GFX_PARSE_FORMAT_U16; break;
            case GX_S16: scalarFlag = GS_GFX_PARSE_FORMAT_S16; break;
            case GX_F32: scalarFlag = GS_GFX_PARSE_FORMAT_F32; break;
            }
            formatFlag = (GSgfxParseFlags)scalarFlag;
            switch (desc->attr) {
            case GX_VA_POS:
                attrFlag = GS_GFX_PARSE_ATTRIBUTE_POSITION;
                if (desc->comp_cnt == GX_POS_XY) {
                    compFlag = GS_GFX_PARSE_COMPONENTS_2;
                } else {
                    compFlag = GS_GFX_PARSE_COMPONENTS_3;
                }
                break;
            case GX_VA_NRM:
                attrFlag = GS_GFX_PARSE_ATTRIBUTE_NORMAL;
                if (desc->comp_cnt == GX_NRM_XYZ) {
                    compFlag = GS_GFX_PARSE_COMPONENTS_3;
                }
                break;
            case GX_VA_NBT:
                attrFlag = GS_GFX_PARSE_ATTRIBUTE_NBT;
                if (desc->comp_cnt == GX_NRM_NBT) {
                    compFlag = GS_GFX_PARSE_COMPONENTS_3;
                }
                break;
            case GX_VA_TEX0:
            case GX_VA_TEX1:
            case GX_VA_TEX2:
            case GX_VA_TEX3:
            case GX_VA_TEX4:
            case GX_VA_TEX5:
            case GX_VA_TEX6:
            case GX_VA_TEX7:
                switch (desc->attr) {
                case GX_VA_TEX0: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX0; break;
                case GX_VA_TEX1: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX1; break;
                case GX_VA_TEX2: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX2; break;
                case GX_VA_TEX3: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX3; break;
                case GX_VA_TEX4: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX4; break;
                case GX_VA_TEX5: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX5; break;
                case GX_VA_TEX6: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX6; break;
                case GX_VA_TEX7: attrFlag = GS_GFX_PARSE_ATTRIBUTE_TEX7; break;
                }
                if (desc->comp_cnt == GX_TEX_S) {
                    compFlag = GS_GFX_PARSE_COMPONENTS_1;
                } else {
                    compFlag = GS_GFX_PARSE_COMPONENTS_2;
                }
                break;
            }
        }

        if (desc->attr_type == GX_DIRECT) {
            data = ptr;
            switch (formatFlag) {
            case GS_GFX_PARSE_FORMAT_U8:
            case GS_GFX_PARSE_FORMAT_S8:
                size = 1;
                break;
            case GS_GFX_PARSE_FORMAT_U16:
            case GS_GFX_PARSE_FORMAT_S16:
            case GS_GFX_PARSE_FORMAT_RGB565:
            case GS_GFX_PARSE_FORMAT_RGBA4:
                size = 2;
                break;
            case GS_GFX_PARSE_FORMAT_RGB8:
            case GS_GFX_PARSE_FORMAT_RGBA6:
                size = 3;
                break;
            case GS_GFX_PARSE_FORMAT_F32:
            case GS_GFX_PARSE_FORMAT_RGBX8:
            case GS_GFX_PARSE_FORMAT_RGBA8:
                size = 4;
                break;
            }
            switch (compFlag) {
            case GS_GFX_PARSE_COMPONENTS_1:
                break;
            case GS_GFX_PARSE_COMPONENTS_2:
                size *= 2;
                break;
            case GS_GFX_PARSE_COMPONENTS_3:
                size *= 3;
                break;
            case GS_GFX_PARSE_COMPONENTS_4:
                size *= 4;
                break;
            }
            ptr += size;
        } else {
            if (desc->attr_type == GX_INDEX8) {
                index = *ptr;
                ptr += 1;
            } else {
#ifdef __MWERKS__
                index = *(u16*)ptr;
#else
                index = gc_rd16(ptr);
#endif
                ptr += 2;
            }
            data = (u8*)desc->vertex + index * desc->stride;
        }
        break;
    }

    if (callbacks->vertexAttr != 0) {
        callbacks->vertexAttr(attrFlag | formatFlag | compFlag, data, user);
    }
    return ptr;
}

static u8* _dlParseSurface(GSgfxPrimType prim, _HSD_VtxDescList* desc, u8* ptr, u16 count, GSgfxParseCallbackList* callbacks, void* user) {
    _HSD_VtxDescList* it;
    u32 mask;
    s32 attr;

    mask = 0;
    it = desc;
    while ((attr = it->attr) != 0xff) {
        switch (attr) {
        case 0:
            mask |= 1;
            break;
        case 1:
            mask |= 0x40;
            break;
        case 9:
            mask |= 2;
            break;
        case 10:
            mask |= 4;
            break;
        case 25:
            mask |= 8;
            break;
        case 11:
            mask |= 0x10;
            break;
        case 12:
            mask |= 0x20;
            break;
        case 13:
            mask |= 0x80;
            break;
        case 14:
            mask |= 0x100;
            break;
        case 15:
            mask |= 0x200;
            break;
        case 16:
            mask |= 0x400;
            break;
        case 17:
            mask |= 0x800;
            break;
        case 18:
            mask |= 0x1000;
            break;
        case 19:
            mask |= 0x2000;
            break;
        case 20:
            mask |= 0x4000;
            break;
        }
        it++;
    }

    if (callbacks->begin != 0) {
        callbacks->begin(prim, count, mask, user);
    }

    while (count-- != 0) {
        if (callbacks->beginVertex != 0) {
            callbacks->beginVertex(user);
        }
        it = desc;
        while (it->attr != 0xff) {
            ptr = _dlParseVertex(it, ptr, callbacks, user);
            it++;
        }
        if (callbacks->endVertex != 0) {
            callbacks->endVertex(user);
        }
    }

    if (callbacks->end != 0) {
        callbacks->end(user);
    }
    return ptr;
}
extern "C" {

extern "C" {
void GSgfxDLCreate(void* p0, s32 prim, void* p2, u16 count) {
    GSgfxDL* dl = (GSgfxDL*)p0;
    GSgfxVF* vf = (GSgfxVF*)p2;
    u8* cmd;

    dl->stride = _dlCalculateStride(vf);
    dl->size = (count * dl->stride + 0x22) & ~0x1F;
    dl->data = (u8*)GSmemAllocAlign(dl->size, 0x20);
    if (dl->data == NULL) {
        GSlogWrite("GSgfxDL Warning: unable to allocate display list memory of (%d) bytes\n", dl->size);
        dl->size = 0;
        return;
    }
    memset(dl->data, 0, dl->size);
    dl->vf = vf;
    cmd = dl->data;
    switch (prim) {
    case 0xB8:
        cmd[0] = 0xB8;
        break;
    case 0xA8:
        cmd[0] = 0xA8;
        break;
    case 0xB0:
        cmd[0] = 0xB0;
        break;
    case 0x90:
        cmd[0] = 0x90;
        break;
    case 0x98:
        cmd[0] = 0x98;
        break;
    case 0xA0:
        cmd[0] = 0xA0;
        break;
    case 0x80:
        cmd[0] = 0x80;
        break;
    }
    cmd[0] |= ((GSgfxVFHead*)vf)->vat;
#ifdef __MWERKS__
    *(u16*)(cmd + 1) = count;
#else
    gc_wr16(cmd + 1, count);
#endif
    dl->flags |= 7;
}
}

extern "C" {
void GSgfxDLFree(void *p0) {
    if (((GSgfxDL*)p0)->flags & 1) {
        GSmemFree(((GSgfxDL*)p0)->data);
        ((GSgfxDL*)p0)->data = NULL;
        ((GSgfxDL*)p0)->flags = (u16) (((GSgfxDL*)p0)->flags & 0xFFFE);
    }
}
}

extern "C" {
void GSgfxDLBegin(GSgfxDL* dl, GSgfxVF* vf, u16 surfaces, u16 verts) {
    dl->stride = _dlCalculateStride(vf);
    dl->size = (surfaces * 32 + verts * dl->stride + 0x40 + 0x1F) & ~0x1F;
    dl->data = (u8*)GSmemAllocAlign(dl->size, 0x20);
    memset(dl->data, 0, dl->size);
    DCFlushRange(dl->data, dl->size);
    dl->vf = vf;
    GXBeginDisplayList(dl->data, dl->size);
    GXResetWriteGatherPipe();
    dl->flags |= 1;
    gsgfx_dl_buildingDList = 1;
    _dlCurPtr = dl;
}
}

extern "C" {
void GSgfxDLEnd() {
    s32 temp_r3;

    temp_r3 = GXEndDisplayList();
    GSmemShrink(((GSgfxDL*)_dlCurPtr)->data, temp_r3);
    ((GSgfxDL*)_dlCurPtr)->size = temp_r3;
    gsgfx_dl_buildingDList = 0;
    _dlCurPtr = NULL;
}
}

void GSgfxDLPrimitiveType(u32 value) {
    _dlPrimType = value;
}

void GSgfxDLBeginSurface(u16 count) {
    u32 vat = ((GSgfxVFHead*)((GSgfxDL*)_dlCurPtr)->vf)->vat;
    vat = _dlPrimType | vat;
    DLFifo.u8 = vat;
    DLFifo.u16 = count;
}

void GSgfxDLEndSurface(void) {
}

void GSgfxParseDisplayList(_HSD_VtxDescList* desc, u8* ptr, u32 size, GSgfxParseCallbackList* callbacks, void* user) {
    s32 prim;
    u8* end;
    u16 count;
    s32 cmd;

    end = ptr + size;
    while (ptr < end) {
        cmd = *ptr++ & 0xF8;
        switch (cmd) {
        case 0x00:
            break;
        case 0x80:
        case 0x90:
        case 0x98:
        case 0xA0:
        case 0xA8:
        case 0xB0:
        case 0xB8:
#ifdef __MWERKS__
            count = *(u16*)ptr;
#else
            count = gc_rd16(ptr);
#endif
            ptr = (u8*)((u16*)ptr + 1);
            switch (cmd) {
            case 0xB8:
                prim = 0xB8;
                break;
            case 0xA8:
                prim = 0xA8;
                break;
            case 0xB0:
                prim = 0xB0;
                break;
            case 0x90:
                prim = 0x90;
                break;
            case 0x98:
                prim = 0x98;
                break;
            case 0xA0:
                prim = 0xA0;
                break;
            case 0x80:
                prim = 0x80;
                break;
            }
            ptr = _dlParseSurface((GSgfxPrimType)prim, desc, ptr, count, callbacks, user);
            break;
        case 0x61:
            ptr += 4;
            break;
        default:
            return;
        }
    }
}
}
}
}

}
