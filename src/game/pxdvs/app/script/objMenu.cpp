#include <dolphin/types.h>
#include <game/pcret.h>
#include <game/gcptr.h>
#include <game/tigadata.h>
#include <game/ppcops.h>
#ifndef __MWERKS__
namespace GSscript { struct TigaThread { void setSaveFlag(bool); }; }
#define setSaveFlag__Q28GSscript10TigaThreadFb(o, ...) (((GSscript::TigaThread*)(o))->setSaveFlag(__VA_ARGS__))
#endif

#pragma pool_strings off
#pragma peephole off

struct Pokemon;
struct Hero;
struct GSvec { f32 x, y, z; };
struct ScriptPeople { s32 group; s32 object; };
namespace GSscript {
void tigaErrMessage(const char*);
struct tigaVariant;
struct tigaArrayFixed { tigaVariant* get(int); };
struct tigaVariant {
    gc_bes16 type;
    gc_be16 flags;
    union { gc_bes32 integer; gc_bef32 real; gc_ptr32(void) pointer; } value;
    s32 getCnvInteger();
    GSvec* getCnvVector();
    char* getCnvString(char*);
    inline char* getString8(char* buffer) {
        if (type == 8) return (char*)value.pointer;
        return getCnvString(buffer);
    }
    f32 getCnvSingle();
    inline f32 getSingle() {
        if (type == 1) return (f32)value.integer;
        if (type == 2) return value.real;
        return getCnvSingle();
    }
    inline s32 getInteger() {
        if (type == 1) return value.integer;
        if (type == 2) return (s32)value.real;
        return getCnvInteger();
    }
    inline GSvec* getVector() {
        if (type == 4) return (GSvec*)value.pointer;
        return getCnvVector();
    }
    inline void* getObject(s16 expected, const char* message) {
        if (type == expected) return value.pointer;
        tigaErrMessage(message);
        return 0;
    }
    inline void setSingle(f32 n) { type = 2; value.real = n; }
    inline void setInteger(s32 n) { type = 1; value.integer = n; }
    inline void setPokemon(Pokemon* p) { type = 0x25; value.pointer = p; }
};
}
struct HeroScriptContext {
    GSSCRIPT_TIGACONTEXT_DATA(GSscript::tigaVariant, GSvec)
};
struct AppScript {
    GSSCRIPT_TIGA_DATA(GSscript::TigaChankView, GSscript::TigaObjManagerView, HeroScriptContext)
    virtual ~AppScript();
    GSscript::tigaWaza waza[7];
public:
    s32 cmpMenu(int, GSscript::tigaVariant*, GSscript::tigaVariant*);
};

extern "C" {
void GSthreadSwitch();
#ifdef __MWERKS__
void setSaveFlag__Q28GSscript10TigaThreadFb(void*, bool);
#endif
void* GSmsgGetGSchar(s32);
#ifdef __MWERKS__
void msgctrlSetValue(int, unsigned long);
#else
void msgctrlSetValue(s32, GCuptr);
#endif
void peopleBlock();
void peopleUnblock();
void scriptOpenItemMenu();
s32 scriptPokemonTeachWazaIndex(s32);
#ifdef __MWERKS__
s32 winMsgOpenField(u32, bool, bool);
s32 winMsgOpenFieldWithSE(u32, bool, bool, u8);
s32 winMsgOpenFight(u32, bool, bool);
void winMsgCloseField(bool);
void winMsgCloseFight(bool);
#else
s32 winMsgOpenField(GCsptr, u8, u8);
s32 winMsgOpenFieldWithSE(GCsptr, u8, u8, u8);
s32 winMsgOpenFight(GCsptr, u8, u8);
void winMsgCloseField(u8);
void winMsgCloseFight(u8);
#endif
s8 menuSubOpenYesNoField();
s8 menuSubOpenYesNo(u8, s16, s16, s32);
s32 menuSubOpenColosseumEnter(s32);
#ifdef __MWERKS__
s32 menuSubOpenSelect2(u8, u32*, s32, s32, s32, s32, s32, bool);
u8 menuSubOpenNumberInputDigit(u32, u32*);
#else
s32 menuSubOpenSelect2(u8, s32*, s32, s32, s32, s32, s32, u8);
u8 menuSubOpenNumberInputDigit(s32, s32*);
#endif
#ifdef __MWERKS__
s32 menuOpen(s32, bool);
#else
s32 menuOpen(s32, u8);
#endif
#ifdef __MWERKS__
s32 menuClose(s32);
#else
void menuClose(s32);
#endif
s32 menuGetCursor(s32);
s32 menuSetCursor(s32, s32);
#ifdef __MWERKS__
s32 menuPokemonOpen(u8, u16, GCsptr);
#else
s32 menuPokemonOpen(s32, u16, GCsptr);
#endif
s32 menuPokemonStatus();
s32 menuPokemonStatusOpenWazaList(u8);
#ifdef __MWERKS__
int menuNameEntryOpen(int, int);
#else
s32 menuNameEntryOpen(s32, GCsptr);
#endif
void menuNameEntry();
#ifdef __MWERKS__
void menuShopOpen(int);
#else
void menuShopOpen(s32);
#endif
void menuPda();
void menuPokemonChange();
s32 menuScriptTutorial();
s32 menuScriptEevee();
void menuScriptOpenWorldMap(u16);
void menuIntUnderTakerMenuOpen();
void menuIntUnderTakerMenuClose();
void menuScriptUsohachi();
void menuScriptUsohachi2();
s32 menuScriptWazaMeijin(s32);
#ifdef __MWERKS__
s32 menuScriptWazaBasan(bool*);
#else
s32 menuScriptWazaBasan(u8*);
#endif
void menuScriptSetWazaOboetaFlag(u16);
void menuScriptMoneyOpen(PCARG(s16, s32), PCARG(s16, s32));
void menuScriptMoneyClose();
u8 menuScriptWazaBasanCheck();
#ifdef __MWERKS__
void menuScriptCouponOpen(s16, s16);
#else
void menuScriptCouponOpen(PCARG(s8, s32), PCARG(s8, s32));
#endif
void menuScriptCouponClose();
void menuOrreColosseum(u16);
u16 menuOrreColosseumGetResult();
#ifdef __MWERKS__
void menuScriptPdaAddFunc(u32);
void menuPocket2AddItemScript(u32, u32);
#else
void menuScriptPdaAddFunc(s32);
void menuPocket2AddItemScript(s32, s32);
#endif
s32 mewWazaSequence();
u16 mewWazaGet(s32);
}

