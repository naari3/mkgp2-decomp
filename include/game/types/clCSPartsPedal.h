#ifndef GAME_TYPES_CLCSPARTSPEDAL_H
#define GAME_TYPES_CLCSPARTSPEDAL_H

#define CLCSPARTS_INLINE_SLOTS
#include "game/types/clCSPartsInerface.h"

static inline void DrawPartSprite(clCSPartsInerface *p, int id, float a) {
    Draw2D_SpriteRGBA((void *)p->obj, p->x, p->y, 1.0f, 1.0f, 1.0f, a, id, 0);
}

class clCSPartsPedal : public clCSPartsInerface {
public:
    clCSPartsPedal();
    virtual ~clCSPartsPedal();
    virtual void Update();
    virtual void Draw();
private:
    unsigned int flags;
    float timer;
    char pad20[0x44 - 0x20];
};

class clCSPartsHandle : public clCSPartsInerface {
public:
    clCSPartsHandle(int mode);
    virtual ~clCSPartsHandle() {}
    virtual void Update();
    virtual void Draw();
private:
    unsigned int flags;
    float timer;
    char pad20[0x84 - 0x20];
};

class clCSPartsPageChange : public clCSPartsInerface {
public:
    clCSPartsPageChange();
    virtual ~clCSPartsPageChange() {}
    virtual void Update();
    virtual void Draw();
private:
    unsigned int flags;
    float timer;
    char pad20[0x48 - 0x20];
};

#endif
