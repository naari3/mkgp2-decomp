#ifndef GAME_RESOURCETABLE_GETFLAGSBYTE_H
#define GAME_RESOURCETABLE_GETFLAGSBYTE_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern const float g_faceIconScaleX;
extern const float g_faceIconScaleY;

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

const char *ResourceTable_GetFilePathPtr(int id);
void ResourceTable_GetSizeXY(int id, float *x, float *y);

#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
}
#endif

#endif /* GAME_RESOURCETABLE_GETFLAGSBYTE_H */
