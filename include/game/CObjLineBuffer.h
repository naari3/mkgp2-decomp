#ifndef GAME_COBJLINEBUFFER_H
#define GAME_COBJLINEBUFFER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CameraFrustum;

#ifdef __cplusplus
extern "C" {
#endif

struct CameraFrustum *CObj_GetFrustum(struct clCamera *self);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char IsDisplayModeEnabled(int mode);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COBJLINEBUFFER_H */
