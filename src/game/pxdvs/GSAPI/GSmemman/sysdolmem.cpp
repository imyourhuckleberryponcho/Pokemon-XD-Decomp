#include <dolphin/types.h>
#include "game/gcdata.h"

class GSmemPoolAllocator {
public:
    bool isRegistration(void* cell);
    void freeCell(void* cell);
    void* allocCell();
};

extern "C" {
u32 GSmemGetLargestFree(void);
void GSmemFree(void* ptr);
void* GSmemAlloc(u32 size);
GSmemPoolAllocator* GSmemCreatePool(u32 num, u32 size);
void HSD_SetInitParameter(s32 param, ...);
GSmemPoolAllocator* GSmemGetSysdolAllocator(u32 size);
}

GSmemPoolAllocator* _Sysdol8Allocator;
GSmemPoolAllocator* _Sysdol12Allocator;
GSmemPoolAllocator* _Sysdol20Allocator;
GSmemPoolAllocator* _Sysdol28Allocator;
GSmemPoolAllocator* _Sysdol48Allocator;

static BOOL _memCheckOwnCallback(void* ptr) {
    return TRUE;
}

static void _memClearCallback() {}

static u32 _memGetRemainCallback() {
    return GSmemGetLargestFree();
}

static void _memFreeCallback(void* ptr) {
    if (ptr == NULL) {
        return;
    }
#ifndef __MWERKS__
    if (_Sysdol8Allocator->isRegistration(ptr)) {
        _Sysdol8Allocator->freeCell(ptr);
        return;
    }
#endif
    if (_Sysdol12Allocator->isRegistration(ptr)) {
        _Sysdol12Allocator->freeCell(ptr);
    } else if (_Sysdol20Allocator->isRegistration(ptr)) {
        _Sysdol20Allocator->freeCell(ptr);
    } else if (_Sysdol28Allocator->isRegistration(ptr)) {
        _Sysdol28Allocator->freeCell(ptr);
    } else if (_Sysdol48Allocator->isRegistration(ptr)) {
        _Sysdol48Allocator->freeCell(ptr);
    } else {
        GSmemFree(ptr);
    }
}

static void* _memAllocCallback(u32 size, u32, u32) {
    void* ptr;
    GSmemPoolAllocator* allocator;

    if (size == 0) {
        return NULL;
    }
    if (size < 0x40) {
        allocator = GSmemGetSysdolAllocator(size);
        if (allocator != NULL) {
            ptr = allocator->allocCell();
            if (ptr != NULL) {
                return ptr;
            }
        }
    }
    ptr = GSmemAlloc(size);
    return ptr;
}

extern "C" {

GSmemPoolAllocator* GSmemGetSysdolAllocator(u32 size) {
#ifndef __MWERKS__
    if (size <= 16) return _Sysdol8Allocator;
    if (size <= 24) return _Sysdol12Allocator;
    if (size <= 40) return _Sysdol20Allocator;
    if (size <= 56) return _Sysdol28Allocator;
    if (size <= 96) return _Sysdol48Allocator;
    return NULL;
#endif
    GSmemPoolAllocator* allocator = NULL;
    switch (size) {
    case 8:
        allocator = _Sysdol8Allocator;
        break;
    case 12:
        allocator = _Sysdol12Allocator;
        break;
    case 20:
        allocator = _Sysdol20Allocator;
        break;
    case 28:
        allocator = _Sysdol28Allocator;
        break;
    case 48:
        allocator = _Sysdol48Allocator;
        break;
    }
    return allocator;
}

#ifndef __MWERKS__
void* GSmemGetSysdolAllocatorGC(u32 pc, u32 gc) {
    GSmemPoolAllocator* allocator = NULL;
    u32 cell = 0;
    switch (gc) {
    case 8: allocator = _Sysdol8Allocator; cell = 16; break;
    case 12: allocator = _Sysdol12Allocator; cell = 24; break;
    case 20: allocator = _Sysdol20Allocator; cell = 40; break;
    case 28: allocator = _Sysdol28Allocator; cell = 56; break;
    case 48: allocator = _Sysdol48Allocator; cell = 96; break;
    }
    if (allocator != NULL && pc <= cell) {
        return allocator;
    }
    return GSmemGetSysdolAllocator(pc);
}
#endif

void GSmemInitSysdolAllocator(void) {
#ifdef __MWERKS__
    _Sysdol8Allocator = GSmemCreatePool(4000, 8);
    _Sysdol12Allocator = GSmemCreatePool(8000, 12);
    _Sysdol20Allocator = GSmemCreatePool(3000, 20);
    _Sysdol28Allocator = GSmemCreatePool(5000, 28);
    _Sysdol48Allocator = GSmemCreatePool(5000, 48);
#else
    _Sysdol8Allocator = GSmemCreatePool(4000, GC_SIZE(16, 8));
    _Sysdol12Allocator = GSmemCreatePool(8000, GC_SIZE(24, 12));
    _Sysdol20Allocator = GSmemCreatePool(3000, GC_SIZE(40, 20));
    _Sysdol28Allocator = GSmemCreatePool(5000, GC_SIZE(56, 28));
    _Sysdol48Allocator = GSmemCreatePool(5000, GC_SIZE(96, 48));
#endif
    HSD_SetInitParameter(2, _memAllocCallback, _memFreeCallback, _memGetRemainCallback, _memClearCallback,
                         _memCheckOwnCallback, (void*)0);
}

}
