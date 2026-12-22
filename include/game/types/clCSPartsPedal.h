#ifndef GAME_TYPES_CLCSPARTSPEDAL_H
#define GAME_TYPES_CLCSPARTSPEDAL_H

/* clCSPartsPedal.cpp is the key unit: it sees the base slots inline and
 * emits the inline destructors below. clCSSceneCardBrowse.cpp sees the same
 * inline bodies (its weak base table is what leaves "clCSPartsInerface" at
 * the end of its string pool). A user that defines CLCSPARTS_EXTERN_DTOR
 * first sees declarations only. */
#ifdef CLCSPARTS_EXTERN_DTOR
#define CLCSPARTSPEDAL_DTOR ;
#else
#define CLCSPARTS_INLINE_SLOTS
#define CLCSPARTSPEDAL_DTOR {}
#endif
#include "game/types/clCSPartsInerface.h"

extern "C" void Draw2D_SpriteRGBA(void *obj, float x, float y, float sx, float sy, float sz, float a, int id, int flag);

static inline void DrawPartSprite(clCSPartsInerface *p, int id, float a) {
    Draw2D_SpriteRGBA((void *)p->obj, p->x, p->y, 1.0f, 1.0f, 1.0f, a, id, 0);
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
