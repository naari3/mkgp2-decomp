#ifndef GAME_QUADFRAME_H
#define GAME_QUADFRAME_H

/* Functions of src/game/QuadFrame.cpp that other units call, as it defines
 * them. */

void QuadFrame_FromPackedCorners(float *corners, float *frame, float *height);
#ifdef __cplusplus
extern "C" {
#endif

/* corners: four points in a row; frame: the three axes; height: their mean y. */

#ifdef __cplusplus
}
#endif

#endif /* GAME_QUADFRAME_H */
