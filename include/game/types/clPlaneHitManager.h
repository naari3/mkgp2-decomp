#ifndef GAME_TYPES_CLPLANEHITMANAGER_H
#define GAME_TYPES_CLPLANEHITMANAGER_H

/* The special collision faces of a course (game/clPlaneHitManager.cpp).
 */
#include <vector>
#include "game/types/teSingleton.h"
#include "game/types/Vec.h"

struct SpecialFaceNative;
struct FaceSourceGroup;

class clPlaneHitManager : public teSingleton<clPlaneHitManager> {
public:
    std::vector<SpecialFaceNative *> faces;
    clPlaneHitManager(const FaceSourceGroup *, int);
    virtual ~clPlaneHitManager();
    unsigned char Raycast(const Vec *from, const Vec *to, Vec *out, Vec *normal);
};

#endif
