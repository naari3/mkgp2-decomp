#ifndef GAME_DRAWNAMCAMIMAGE_H
#define GAME_DRAWNAMCAMIMAGE_H

#include <dolphin/gx/GXEnum.h>

/* DrawNamCamImage.cpp: crops and scales the NamCam photo into dst
 * (clFlowNamcam, clEzNamCam2). */
#ifdef __cplusplus
extern "C" {
#endif
void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height,
                     GXTexFmt format, unsigned short left, unsigned short top,
                     unsigned short right, unsigned short bottom, unsigned short outWidth,
                     unsigned short outHeight, GXTexFmt outFormat);
#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWNAMCAMIMAGE_H */
