#ifndef GAME_TYPES_HSD_RENDERMODE_H
#define GAME_TYPES_HSD_RENDERMODE_H

/* Bits of a sysdolphin material's render mode (HSD_MObj.rendermode) that the
 * game sets; the names are those of doldecomp/melee's baselib/mobj.h. */
#define RENDER_VERTEX (1 << 1)
#define RENDER_SHADOW (1 << 26)
#define RENDER_ZMODE_ALWAYS (1 << 27)
#define RENDER_NO_ZUPDATE (1 << 29)
#define RENDER_XLU (1 << 30)

#endif /* GAME_TYPES_HSD_RENDERMODE_H */
