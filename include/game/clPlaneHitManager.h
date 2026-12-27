#ifndef GAME_CLPLANEHITMANAGER_H
#define GAME_CLPLANEHITMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec3.h"

struct SpecialFaceSource;
struct clPlaneHitManager;
struct FaceSourceGroup;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char clPlaneHitManager_AddFace(struct clPlaneHitManager *, const struct SpecialFaceSource *);
unsigned char clPlaneHitManager_RaycastThunk(struct clPlaneHitManager *mesh, const Vec3 *from, const Vec3 *to, Vec3 *hit, Vec3 *normal);
void clPlaneHitManager_Create(struct FaceSourceGroup *src, int extra);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct clPlaneHitManager;
extern struct clPlaneHitManager *g_specialFaceMesh;
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLPLANEHITMANAGER_H */
