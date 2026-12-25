#ifndef GAME_TYPES_SCENEREFOBJECT_H
#define GAME_TYPES_SCENEREFOBJECT_H

/* What the race scenes' teardown releases (clGameBattle.cpp,
 * clCSScenePlayDemo.cpp): the reference-counted HSD objects released
 * through their class table (release, then destroy, when the count runs
 * out). */
#include "game/types/HSD_ClassInfo.h"
struct RefObject162;
struct RefObject162 {
    HSD_ClassInfo *vt;
    unsigned short refs;
};

static inline int Unref(RefObject162 *p) {
    unsigned char permanent = p->refs == (unsigned short)-1;
    if (permanent) return permanent;
    return p->refs-- == 0;
}
static inline void Release(RefObject162 *p) {
    if (p) {
        if (Unref(p)) {
            if (p) {
                p->vt->release(p);
                p->vt->destroy(p);
            }
        }
    }
}

#endif /* GAME_TYPES_SCENEREFOBJECT_H */
