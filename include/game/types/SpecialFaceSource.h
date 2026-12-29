#ifndef GAME_TYPES_SPECIALFACESOURCE_H
#define GAME_TYPES_SPECIALFACESOURCE_H

#include "game/types/Vec.h"

/* A special collision face of a course as stored: up to four corners (the
 * tables use three) and the corner count. */
struct SpecialFaceSource {
    Vec vertices[4];
    int count;
};

/* The faces clPlaneHitManager_Create builds its planes from. */
struct FaceSourceGroup {
    SpecialFaceSource *data;
    int count;
};

#endif /* GAME_TYPES_SPECIALFACESOURCE_H */
