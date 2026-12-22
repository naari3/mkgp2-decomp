#ifndef GAME_TYPES_SPECIALFACESOURCE_H
#define GAME_TYPES_SPECIALFACESOURCE_H

#include "game/types/Vec3f.h"

/* A special collision face of a course as stored: up to four corners (the
 * tables use three) and the corner count. */
typedef struct SpecialFaceSource {
    Vec3f vertices[4];
    int count;
} SpecialFaceSource;

/* The faces clPlaneHitManager_Create builds its planes from. */
typedef struct FaceSourceGroup {
    SpecialFaceSource *data;
    int count;
} FaceSourceGroup;

#endif /* GAME_TYPES_SPECIALFACESOURCE_H */
