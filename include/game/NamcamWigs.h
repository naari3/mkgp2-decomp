#ifndef GAME_NAMCAMWIGS_H
#define GAME_NAMCAMWIGS_H

#include "game/GameIds.h"

/* The ten wig frames of the NamCam photo (frames 1 to 10 of clFlowNamcam). A
 * static table of the header: clFlowNamcam and FaceEffect each have a copy. */
struct NamcamWig {
    int mileage;     /* coin mileage that opens it */
    short nameplate; /* picture of the wig, also used as the name plate */
    short frame;     /* the photo frame */
};
static NamcamWig kNamcamWigs[10] = {
    {70, RES_CP_WIG_PROFESSOR, RES_NAMCAM_FRAME_WIG_PROFESSOR},
    {310, RES_CP_WIG_COWBOY, RES_NAMCAM_FRAME_WIG_COWBOY},
    {550, RES_CP_WIG_COLOURFUL, RES_NAMCAM_FRAME_WIG_COLOURFUL},
    {790, RES_CP_WIG_CLEOPATRA, RES_NAMCAM_FRAME_WIG_CLEOPATRA},
    {1030, RES_CP_WIG_PIRATE, RES_NAMCAM_FRAME_WIG_PIRATE},
    {1270, RES_CP_WIG_SAMURAI, RES_NAMCAM_FRAME_WIG_SAMURAI},
    {1510, RES_CP_WIG_BEAR, RES_NAMCAM_FRAME_WIG_BEAR},
    {1750, RES_CP_WIG_CAT, RES_NAMCAM_FRAME_WIG_CAT},
    {1990, RES_CP_WIG_HATTER, RES_NAMCAM_FRAME_WIG_HATTER},
    {2230, RES_CP_WIG_DINOSAUR, RES_NAMCAM_FRAME_WIG_DINOSAUR},
};

#endif
