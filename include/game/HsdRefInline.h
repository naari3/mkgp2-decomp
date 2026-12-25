#ifndef GAME_HSDREFINLINE_H
#define GAME_HSDREFINLINE_H

/* Dropping a reference to a sysdolphin object from game code, as
 * sysdolphin's own inlines do it (ref_DEC and the unref of each object
 * type): the count 0xFFFF means "not counted"; when the count runs out
 * the class releases and destroys the object. In their own header so
 * that only their users carry the inlines. */

#include "game/types/HsdRefObj.h"

static inline int HsdRef_Dec(HsdRefObj *o)
{
    int done = o->ref == (unsigned short)-1;
    if (done) {
        return done;
    }
    return o->ref-- == 0;
}

static inline void HsdRef_Unref(HsdRefObj *o)
{
    if (o == 0) {
        return;
    }
    if (HsdRef_Dec(o)) {
        if (o != 0) {
            o->klass->release(o);
            o->klass->destroy(o);
        }
    }
}

#endif /* GAME_HSDREFINLINE_H */
