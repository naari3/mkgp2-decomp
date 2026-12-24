#ifndef GAME_JOINTBYNAME_H
#define GAME_JOINTBYNAME_H

/* The joint-by-name getters of a sprite slot's model (SpriteSlot.c,
 * originally JointByName.c), as defined there. */

struct SpriteSlot;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void JointByName_GetLocalMatrix4x3(float dst[3][4], struct SpriteSlot *holder, const char *name);
void JointByName_GetMatrix4x4Transposed(float dst[4][4], struct SpriteSlot *holder, const char *name);
int JointByName_GetWorldPosition(struct Vec *out, struct SpriteSlot *holder, const char *name);

#ifdef __cplusplus
}
#endif

#endif /* GAME_JOINTBYNAME_H */
