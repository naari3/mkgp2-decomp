#ifndef GAME_NAMCAM_H
#define GAME_NAMCAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int NamCam_End(void);
int NamCam_PollImage(char **outData, unsigned int *outSize);
int NamCam_Init(void);
int NamCam_LoadImage(void *imageData, void *dst, void *info);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NAMCAM_H */
