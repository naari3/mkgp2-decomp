#ifndef GAME_CLPLANEHITMANAGER_H
#define GAME_CLPLANEHITMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SpecialFaceSource;
struct Vec3f;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char clPlaneHitManager_AddFace(class clPlaneHitManager *, const struct SpecialFaceSource *);
unsigned char clPlaneHitManager_RaycastThunk(clPlaneHitManager *mesh, struct Vec3f *from, struct Vec3f *to, struct Vec3f *hit, struct Vec3f *normal);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLPLANEHITMANAGER_H */
