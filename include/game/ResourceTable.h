#ifndef GAME_RESOURCETABLE_H
#define GAME_RESOURCETABLE_H

/* The sprite resource table (src/game/ResourceTable.cpp): data and getters
 * other units use. */
extern "C" {
extern const float g_faceIconScaleX;
extern const float g_faceIconScaleY;

const char *ResourceTable_GetFilePathPtr(int id);
void ResourceTable_GetSizeXY(int id, float *outX, float *outY);
const char *ResourceTable_GetName(int id);
void ResourceTable_GetOffsetXY(int id, float *outX, float *outY);
void ResourceTable_GetScaleXY(int id, float *outX, float *outY);
unsigned char IsValidResourceId(int id);
int ResourceTable_GetSlotIndex(int id);
int ResourceTable_GetGroupKey(int id);
int ResourceTable_GetChainNextId(int id);

}

#endif /* GAME_RESOURCETABLE_H */
