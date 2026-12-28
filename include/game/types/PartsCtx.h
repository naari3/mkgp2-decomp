#ifndef GAME_TYPES_PARTSCTX_H
#define GAME_TYPES_PARTSCTX_H

/* A view of ZoneVisibility (mode was its cur). No code uses it now:
 * clMapEffectRB and clMapEffectPC keep a ZoneVisibility pointer. */
typedef struct PartsCtx {
    char pad00[0xC];
    int mode;
} PartsCtx;

#endif /* GAME_TYPES_PARTSCTX_H */
