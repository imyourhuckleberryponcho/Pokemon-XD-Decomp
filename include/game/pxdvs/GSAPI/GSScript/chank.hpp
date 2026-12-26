#ifndef GAME_GSSCRIPT_CHANK_HPP
#define GAME_GSSCRIPT_CHANK_HPP

#include <dolphin/types.h>

class CChank {
public:
    char* m_data;
    char* m_end;
    s32 m_count;

    CChank();
    virtual ~CChank() {}
    char* searchSubChankID(const char* id);
    char* searchChankID(const char* id, s32 no);
};

class CChankBlock : public CChank {
public:
    virtual ~CChankBlock() {}
    BOOL loadFromMemory(char* data, char* id);
};

#endif
