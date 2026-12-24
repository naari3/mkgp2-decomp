#ifndef GAME_CLDRAWMANAGER_H
#define GAME_CLDRAWMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clDrawManager;

#ifdef __cplusplus
extern "C" {
#endif

void DrawManager_GetOrCreate(void);
void clDrawMan_Buckets_Dispatch(struct clDrawManager *self);
void clDrawMan_Buckets_Reset(struct clDrawManager *self);
void clDrawMan_EndFrame_NoOp(struct clDrawManager *self);
void clDrawMan_SetMaxClipZ(struct clDrawManager *self, float z);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLDRAWMANAGER_H */
