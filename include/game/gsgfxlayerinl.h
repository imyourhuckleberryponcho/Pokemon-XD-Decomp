#ifndef GAME_GSGFXLAYERINL_H
#define GAME_GSGFXLAYERINL_H

#include "game/gsgfxlayer.h"

#ifdef __cplusplus
extern "C" {
#endif
void GSgfxVideoGetEFBSize(u16* w, u16* h);
#ifdef __cplusplus
}
#endif

union GSgfxLayerColor {
    GSgfxLayerRGBA c;
    u32 rgba;
};

struct GSgfxColAs16 {
    s16 r, g, b, a;
};

struct GSgfxLayerInline : public GSgfxLayerData {
    inline void SetRenderPass(s32 pass)
    {
        if (curPass != pass) {
            curPass = pass;
            curFifo = &passes[curPass];
        }
    }

    inline void blendMode(s32 type, s32 src, s32 dst, bool selectPass)
    {
        if (type == 0) {
            if (selectPass == true) {
                SetRenderPass(0);
            }
            hw.blend[0] = 0;
            hw.blend[1] = 1;
            hw.blend[2] = 1;
            hw.blend[3] = 5;
        } else {
            if (selectPass == true) {
                SetRenderPass(1);
            }
            hw.blend[0] = type;
            hw.blend[1] = src;
            hw.blend[2] = dst;
            hw.blend[3] = 5;
        }
        dirty[0].pe |= 0x1;
        dirty[0].groups |= 0x40;
        dirty[1].pe |= 0x1;
        dirty[1].groups |= 0x40;
    }

    inline void blendMode(s32 type, s32 src, s32 dst, s32 logic, bool selectPass)
    {
        if (type == 0) {
            if (selectPass == true) {
                SetRenderPass(0);
            }
            hw.blend[0] = 0;
            hw.blend[1] = 1;
            hw.blend[2] = 1;
            hw.blend[3] = logic;
        } else {
            if (selectPass == true) {
                SetRenderPass(1);
            }
            hw.blend[0] = type;
            hw.blend[1] = src;
            hw.blend[2] = dst;
            hw.blend[3] = logic;
        }
        dirty[0].pe |= 0x1;
        dirty[0].groups |= 0x40;
        dirty[1].pe |= 0x1;
        dirty[1].groups |= 0x40;
    }

    inline void cullMode(s32 mode)
    {
        hw.cullMode = (GSgfxCullType)mode;
        dirty[0].raster |= 0x2;
        dirty[0].groups |= 0x2;
        dirty[1].raster |= 0x2;
        dirty[1].groups |= 0x2;
    }

    inline void alphaCompare(bool enable, s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1)
    {
        if (enable == true) {
            hw.alphaComp0 = comp0;
            hw.alphaRef0 = ref0;
            hw.alphaCmpOp = op;
            hw.alphaComp1 = comp1;
            hw.alphaRef1 = ref1;
            hw.zCompLoc = false;
        } else {
            hw.alphaComp0 = 7;
            hw.alphaRef0 = 0;
            hw.alphaCmpOp = 0;
            hw.alphaComp1 = 7;
            hw.alphaRef1 = 0;
            hw.zCompLoc = true;
        }
        dirty[0].pe |= 0x10;
        dirty[0].groups |= 0x40;
        dirty[1].pe |= 0x10;
        dirty[1].groups |= 0x40;
    }

    inline void zCompare(bool enable, s32 func)
    {
        if (enable == true) {
            hw.zEnable = true;
        } else {
            hw.zEnable = false;
        }
        hw.zFunc = func;
        dirty[0].pe |= 0x8;
        dirty[0].groups |= 0x40;
        dirty[1].pe |= 0x8;
        dirty[1].groups |= 0x40;
    }

