#ifndef GAME_CREDITHUD_H
#define GAME_CREDITHUD_H
#include <memory>
#include "game/types/size_t.h"

/*
 * Coin / credit counter HUD (0x80218B5C..0x80218F40): an animated sprite
 * (ctor Sprite::Sprite, dtor Sprite_Destroy) whose digit frames are
 * patched through the short pointers returned by Sprite::FindParam.
 */

extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
}

#include "game/types/Sprite.h"

struct CreditHud {
    int x0;
    std::auto_ptr<Sprite> sprite;
    short *coin10;
    short *coin1;
    short *per10;
    short *per1;
    short *slash;
    CreditHud(int mode);
    ~CreditHud();
    void Draw();
    void Update();
};

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CreditHud;

#endif
