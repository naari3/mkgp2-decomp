#ifndef GAME_CREDITHUD_H
#define GAME_CREDITHUD_H
#include "game/types/size_t.h"

/*
 * Coin / credit counter HUD (0x80218B5C..0x80218F40): an animated sprite
 * (ctor Sprite_InitWithAnim, dtor Sprite_Destroy) whose digit frames are
 * patched through the short pointers returned by SpriteAnim_FindParam.
 */

extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
}

#include "game/types/Sprite.h"

extern "C++" { /* includers may wrap this header in extern "C" */
template <class T> struct OwnPtr {
    T *p;
    OwnPtr() {}
    OwnPtr(T *q) : p(q) {}
    void operator=(T *q) { p = q; }
    ~OwnPtr() throw() { delete p; }
};
}

struct CreditHud {
    int x0;
    OwnPtr<Sprite> sprite;
    short *coin10;
    short *coin1;
    short *per10;
    short *per1;
    short *slash;
    CreditHud(int mode);
    ~CreditHud();
    void Update();
};

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CreditHud;

#ifdef __cplusplus
extern "C" {
#endif

void CreditHud_dtor(struct CreditHud *, int);

#ifdef __cplusplus
}
#endif

#endif