    inline void pixelMode(bool colorUpdate, bool alphaUpdate, bool depthUpdate)
    {
        if (colorUpdate == true) {
            hw.colorUpdate = true;
        } else {
            hw.colorUpdate = false;
        }
        if (alphaUpdate == true) {
            hw.alphaUpdate = true;
        } else {
            hw.alphaUpdate = false;
        }
        if (depthUpdate == true) {
            hw.zUpdate = true;
        } else {
            hw.zUpdate = false;
        }
        dirty[0].pe |= 0x4;
        dirty[0].groups |= 0x40;
        dirty[1].pe |= 0x4;
        dirty[1].groups |= 0x40;
    }

    inline void fog(bool on)
    {
        hw.fogEnable = on;
        dirty[0].pe |= 0x40;
        dirty[1].pe |= 0x40;
        if (on) {
            dirty[0].pe |= 0x200;
            dirty[1].pe |= 0x200;
            if (hw.fogRangeEnable) {
                dirty[0].pe |= 0x100;
                dirty[1].pe |= 0x100;
            }
        }
        dirty[0].groups |= 0x40;
        dirty[1].groups |= 0x40;
    }

    inline void primitiveType(s32 type) { unk1998 = type; }

    inline void tgenUnitCount(u8 count)
    {
        hw.nTexGens = count;
        dirty[0].geom |= 0x1;
        dirty[0].groups |= 0x1;
        dirty[1].geom |= 0x1;
        dirty[1].groups |= 0x1;
    }

    inline void cunitChannelCount(u8 count)
    {
        hw.nChans = count;
        dirty[0].lightDirty |= 0x1;
        dirty[0].groups |= 0x4;
        dirty[1].lightDirty |= 0x1;
        dirty[1].groups |= 0x4;
    }

    inline void cunitColor(u8 channel, GSgfxLayerColor amb, GSgfxLayerColor mat)
    {
        *(u32*)&hw.amb[channel] = amb.rgba;
        *(u32*)&hw.mat[channel] = mat.rgba;
        dirty[0].amb |= 1 << channel;
        dirty[0].mat |= 1 << channel;
        dirty[0].groups |= 0x4;
        dirty[1].amb |= 1 << channel;
        dirty[1].mat |= 1 << channel;
        dirty[1].groups |= 0x4;
    }

    inline void tunitStageCount(u8 count)
    {
        hw.nTevStages = count;
        dirty[0].tev |= 0x1;
        dirty[0].groups |= 0x8;
        dirty[1].tev |= 0x1;
        dirty[1].groups |= 0x8;
    }

    inline void tunitMapping(u8 stage, u8 coord, u8 map, u8 channel)
    {
        hw.tevOrder[stage][0] = coord;
        hw.tevOrder[stage][1] = map;
        if (channel != 0xFF) {
            hw.tevOrder[stage][2] = channel + 4;
        } else {
            hw.tevOrder[stage][2] = 0xFF;
        }
        dirty[0].tevOrder |= 1 << stage;
        dirty[0].groups |= 0x8;
        dirty[1].tevOrder |= 1 << stage;
        dirty[1].groups |= 0x8;
    }

    inline void tunitColorArg(u8 stage, s32 a, s32 b, s32 c, s32 d)
    {
        hw.colorIn[stage][0] = a;
        hw.colorIn[stage][1] = b;
        hw.colorIn[stage][2] = c;
        hw.colorIn[stage][3] = d;
        dirty[0].colorIn |= 1 << stage;
        dirty[0].groups |= 0x8;
        dirty[1].colorIn |= 1 << stage;
        dirty[1].groups |= 0x8;
    }

    inline void tunitAlphaArg(u8 stage, s32 a, s32 b, s32 c, s32 d)
    {
        hw.alphaIn[stage][0] = a;
        hw.alphaIn[stage][1] = b;
        hw.alphaIn[stage][2] = c;
        hw.alphaIn[stage][3] = d;
        dirty[0].alphaIn |= 1 << stage;
        dirty[0].groups |= 0x8;
        dirty[1].alphaIn |= 1 << stage;
        dirty[1].groups |= 0x8;
    }

