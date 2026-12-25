#ifndef GAME_CLTPLLOAD_H
#define GAME_CLTPLLOAD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

#ifndef CLTPLLOAD_OWNER /* the callers' view; clTPLLoad.cpp defines it as `void NamCamTexture_Restore(NamCamTexture *s)` */
void NamCamTexture_Restore(void *);
#endif
void NamCamTexture_ctor(void *);
void OverlayView_Setup(unsigned int);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void G2DSprite_GetWrapSize(float *, float *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLTPLLOAD_H */
