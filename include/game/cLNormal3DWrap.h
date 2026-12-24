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
#ifndef CLNORMAL3DWRAP_OWNER /* the callers' view; cLNormal3DWrap.cpp defines it as `void cLNormal3DWrap_Slot_GetOrLoadJointTransform(cLNormal3DWrap_Slot *slot, float *out)` */
void cLNormal3DWrap_Slot_GetOrLoadJointTransform(struct cLNormal3DWrap_Slot *slot, struct Vec *out);
#endif
void cLNormal3DWrap_Slot_Render(struct cLNormal3DWrap_Slot *model);
#ifndef CLNORMAL3DWRAP_OWNER /* the callers' view; cLNormal3DWrap.cpp defines it as `void cLNormal3DWrap_Slot_SetMatrixSource(cLNormal3DWrap_Slot *slot, void *src)` */
void cLNormal3DWrap_Slot_SetMatrixSource(struct cLNormal3DWrap_Slot *slot, struct Mtx34 *m);
#endif
void cLNormal3DWrap_Slot_SetRotationQuat(struct cLNormal3DWrap_Slot *model, float x, float y, float z, float w);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3DWRAP_H */
