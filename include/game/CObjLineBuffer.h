#ifndef GAME_COBJLINEBUFFER_H
#define GAME_COBJLINEBUFFER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CameraFrustum;

extern "C" {

struct CameraFrustum *CObj_GetFrustum(struct clCamera *self);

unsigned char IsDisplayModeEnabled(int mode);

}

#endif /* GAME_COBJLINEBUFFER_H */
