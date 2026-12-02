#ifndef GAME_TYPES_NORMAL3DVIEW_H
#define GAME_TYPES_NORMAL3DVIEW_H

#include "game/types/HSD_JObj.h"

/* The members of a clNormal3D model object (0x5C bytes) that C code reads. */
typedef struct Normal3DView {
    char pad_00[0x24];
    void *archive;   /* 0x24: the loaded archive (Archive_GetCurrent) */
    char pad_28[0x4];
    HSD_JObj *root;  /* 0x2C: root joint */
} Normal3DView;

#endif /* GAME_TYPES_NORMAL3DVIEW_H */
