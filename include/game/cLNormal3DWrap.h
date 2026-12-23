#ifndef GAME_CLNORMAL3DWRAP_H
#define GAME_CLNORMAL3DWRAP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void cLNormal3DWrap_Slot_GetOrLoadJointTransform(void *slot, struct Vec *out);
void cLNormal3DWrap_Slot_Render(void *model);
void cLNormal3DWrap_Slot_SetMatrixSource(void *slot, struct Mtx34 *m);
void cLNormal3DWrap_Slot_SetRotationQuat(void *model, float x, float y, float z, float w);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3DWRAP_H */
