#ifndef GAME_TYPES_CLDKBIRDB_H
#define GAME_TYPES_CLDKBIRDB_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct DKBirdMarker;

/* The DK course's birds that fly along a curve when a kart comes close (CourseMarker.cpp). */
class clDKBirdB : public clMapEffectParts {
public:
    clDKBirdB();
    virtual ~clDKBirdB();
    virtual void Update();
    virtual void Draw();
    clNormal3D *model;
    DKBirdMarker *markers;
};

#endif /* GAME_TYPES_CLDKBIRDB_H */
