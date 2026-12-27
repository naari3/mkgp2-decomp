#ifndef GAME_CLDRAWMANAGER_H
#define GAME_CLDRAWMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clDrawManager;

#ifdef __cplusplus
extern "C" {
#endif

struct clDrawManager *DrawManager_GetOrCreate(void);
void clDrawMan_EndFrame_NoOp(struct clDrawManager *self);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/clDrawManager.h"
extern "C" {
#endif
/* Methods of clDrawManager (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
int clDrawMan_AddSorted_DepthRange(void *man, void (*draw)(void *), void *obj, float x, float y, float z, float bias);
int clDrawMan_AddSorted_NoDepthBias(void *man, void (*draw)(void *), void *obj, float x, float y, float z, float bias);
void clDrawMan_Buckets_Dispatch(struct clDrawManager *self);
void clDrawMan_Buckets_Reset(struct clDrawManager *self);
void clDrawMan_SetMaxClipZ(struct clDrawManager *self, float z);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLDRAWMANAGER_H */