    inline void tunitColorOp(u8 stage, s32 op, s32 bias, s32 scale, bool clamp, s32 reg)
    {
        hw.colorOp[stage].op = op;
        hw.colorOp[stage].bias = bias;
        hw.colorOp[stage].scale = scale;
        hw.colorOp[stage].clamp = clamp;
        hw.colorOp[stage].reg = reg;
        dirty[0].colorOp |= 1 << stage;
        dirty[0].groups |= 0x8;
        dirty[1].colorOp |= 1 << stage;
        dirty[1].groups |= 0x8;
    }

    inline void tunitAlphaOp(u8 stage, s32 op, s32 bias, s32 scale, bool clamp, s32 reg)
    {
        hw.alphaOp[stage].op = op;
        hw.alphaOp[stage].bias = bias;
        hw.alphaOp[stage].scale = scale;
        hw.alphaOp[stage].clamp = clamp;
        hw.alphaOp[stage].reg = reg;
        dirty[0].alphaOp |= 1 << stage;
        dirty[0].groups |= 0x8;
        dirty[1].alphaOp |= 1 << stage;
        dirty[1].groups |= 0x8;
    }

    inline void tunitReg(s32 reg, GSgfxLayerColor color)
    {
        hw.tevColor[reg].type = 0;
        *(u32*)&hw.tevColor[reg].v.c = color.rgba;
        dirty[0].tevColor |= 1 << reg;
        dirty[0].groups |= 0x8;
        dirty[1].tevColor |= 1 << reg;
        dirty[1].groups |= 0x8;
    }

    inline void tunitReg(s32 reg, GSgfxColAs16 color)
    {
        hw.tevColor[reg].type = 1;
#define GSGFX_CLAMP_S10(c) (((c) > -1024 ? (c) : -1024) < 1023 ? ((c) > -1024 ? (c) : -1024) : 1023)
        hw.tevColor[reg].v.s10[0] = GSGFX_CLAMP_S10(color.r);
        hw.tevColor[reg].v.s10[1] = GSGFX_CLAMP_S10(color.g);
        hw.tevColor[reg].v.s10[2] = GSGFX_CLAMP_S10(color.b);
        hw.tevColor[reg].v.s10[3] = GSGFX_CLAMP_S10(color.a);
#undef GSGFX_CLAMP_S10
        dirty[0].tevColor |= 1 << reg;
        dirty[0].groups |= 0x8;
        dirty[1].tevColor |= 1 << reg;
        dirty[1].groups |= 0x8;
    }

    inline void orthographicProjection(const f32 m[4][4])
    {
        hw.projType = 1;
        hw.proj[0] = m[0][0];
        hw.proj[1] = m[0][3];
        hw.proj[2] = m[1][1];
        hw.proj[3] = m[1][3];
        hw.proj[4] = m[2][2];
        hw.proj[5] = m[2][3];
    }

    inline void projectionDepthRange(f32 nearZ, f32 farZ)
    {
        hw.fogNear = nearZ;
        hw.fogFar = farZ;
        if (hw.fogEnable) {
            if (hw.fogRangeEnable) {
                dirty[0].pe |= 0x100;
                dirty[1].pe |= 0x100;
            }
            dirty[0].pe |= 0x40;
            dirty[0].groups |= 0x40;
            dirty[1].pe |= 0x40;
            dirty[1].groups |= 0x40;
        }
        dirty[0].geom |= 0x20;
        dirty[0].groups |= 0x1;
        dirty[1].geom |= 0x20;
        dirty[1].groups |= 0x1;
    }

    inline void scissor()
    {
        hw.scissor[0] = 0;
        hw.scissor[1] = 0;
        GSgfxVideoGetEFBSize(&hw.scissor[2], &hw.scissor[3]);
        dirty[0].raster |= 0x1;
        dirty[0].groups |= 0x2;
        dirty[1].raster |= 0x1;
        dirty[1].groups |= 0x2;
    }

    inline void tunitKColorSel(u8 stage, s32 sel)
    {
        hw.kcsel[stage] = sel;
        dirty[0].kcsel |= 1 << stage;
        dirty[0].groups |= 0x10;
        dirty[1].kcsel |= 1 << stage;
        dirty[1].groups |= 0x10;
    }

