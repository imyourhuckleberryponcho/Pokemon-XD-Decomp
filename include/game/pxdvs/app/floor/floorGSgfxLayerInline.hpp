inline void GSgfxLayer::fog(bool on) {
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

inline void GSgfxLayer::setFogRange(bool on, u16 range) {
    hw.fogRangeEnable = on;
    if (range != 0xFFFF) {
        hw.fogCenter = range;
    } else {
        GSgfxSize size;
        GSgfxVideoGetEFBSize(&size, 0);
        hw.fogCenter = size.w >> 1;
    }
    if (hw.fogEnable) {
        dirty[0].pe |= 0x200;
        dirty[1].pe |= 0x200;
        if (on) {
            dirty[0].pe |= 0x100;
            dirty[1].pe |= 0x100;
        }
        dirty[0].groups |= 0x40;
        dirty[1].groups |= 0x40;
    }
}

inline void GSgfxLayer::setFog(GSgfxFogType type, f32 start, f32 end, GSgfxColAu8 col) {
    hw.fogType = type;
    hw.fogStart = start;
    hw.fogEnd = end;
    *(u32*)&hw.fogColor = col.rgba;
    if (hw.fogEnable) {
        dirty[0].pe |= 0x40;
        dirty[0].groups |= 0x40;
        dirty[1].pe |= 0x40;
        dirty[1].groups |= 0x40;
    }
}
