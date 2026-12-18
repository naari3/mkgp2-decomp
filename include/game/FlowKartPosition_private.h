#ifndef GAME_FLOWKARTPOSITION_PRIVATE_H
#define GAME_FLOWKARTPOSITION_PRIVATE_H
struct TextManager;
#include "game/types/FKPosition.h"
static inline FKPosition operator+(const FKPosition &a, const FKPosition &b) {
    FKPosition r; r.x = a.x + b.x; r.y = a.y + b.y; return r;
}
#include "game/types/FlowPanel.h"
#include "game/types/Sprite.h"
#include "game/types/ResCtrl.h"
static inline void FKSetSpritePos(Sprite *s, float a, float b) { s->x=a; s->y=b; }
static inline void FKSetSpritePos(Sprite *s, FKPosition p) { s->x=p.x; s->y=p.y; }
static inline void FKShowIconAt(ResCtrl *icon, FKPosition p) { icon->flag=1; icon->x=p.x; icon->y=p.y; icon->z=1.0f; }
extern "C" {
extern const FKPosition g_flowKartPositions[];
void TexMgr_SetPos(TextManager *, float, float);
}
static inline void FKPlaceText(TextManager *t, FKPosition p) { TexMgr_SetPos(t,p.x,p.y); }
static inline FKPosition FKOffset(float x,float y,const FKPosition &b) { FKPosition r; r.x=x+b.x; r.y=y+b.y; return r; }

/* fakematch (permuter): copy the Y word before the X word in MWCC's
 * temporary for the text setter.
 * natural: pass FKPosition by value. */
struct FKTextPosition : FKPosition {
    FKTextPosition() {}
    FKTextPosition(const FKTextPosition &other) {
#ifdef __MWERKS__
        reinterpret_cast<volatile unsigned int &>(y) =
            reinterpret_cast<const volatile unsigned int &>(other.y);
        reinterpret_cast<volatile unsigned int &>(x) =
            reinterpret_cast<const volatile unsigned int &>(other.x);
#else
        y = other.y;
        x = other.x;
#endif
    }
};

static inline FKTextPosition FKTextOffset(float x, float y, const FKPosition &offset) {
    FKTextPosition position;
    position.x = x + offset.x;
    position.y = y + offset.y;
    return position;
}

static inline void FKPlaceText(TextManager *text, FKTextPosition position) {
    TexMgr_SetPos(text, position.x, position.y);
}

#endif
