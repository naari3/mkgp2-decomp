#ifndef GAME_TYPES_SAVEDGXSTATE_H
#define GAME_TYPES_SAVEDGXSTATE_H

#include <dolphin/gx/GXEnum.h>

/* GX state saved around a change and put back after: what GXGetCullMode,
 * GXGetProjectionv, GXGetViewportv and GXGetScissor return. */
typedef struct SavedGXState {
    GXCullMode cullMode;
    f32 proj[7];
    f32 viewport[6];
    u32 scissor[4];
} SavedGXState;

#endif /* GAME_TYPES_SAVEDGXSTATE_H */
