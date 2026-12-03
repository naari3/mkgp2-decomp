#ifndef GAME_WARP_ZONE_INSERT_PRIVATE_H
#define GAME_WARP_ZONE_INSERT_PRIVATE_H
#include "game/types/size_t.h"

extern "C" {
unsigned long strlen(const char *);
char *strcpy(char *, const char *);
void *AllocArray(unsigned long);
void *Alloc(unsigned long);
void MemoryManager_TimedFree(void *);
extern const char lbl_803284A4[];
}
inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

/* Four corners have nontrivial lifetime; the two remaining vectors are plain. */
#include "game/types/WarpPlainVector.h"
#include "game/types/WarpCorner.h"
#include "game/types/WarpZoneValue.h"

#include "game/types/WarpErrorString.h"
struct WarpString {
    WarpErrorString storage;
#ifdef WARPZONE_INSERT_UNIT
    /* WarpZoneVector_Insert (WARPZONE_INSERT_UNIT) declares the destructor,
     * so it calls it instead of expanding it inline; that unit also owns the
     * out-of-line ~WarpZoneVectorStorage below. */
    ~WarpString();
#endif
    WarpString(const char *s) : storage(AllocArray(strlen(s) + 1)) { strcpy(storage.ptr, s); }
};
namespace std {
struct exception { exception() {} virtual ~exception(); };
struct logic_error : exception {
    WarpString message;
    logic_error(const char *s) : message(s) {}
    virtual ~logic_error();
};
struct length_error : logic_error {
    length_error(const char *s) : logic_error(s) {}
    virtual ~length_error();
};
}

#include "game/types/WarpZoneVectorStorage.h"
extern "C" {
void WarpZoneVector_Clear(WarpZoneVectorStorage *);
void WarpZoneArray_UninitFillN(WarpZoneValue *, unsigned long, const WarpZoneValue *);
WarpZoneValue *WarpZoneArray_CopyBackward(WarpZoneValue *, WarpZoneValue *, WarpZoneValue *);
}
#ifndef WARPZONE_INSERT_UNIT
inline WarpZoneVectorStorage::~WarpZoneVectorStorage() {
    WarpZoneVector_Clear(this);
    if (data) MemoryManager_TimedFree(data);
}
#endif

#endif
