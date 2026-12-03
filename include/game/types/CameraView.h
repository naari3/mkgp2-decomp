#ifndef GAME_TYPES_CAMERAVIEW_H
#define GAME_TYPES_CAMERAVIEW_H

#include "game/types/Vec.h"

/* Merged from 4 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct CameraView CameraView;
struct CameraView {
    /* 0x000 */ float world[4][4];  /* camera to world (VfxSlotMgr: from the camera's angles and position) */
    /* 0x040 */ float view[4][4];   /* inverse of world */
    /* 0x080 */ Vec eye;
    /* 0x08C */ Vec target;
};

#endif /* GAME_TYPES_CAMERAVIEW_H */
