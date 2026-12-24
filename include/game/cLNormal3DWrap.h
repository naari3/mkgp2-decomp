#ifndef GAME_CLNORMAL3DWRAP_H
#define GAME_CLNORMAL3DWRAP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

struct cLNormal3DWrap_Slot;
void cLNormal3DWrap_Slot_GetOrLoadJointTransform(struct cLNormal3DWrap_Slot *slot, struct Vec *out);
void cLNormal3DWrap_Slot_Render(struct cLNormal3DWrap_Slot *model);
void cLNormal3DWrap_Slot_SetMatrixSource(struct cLNormal3DWrap_Slot *slot, struct Mtx34 *m);
void cLNormal3DWrap_Slot_SetRotationQuat(struct cLNormal3DWrap_Slot *model, float x, float y, float z, float w);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3DWRAP_H */
