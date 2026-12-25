#ifndef GAME_COBJLINEBUFFER_H
#define GAME_COBJLINEBUFFER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CameraFrustum;

#ifdef __cplusplus
extern "C" {
#endif

#ifndef COBJLINEBUFFER_OWNER /* the callers' view; CObjLineBuffer.cpp defines it as `void *CObj_GetLineBufferPtr(struct clCamera *self)` */
struct CameraFrustum *CObj_GetLineBufferPtr(struct clCamera *self);
#endif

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
