#ifndef GAME_CLPLANEHITMANAGER_H
#define GAME_CLPLANEHITMANAGER_H


/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SpecialFaceSource;
struct clPlaneHitManager;
struct FaceSourceGroup;

extern "C" {

void clPlaneHitManager_Create(FaceSourceGroup *src, int extra);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
class clPlaneHitManager;
}

#include "game/types/Vec.h"
#include "game/types/SpecialFaceSource.h"
#include "game/types/teSingleton.h"

/* The special collision faces of a course (game/clPlaneHitManager.cpp). */
#include <vector>
struct SpecialFaceNative;

class clPlaneHitManager : public teSingleton<clPlaneHitManager> {
public:
    std::vector<SpecialFaceNative *> faces;
    clPlaneHitManager(const FaceSourceGroup *, int);
    virtual ~clPlaneHitManager();
    unsigned char Raycast(const Vec *from, const Vec *to, Vec *out, Vec *normal);

public:
    unsigned char AddFace(const SpecialFaceSource *src);
    unsigned char RaycastFaces(const Vec *from, const Vec *to, Vec *out, Vec *normal);
};

#endif /* GAME_CLPLANEHITMANAGER_H */
