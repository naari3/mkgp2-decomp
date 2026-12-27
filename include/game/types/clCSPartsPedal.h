#ifndef GAME_TYPES_CLCSPARTSPEDAL_H
#define GAME_TYPES_CLCSPARTSPEDAL_H

#include "game/misc3d/Draw2D.h"

/* The linker keeps clCSPartsPedal.cpp's copies of the inline members below;
 * clCSSceneCardBrowse.cpp's dropped ones leave "clCSPartsInerface" at the end
 * of its string pool. */
#define CLCSPARTSPEDAL_DTOR {}
#include "game/types/clCSPartsInerface.h"


static inline void DrawPartSprite(clCSPartsInerface *p, int id, float a) {
    Draw2D_SpriteRGBA(p->obj, p->x, p->y, 1.0f, 1.0f, 1.0f, a, id, 0);
}

/* The three prompts are 0x20 bytes: the base, flags and timer. */
class clCSPartsPedal : public clCSPartsInerface {
public:
    clCSPartsPedal();
    virtual ~clCSPartsPedal();
    virtual void Update();
    virtual void Draw();
private:
    unsigned int flags;
    float timer;
};

class clCSPartsHandle : public clCSPartsInerface {
public:
    clCSPartsHandle(int mode);
    virtual ~clCSPartsHandle() CLCSPARTSPEDAL_DTOR
    virtual void Update();
    virtual void Draw();
private:
    unsigned int flags;
    float timer;
};

class clCSPartsPageChange : public clCSPartsInerface {
public:
    clCSPartsPageChange();
    virtual ~clCSPartsPageChange() CLCSPARTSPEDAL_DTOR
    virtual void Update();
    virtual void Draw();
private:
    unsigned int flags;
    float timer;
};

#endif
