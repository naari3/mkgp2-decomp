#ifndef GAME_NAMCAM_H
#define GAME_NAMCAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void NamCam_End(void);
int NamCam_GetImageHandle(void *out, int outSize);
void NamCam_Init(void);
void NamCam_LoadImage(void *handle, void *buf, void *out);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NAMCAM_H */
