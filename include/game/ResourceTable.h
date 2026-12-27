#ifndef GAME_RESOURCETABLE_H
#define GAME_RESOURCETABLE_H

/* The sprite resource table (src/game/ResourceTable.c): data and getters
 * other units use. SpriteHandle.cpp declares four more getters itself with
 * the return types its code was built with (see there). */
#ifdef __cplusplus
extern "C" {
#endif
extern const float g_faceIconScaleX;
extern const float g_faceIconScaleY;

const char *ResourceTable_GetFilePathPtr(int id);
void ResourceTable_GetSizeXY(int id, float *x, float *y);
const char *ResourceTable_GetName(int id);
void ResourceTable_GetOffsetXY(int id, float *outX, float *outY);
void ResourceTable_GetScaleXY(int id, float *outX, float *outY);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RESOURCETABLE_H */
