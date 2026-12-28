#ifndef GAME_TYPES_GXSTATESAVER_H
#define GAME_TYPES_GXSTATESAVER_H

#include "game/types/SavedGXState.h"

/* Keeps the GX state (cull mode, projection, viewport, scissor) that a 2D
 * pass changes and puts it back after. Save and Restore are in
 * clTPLLoad.cpp; the constructor saves once so that Restore is always valid.
 * The class name is ours. */
class GXStateSaver {
public:
    GXStateSaver() { Save(); }
    ~GXStateSaver() {}
    void Save();
    void Restore();

    unsigned char saved;
    SavedGXState gx;
};

#endif /* GAME_TYPES_GXSTATESAVER_H */
