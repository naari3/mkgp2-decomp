#ifndef GAME_FLOWKARTPOSITION_PRIVATE_H
#define GAME_FLOWKARTPOSITION_PRIVATE_H
struct TextManager;
#include "game/types/FKPosition.h"
static inline FKPosition operator+(const FKPosition &a, const FKPosition &b) {
    FKPosition r; r.x = a.x + b.x; r.y = a.y + b.y; return r;
}
struct FKPositioned { char pad[0xC]; float x, y;
    void SetPosition(float a,float b) { x=a; y=b; }
    void SetPosition(FKPosition p) { x=p.x; y=p.y; }
};
struct FKPositionIcon { char pad[0x10]; unsigned char active; char pad11[3]; float x,y,z;
    void SetPosition(FKPosition p) { active=1; x=p.x; y=p.y; z=1.0f; }
};
struct FKPositionPanel {
    char pad00[0x18]; int mode; int state;
    char pad20[0x28]; FKPositioned *labelB, *labelA;
    FKPositionIcon *icons[3]; TextManager *texts[3];
};
extern "C" {
extern const FKPosition lbl_8039FC60[];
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