    inline void tunitKAlphaSel(u8 stage, s32 sel)
    {
        hw.kasel[stage] = sel;
        dirty[0].kasel |= 1 << stage;
        dirty[0].groups |= 0x10;
        dirty[1].kasel |= 1 << stage;
        dirty[1].groups |= 0x10;
    }

    inline void tunitKColor(s32 reg, GSgfxLayerColor color)
    {
        *(u32*)&hw.kcolor[reg] = color.rgba;
        dirty[0].kcolor |= 1 << reg;
        dirty[0].groups |= 0x10;
        dirty[1].kcolor |= 1 << reg;
        dirty[1].groups |= 0x10;
    }

    inline void tunitSwapMode(u8 stage, s32 rasSel, s32 texSel)
    {
        hw.swapSel[stage][0] = rasSel;
        hw.swapSel[stage][1] = texSel;
        dirty[0].swapSel |= 1 << stage;
        dirty[0].groups |= 0x20;
        dirty[1].swapSel |= 1 << stage;
        dirty[1].groups |= 0x20;
    }

    inline void tunitSwapSel(s32 table, s32 r, s32 g, s32 b, s32 a)
    {
        hw.swapTab[table][0] = r;
        hw.swapTab[table][1] = g;
        hw.swapTab[table][2] = b;
        hw.swapTab[table][3] = a;
        dirty[0].swapTab |= 1 << table;
        dirty[0].groups |= 0x20;
        dirty[1].swapTab |= 1 << table;
        dirty[1].groups |= 0x20;
    }

    inline void tunitIndStageCount(u8 count)
    {
        hw.nIndStages = count;
        dirty[0].indStage |= 0x1;
        dirty[0].groups |= 0x80;
        dirty[1].indStage |= 0x1;
        dirty[1].groups |= 0x80;
    }

    inline void clipMode(s32 mode)
    {
        hw.clipMode = mode;
        dirty[0].raster |= 0x4;
        dirty[0].groups |= 0x2;
        dirty[1].raster |= 0x4;
        dirty[1].groups |= 0x2;
    }

    inline void indTexOrder(u8 stage, s32 coord, s32 map)
    {
        hw.indOrder[stage][0] = coord;
        hw.indOrder[stage][1] = map;
        dirty[0].indOrder |= 1 << stage;
        dirty[0].groups |= 0x80;
        dirty[1].indOrder |= 1 << stage;
        dirty[1].groups |= 0x80;
    }

    inline void indTexCoordScale(u8 stage, s32 scaleS, s32 scaleT)
    {
        hw.indScale[stage][0] = scaleS;
        hw.indScale[stage][1] = scaleT;
        dirty[0].indScale |= 1 << stage;
        dirty[0].groups |= 0x80;
        dirty[1].indScale |= 1 << stage;
        dirty[1].groups |= 0x80;
    }

    inline void tunitIndWarp(u8 stage, u8 indStage, u8 signMod, u8 wrap, s32 mtx)
    {
        hw.ind[stage].type = 2;
        hw.ind[stage].v.warp.indId = indStage;
        hw.ind[stage].v.warp.signMod = signMod;
        hw.ind[stage].v.warp.wrap = wrap;
        hw.ind[stage].v.warp.mtx = mtx;
        dirty[0].ind |= 1 << stage;
        dirty[0].groups |= 0x8;
        dirty[1].ind |= 1 << stage;
        dirty[1].groups |= 0x8;
    }

    inline void texSelect(u8 map, GStexture* tex)
    {
        if ((GStexture*)dirty[0].tex[map] != tex || (GStexture*)dirty[1].tex[map] != tex || ((u8*)tex)[7] != 0) {
            dirty[0].tex[map] = (GSgfxTex*)tex;
            dirty[0].texMask |= 1 << map;
            dirty[1].tex[map] = (GSgfxTex*)tex;
            dirty[1].texMask |= 1 << map;
        }
    }
};

#endif
