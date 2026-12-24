#ifndef GAME_TYPES_CLPLANEHITMANAGER_H
#define GAME_TYPES_CLPLANEHITMANAGER_H

/* The special collision faces of a course (game/clPlaneHitManager.cpp).
 * Needs SpecialFaceNative and FaceSourceGroup declared first. */
#include <vector>
#include "game/types/teSingleton.h"

class clPlaneHitManager : public teSingleton<clPlaneHitManager> {
public:
    std::vector<SpecialFaceNative *> faces;
    clPlaneHitManager(const FaceSourceGroup *, int);
    virtual ~clPlaneHitManager();
    unsigned char Raycast(const Vec3f *from, const Vec3f *to, Vec3f *out, Vec3f *normal);
};

#endif
