#include <dolphin/types.h>

extern "C" {
void* GSmemAllocClr(u32 size);
void* memset(void* dst, int c, unsigned long n);
}

class GSmemPoolAllocator {
public:
    void dump();
    bool isRegistration(void* cell);
    u32 getFreeCell() const;
    void freeCell(void* cell);
    void* allocCell();
    void init(u32 num, u32 size);

    u32 m_used;
    u32 m_peak;
    u32 m_num;
    u32 m_cellSize;
    u8* m_start;
    u8* m_end;
    void** m_free;
};

#define POOL_MAX 32

static GSmemPoolAllocator _poolArea[POOL_MAX];
static u8 _poolAreaTail[0x10];

static void _setDabr(u32 addr);
static u32 _getDabr();

extern "C" {

u32 GSmemGetFreePool(GSmemPoolAllocator* pool) {
    if (pool != NULL) {
        return pool->getFreeCell();
    }
    return 0;
}

void GSmemDumpPool(GSmemPoolAllocator* pool) {
    int i;
    if (pool != NULL) {
        pool->dump();
        return;
    }
    for (i = 0; i < POOL_MAX; i++) {
        if (_poolArea[i].m_num != 0) {
            _poolArea[i].dump();
        }
    }
}

bool GSmemIsRegistrationPool(GSmemPoolAllocator* pool, void* cell) {
    return pool->isRegistration(cell);
}

void GSmemFreePool(GSmemPoolAllocator* pool, void* cell) {
    if (cell != NULL) {
        pool->freeCell(cell);
    }
}

void* GSmemAllocPool(GSmemPoolAllocator* pool) {
    GSmemPoolAllocator* p = pool;
    return p->allocCell();
}

GSmemPoolAllocator* GSmemCreatePool(u32 num, u32 size) {
    int i;
    for (i = 0; i < POOL_MAX; i++) {
        if (_poolArea[i].m_num == 0) {
            break;
        }
    }
    if (_poolArea[i].m_num != 0) {
        return NULL;
    }
    _poolArea[i].init(num, size);
    return &_poolArea[i];
}

void GSmemInitPool(void) {
    memset(_poolArea, 0, sizeof(_poolArea));
}

}

void GSmemPoolAllocator::dump() {}

bool GSmemPoolAllocator::isRegistration(void* cell) {
    if (cell == NULL) {
        return false;
    }
    if (cell >= m_start && cell < m_end) {
        return true;
    }
    return false;
}

u32 GSmemPoolAllocator::getFreeCell() const {
    return m_num - m_used;
}

void GSmemPoolAllocator::freeCell(void* cell) {
    if (cell != NULL) {
        u32 dabr;
        cell = (void**)cell - 1;
        void** link = (void**)cell;
        *link = m_free;
        m_used--;
        dabr = _getDabr();
        _setDabr(0);
        m_free = link;
        _setDabr(dabr);
    }
}

void* GSmemPoolAllocator::allocCell() {
    void** cell = m_free;
    u32 dabr = _getDabr();
    _setDabr(0);
    if (cell != NULL) {
        m_free = (void**)*cell;
    } else {
        _setDabr(dabr);
        return NULL;
    }
    _setDabr(dabr);
    memset(cell, 0, m_cellSize);
    m_used++;
    if (m_used > m_peak) {
        m_peak = m_used;
    }
    return cell + 1;
}

struct PoolCellLink {
    PoolCellLink* next;
};

void GSmemPoolAllocator::init(u32 num, u32 size) {
    u32 i;
    PoolCellLink* prev;
    PoolCellLink* cell;

#ifdef __MWERKS__
    m_num = num;
    m_cellSize = size = (size + 7) & ~3;
#else
    m_num = num;
    m_cellSize = size = (size + sizeof(void*) + 7) & ~7;
#endif
    m_start = (u8*)GSmemAllocClr((num + 1) * size);
    m_end = m_start + num * size;
    m_free = (void**)m_start;
    prev = NULL;
    i = 0;
    cell = (PoolCellLink*)m_start;
    for (; i < num; i++) {
        PoolCellLink* nextCell = (PoolCellLink*)((u8*)cell + size);
        prev = cell;
        cell->next = nextCell;
        cell = nextCell;
    }
    prev->next = NULL;
}

static void _setDabr(u32 addr) {}

static u32 _getDabr() {
    return 0;
}
