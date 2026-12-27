#ifndef GAME_TYPES_MTXTYPES_H
#define GAME_TYPES_MTXTYPES_H

/* The SDK's matrix types, as <dolphin/mtx.h> defines them (f32 is float), for
 * units that do not include that header (see game/types/mtx_fns.h for why
 * most game units don't). Repeating an identical typedef is allowed, so a unit
 * may have both. */
typedef float Mtx[3][4];
typedef float (*MtxPtr)[4];
typedef float Mtx44[4][4];
typedef float (*Mtx44Ptr)[4];

#endif /* GAME_TYPES_MTXTYPES_H */
