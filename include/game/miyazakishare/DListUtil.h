#ifndef GAME_MIYAZAKISHARE_DLISTUTIL_H
#define GAME_MIYAZAKISHARE_DLISTUTIL_H

/* Shared helpers of the miyazaki code (src/game/miyazakishare/miyazakishare.cpp):
 * table sine/cosine, curve points, JObj/MObj/TObj tree helpers and the
 * debug screen fill, and the display-list walkers that read a polygon
 * object's faces in world space.
 *
 * The byte arguments of SetMObjFlag, SetJObjDObjsFlag and
 * JObjTree_SetAdjustColorAlpha are declared int, the way most callers pass
 * them (the definitions store only the low byte). clCGameDemoKP.cpp and
 * clCSScenePlayDemoPrivate.h redeclare one function with the byte or int view
 * their call sites show, renaming this declaration out of the way. */

#ifdef __cplusplus
extern "C" {
#endif

struct HSD_JObj;
struct HSD_MObj;
struct HSD_TObj;
struct HSD_PObj;
struct DListQuad;
struct DListQuadInfo;
struct SpecialFaceSource;

/* Table trigonometry. */
float LUT_Sin12Bit(float angle);
float LUT_CosineDeg(float x);
float LookupSin(float a);
float LookupCos(float a);

/* Curves. */
void Curve_SinArcPoint(const struct Vec *a, const struct Vec *b, const struct Vec *c, struct Vec *out, float t);
void Curve_QuadBezier(struct Vec *p0, struct Vec *p1, struct Vec *p2, struct Vec *out, float t);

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

/* Display lists. */
unsigned int DList_CountFaces(struct HSD_PObj *pobj);
unsigned char DList_GetPObjWorldQuads(struct HSD_JObj *jobj, struct HSD_PObj *pobj, struct DListQuad *out);
int DList_GetWorldQuads(struct HSD_JObj *jobj, struct HSD_PObj *pobj, struct DListQuadInfo *out, int capacity);
int DList_GetWorldFaces(struct HSD_JObj *jobj, struct HSD_PObj *pobj, struct SpecialFaceSource *faces, int capacity);
int DList_CountVertices(struct HSD_PObj *pobj);
unsigned char DList_GetIndices(struct HSD_PObj *pobj, int attr, unsigned short *indices, int count);
int DList_SetIndices(struct HSD_PObj *pobj, int attr, unsigned short *indices, int count);
unsigned char DList_SetSequentialIndices(struct HSD_PObj *pobj, int attr);
/* Debug. */
void DebugDraw_Quad(struct Vec *p0, struct Vec *p1, struct Vec *p2, struct Vec *p3, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);
void DebugDraw_Line(struct Vec *p0, struct Vec *p1, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);
void DebugDraw_Point(struct Vec *p0, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);
void DebugDraw_ScreenFill(struct clCamera *scene, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char additive, float depth);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern float g_randTable48[];
extern float g_randTable64[64];
#ifdef __cplusplus
}
#endif

#endif /* GAME_MIYAZAKISHARE_DLISTUTIL_H */
