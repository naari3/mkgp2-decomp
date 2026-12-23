#ifndef GAME_ORTHOCAM_H
#define GAME_ORTHOCAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char CamView_Begin(void *cam);
void CamView_End(void *cam);
void CamView_SetupLights(void *cam);
void CamView_ShiftFrustum(void *cam, float x, float y);
int OrthoCam_Acquire(void);
void *OrthoCam_GetView(void);
void OrthoCam_Release(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ORTHOCAM_H */
