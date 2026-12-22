#ifndef GAME_MIYAZAKISHARE_DLISTUTIL_H
#define GAME_MIYAZAKISHARE_DLISTUTIL_H

/* Shared helpers of the miyazaki code (src/game/miyazakishare/DListUtil.c):
 * table sine/cosine, curve points, JObj/MObj/TObj tree helpers and the
 * debug screen fill. The display-list walkers (DList_*) take views local
 * to their users and are declared there.
 *
 * The byte arguments of SetMObjFlag, SetJObjDObjsFlag and
 * JObjTree_SetAdjustColorAlpha are declared int, the way most callers pass
 * them (the definitions store only the low byte). clCGameDemoKP.cpp and
 * Scene_80163C68Private.h redeclare one function with the byte or int view
 * their call sites show, renaming this declaration out of the way. */

#ifdef __cplusplus
extern "C" {
#endif

struct HSD_JObj;
struct Vec3;
struct HSD_MObj;
struct HSD_TObj;

/* Table trigonometry. */
float LUT_Sin12Bit(float angle);
float LUT_CosineDeg(float x);
float LookupSin(float a);
float LookupCos(float a);

/* Curves. */
void Curve_SinArcPoint(const struct Vec3 *a, const struct Vec3 *b, const struct Vec3 *c, struct Vec3 *out, float t);
void Curve_QuadBezier(const struct Vec3 *p0, const struct Vec3 *p1, const struct Vec3 *p2, struct Vec3 *out, float t);

/* JObj trees. */
void JObjTranslateDObjs(struct HSD_JObj *jobj, float x, float y);
void JObjTree_TranslateTObjs(struct HSD_JObj *jobj, float x, float y);
void TObjTranslate(struct HSD_TObj *tobj, float x, float y);
void JObjTree_SetMObjBuffers(struct HSD_JObj *jobj, void *src);
void JObjTree_SetMObjBufferPreset(struct HSD_JObj *jobj, int mode);
void JObjTree_SetAdjustColorAlpha(struct HSD_JObj *jobj, int v);
void SetMObjFlag(struct HSD_MObj *mobj, int v);
void SetJObjDObjsFlag(struct HSD_JObj *jobj, int v);
int MObjDefaultClass_Override(void);
void MObjDefaultClass_Restore(void);

/* Debug. */
void DebugDraw_ScreenFill(void *scene, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char additive, float depth);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MIYAZAKISHARE_DLISTUTIL_H */
