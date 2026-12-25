#ifndef GAME_CLDRAWMANAGER_H
#define GAME_CLDRAWMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clDrawManager;

#ifdef __cplusplus
extern "C" {
#endif

#ifndef CLDRAWMANAGER_OWNER /* the callers' view; clDrawManager.cpp defines it as `DrawManager *DrawManager_GetOrCreate()` */
void DrawManager_GetOrCreate(void);
#endif
#ifndef CLDRAWMANAGER_OWNER /* the callers' view; the definitions take `DrawManager *self, DrawCallback callback` */
int clDrawMan_AddSorted_DepthRange(void *man, void (*draw)(void *), void *obj, float x, float y, float z, float bias);
int clDrawMan_AddSorted_NoDepthBias(void *man, void (*draw)(void *), void *obj, float x, float y, float z, float bias);
#endif
void clDrawMan_Buckets_Dispatch(struct clDrawManager *self);
void clDrawMan_Buckets_Reset(struct clDrawManager *self);
void clDrawMan_EndFrame_NoOp(struct clDrawManager *self);
void clDrawMan_SetMaxClipZ(struct clDrawManager *self, float z);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLDRAWMANAGER_H */