#ifdef __MWERKS__
#define BOOL_ARG(x) (x)
#else
#define BOOL_ARG(x) ((x) != 0)
#endif

s32 AppScript::cmpMenu(int command, GSscript::tigaVariant* args, GSscript::tigaVariant* result)
{
#ifdef __MWERKS__
    typedef u32 SelectID;
    typedef u32 EnteredNumber;
    typedef bool TutorFlag;
#else
    typedef s32 SelectID;
    typedef s32 EnteredNumber;
    typedef u8 TutorFlag;
#endif
    SelectID choices[128];
    switch (command) {
    case 0x10: {
        result->setInteger(winMsgOpenField(args[1].getInteger(), BOOL_ARG(args[2].getInteger()), BOOL_ARG(args[3].getInteger())));
        break;
    }
    case 0x11: {
        result->setInteger(winMsgOpenFieldWithSE(args[1].getInteger(), BOOL_ARG(args[2].getInteger()), BOOL_ARG(args[3].getInteger()), args[4].getInteger()));
        break;
    }
    case 0x12: winMsgCloseField(BOOL_ARG(args[1].getInteger())); break;
    case 0x13: {
        result->setInteger(winMsgOpenFight(args[1].getInteger(), BOOL_ARG(args[2].getInteger()), BOOL_ARG(args[3].getInteger())));
        break;
    }
    case 0x14: winMsgCloseFight(BOOL_ARG(args[1].getInteger())); break;
    case 0x15: result->setInteger(menuSubOpenYesNoField()); break;
    case 0x16: {
        result->setInteger(menuSubOpenYesNo(args[1].getInteger(), args[2].getInteger(), args[3].getInteger(), args[4].getInteger()));
        break;
    }
    case 0x17: result->setInteger(menuSubOpenColosseumEnter(args[1].getInteger())); break;
    case 0x18: {
        result->setInteger(menuOpen(args[1].getInteger(), BOOL_ARG(args[2].getInteger())));
        break;
    }
    case 0x19: menuClose(args[1].getInteger()); break;
    case 0x1A: result->setInteger(menuGetCursor(args[1].getInteger())); break;
    case 0x1B: {
        result->setInteger(menuSetCursor(args[1].getInteger(), args[2].getInteger()));
        break;
    }
    case 0x1C:
        if (args[1].getInteger() == 0x4D) {
            msgctrlSetValue(0x4D, (unsigned long)GSmsgGetGSchar(args[2].getInteger()));
        } else if (args[2].type == 0x25) {
            msgctrlSetValue(args[1].getInteger(), (unsigned long)args[2].getObject(0x25, "pokemon not access"));
        } else if (args[2].type == 1) {
            msgctrlSetValue(args[1].getInteger(), args[2].getInteger());
        } else if (args[2].type == 8) {
            msgctrlSetValue(args[1].getInteger(), (unsigned long)args[2].getString8(stringBuffer));
        } else if (args[2].type == 2) {
            msgctrlSetValue(args[1].getInteger(), GC_F2U32(args[2].getSingle()));
        }
        break;
    case 0x1D: {
        if (args[2].getInteger() >= 128) {
            result->setInteger(0);
            return 1;
        }
        for (int i = 0; args[2].getInteger() > i; i++) {
            GSscript::tigaArrayFixed* array = (GSscript::tigaArrayFixed*)args[1].getObject(7, "pokemon not access");
            choices[i] = array->get(i)->getInteger();
        }
        result->setInteger(menuSubOpenSelect2(0, choices, args[2].getInteger(), args[3].getInteger(), args[4].getInteger(), args[5].getInteger(), args[2].getInteger(), true));
        break;
    }
    case 0x20: result->setInteger(menuPokemonOpen(6, 0, 0)); break;
    case 0x21: result->setInteger(menuPokemonOpen(6, 0, 0)); break;
    case 0x22: result->setInteger(menuPokemonStatus()); break;
    case 0x23: result->setInteger(menuPokemonStatusOpenWazaList(args[1].getInteger())); break;
    case 0x24:
        result->setInteger(menuNameEntryOpen(args[1].getInteger(), args[2].getInteger()));
        break;
    case 0x25: menuNameEntry(); break;
    case 0x27: peopleBlock(); menuShopOpen(args[1].getInteger()); peopleUnblock(); break;
    case 0x29: menuPda(); break;
    case 0x2A: setSaveFlag__Q28GSscript10TigaThreadFb(thread, false); menuPokemonChange(); break;
    case 0x32: scriptOpenItemMenu(); break;
    case 0x38: {
        EnteredNumber enteredNumber;
        if (menuSubOpenNumberInputDigit(args[1].getInteger(), &enteredNumber) == 1) {
            result->setInteger(enteredNumber);
        } else {
            result->setInteger(-1);
        }
        break;
    }
    case 0x39: result->setInteger(menuScriptTutorial()); break;
    case 0x3A: result->setInteger(menuScriptEevee()); break;
    case 0x3B: {
        if (args[3].getInteger() >= 128) {
            result->setInteger(0);
            return 1;
        }
        for (int i = 0; args[3].getInteger() > i; i++) {
            GSscript::tigaArrayFixed* array = (GSscript::tigaArrayFixed*)args[2].getObject(7, "pokemon not access");
            choices[i] = array->get(i)->getInteger();
        }
        result->setInteger(menuSubOpenSelect2(args[1].getInteger(), choices, args[3].getInteger(), args[4].getInteger(), args[5].getInteger(), args[6].getInteger(), args[7].getInteger(), args[8].getInteger()));
        break;
    }
    case 0x3C: GSthreadSwitch(); menuScriptOpenWorldMap(args[1].getInteger()); break;
    case 0x3D: menuIntUnderTakerMenuOpen(); break;
    case 0x3E: menuIntUnderTakerMenuClose(); break;
    case 0x3F: menuScriptUsohachi(); break;
    case 0x40: result->setInteger(menuScriptWazaMeijin(args[1].getInteger())); break;
    case 0x41: {
        TutorFlag tutorFlag;
        GSthreadSwitch();
        result->setInteger(menuScriptWazaBasan(&tutorFlag));
        break;
    }
    case 0x42: GSthreadSwitch(); menuScriptSetWazaOboetaFlag(args[1].getInteger()); break;
    case 0x43:
        menuScriptMoneyOpen(args[1].getInteger(), args[2].getInteger());
        break;
    case 0x44: menuScriptMoneyClose(); break;
    case 0x45: result->setInteger(menuScriptWazaBasanCheck()); break;
    case 0x46:
        menuScriptCouponOpen((s8)args[1].getInteger(), (s8)args[2].getInteger());
        break;
    case 0x47: menuScriptCouponClose(); break;
    case 0x48: menuOrreColosseum(args[1].getInteger()); break;
    case 0x49: menuScriptUsohachi2(); break;
    case 0x4A: result->setInteger(menuOrreColosseumGetResult()); break;
    case 0x4B: menuScriptPdaAddFunc(args[1].getInteger()); break;
    case 0x4C:
        menuPocket2AddItemScript(args[1].getInteger(), args[2].getInteger());
        break;
    case 0x4D: result->setInteger(mewWazaSequence()); break;
    case 0x4E: result->setInteger(mewWazaGet(args[1].getInteger())); break;
    case 0x4F: result->setInteger(menuPokemonOpen(8, scriptPokemonTeachWazaIndex(args[1].getInteger()), 0)); break;
    }
    return 0;
}
