#ifndef GAME_TYPES_CLCSPARTSPEDAL_H
#define GAME_TYPES_CLCSPARTSPEDAL_H

/* The linker keeps clCSPartsPedal.cpp's copies of the inline members below;
 * clCSSceneCardBrowse.cpp's dropped ones leave "clCSPartsInerface" at the end
 * of its string pool. */
#include "game/types/clCSPartsInerface.h"

/* The prompts' flags. */
enum {
    CSPARTS_FRESH = 2,        /* just made: the first Update only clears it */
    CSPARTS_CAPTION_BELOW = 4 /* clCSPartsHandle: the caption under the wheel, not beside it */
};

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
    virtual ~clCSPartsHandle() {}
    virtual void Update();
    virtual void Draw();
private:
    unsigned int flags;
    float timer;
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
};

#endif
