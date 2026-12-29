#ifndef GAME_COBJINLINE_H
#define GAME_COBJINLINE_H

#include "sysdolphin/baselib/debug.h"
#include "game/types/HSD_CObj.h"
#include <dolphin/mtx.h>

/* sysdolphin cobj.h inlines that set the view matrix by hand. The assert
 * lines ("cobj.h", 418 / 430) are the original header's, as the game's
 * strings show; the names are ASSUMED. */

/* The caller's matrix is the view: cobj.c no longer makes it from the eye
 * position and the interest (flag 2), and what depends on it is dirty. */
static inline void HSD_CObjSetViewMtx(HSD_CObj *cobj, float (*mtx)[4])
{
    if (cobj == 0) {
        __assert("cobj.h", 418, "cobj");
    }
    cobj->flags |= 0x80000002;
    PSMTXCopy(mtx, cobj->view_mtx);
}

/* The view comes from the eye position and the interest again. */
static inline void HSD_CObjClearViewMtx(HSD_CObj *cobj)
{
    if (cobj == 0) {
        __assert("cobj.h", 430, "cobj");
    }
    cobj->flags &= ~2;
}

#endif /* GAME_COBJINLINE_H */
