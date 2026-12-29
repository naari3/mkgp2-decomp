#ifndef GAME_MIYAZAKISHARE_DLISTUTIL_H
#define GAME_MIYAZAKISHARE_DLISTUTIL_H

/* Shared helpers of the miyazaki code (src/game/miyazakishare/miyazakishare.cpp):
 * table sine/cosine, curve points, JObj/MObj/TObj tree helpers and the
 * debug screen fill, and the display-list walkers that read a polygon
 * object's faces in world space.
 */

extern "C" {

struct HSD_JObj;
struct HSD_MObj;
struct HSD_TObj;
struct HSD_DObj;
struct Vec;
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
void Curve_SinArcPoint(const struct Vec *start, const struct Vec *peak, const struct Vec *end, struct Vec *out,
                       float t);
void Curve_QuadBezier(struct Vec *p0, struct Vec *p1, struct Vec *p2, struct Vec *out, float t);

/* JObj trees. */
void JObjTranslateDObjs(struct HSD_JObj *jobj, float x, float y);
void JObjTree_TranslateTObjs(struct HSD_JObj *jobj, float x, float y);
void TObjTranslate(struct HSD_TObj *tobj, float x, float y);
void JObjTree_SetMObjBuffers(struct HSD_JObj *jobj, void *src);
/* a buffer setting for JObjTree_SetMObjBuffers (miyazakishare.cpp's data) */
extern unsigned char g_mobjBufferMode1[];
void JObjTree_SetMObjBufferPreset(struct HSD_JObj *jobj, int mode);
void JObjTree_SetAdjustColorAlpha(struct HSD_JObj *jobj, unsigned char v);
/* Sets render-mode flags on a material (miyazakishare.cpp). */
void MObj_SetRenderModeFlags(struct HSD_MObj *mobj, unsigned int flags);
void MObj_SetAdjustColorAlpha(struct HSD_MObj *mobj, unsigned char alpha);
void JObj_SetAdjustColorAlpha(struct HSD_JObj *jobj, unsigned char alpha);
int MObjDefaultClass_Override(void);
void MObjDefaultClass_Restore(void);

/* Bounds. JObjTree_GetBounds grows min / max (the caller zeroes them) by the
 * vertices of every visible joint of the tree, in world space; 0 without a
 * root. DObj_GetBoundingSphere gives display object d's world-space centre
 * and radius (a billboard joint's centre is moved onto the axes it turns
 * about); 0 when d has no polygons or a vertex layout it cannot read. */
unsigned char JObjTree_GetBounds(struct HSD_JObj *root, struct Vec *min, struct Vec *max);
unsigned char DObj_GetBoundingSphere(struct HSD_JObj *j, struct HSD_DObj *d, struct Vec *out, float *radius);

/* Display lists. DList_CountFaces counts the quads, triangles and strip
 * triangles of pobj's display list (fans, lines and points add nothing); 0
 * without a pobj or a vertex layout it can read. */
unsigned int DList_CountFaces(struct HSD_PObj *pobj);
/* The six sides of a box: fills out[0..5] with pobj's quads in world space
 * (each GX_QUADS quad, or each pair of triangles of a strip) and returns 1
 * once it has six, 0 if the list holds fewer (clShadowManager's
 * BuildFromArchive then tries the same pobj again, forever). */
unsigned char DList_GetPObjWorldQuads(struct HSD_JObj *jobj, struct HSD_PObj *pobj, struct DListQuad *out);
/* Up to capacity quads of pobj's display list in world space (through jobj's
 * matrix): each GX_QUADS quad, and each run of four vertices of a triangle
 * strip, put in quad order. Returns how many it wrote. */
int DList_GetWorldQuads(struct HSD_JObj *jobj, struct HSD_PObj *pobj, struct DListQuadInfo *out, int capacity);
/* Up to capacity triangles and quads of pobj's display list (a strip
 * gives one for each vertex after its second) in world space, with the
 * winding reversed.
 * Returns how many it wrote. */
int DList_GetWorldFaces(struct HSD_JObj *jobj, struct HSD_PObj *pobj, struct SpecialFaceSource *faces, int capacity);
/* How many vertices pobj's display list sends; 0 without a pobj or a
 * vertex layout it can read. */
int DList_CountVertices(struct HSD_PObj *pobj);
/* The index of attribute attr (a GXAttr: 9 position, 13 texture 0) of each
 * vertex of the list, in order: GetIndices copies them out, SetIndices
 * writes them back, SetSequentialIndices numbers them 0, 1, 2 and so on.
 * 1 on success; 0 when the layout has no attr, or Get/SetIndices meets
 * more than count vertices (the ones before it are already done). */
unsigned char DList_GetIndices(struct HSD_PObj *pobj, int attr, unsigned short *indices, int count);
int DList_SetIndices(struct HSD_PObj *pobj, int attr, unsigned short *indices, int count);
unsigned char DList_SetSequentialIndices(struct HSD_PObj *pobj, int attr);
/* Debug. A quad, line or point in world space through the current
 * camera, in one colour (blended), drawn over everything when zalways is
 * set. DebugDraw_ScreenFill covers scene's whole view with one colour,
 * depth units in front of the camera without a depth test, blended or,
 * with additive, added. */
void DebugDraw_Quad(struct Vec *p0, struct Vec *p1, struct Vec *p2, struct Vec *p3, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);
void DebugDraw_Line(struct Vec *p0, struct Vec *p1, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);
void DebugDraw_Point(struct Vec *p0, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);
void DebugDraw_ScreenFill(struct clCamera *scene, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char additive, float depth);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern float g_randTable48[];
extern float g_randTable64[64];
}

/* To the next place in one of the two tables, back to the start at the end. */
inline void StepRand64(int &index) {
    if (++index >= 64) {
        index = 0;
    }
}
inline void StepRand48(int &index) {
    if (++index >= 48) {
        index = 0;
    }
}

/* The next value (0 to 1) of one of the two tables of random numbers;
 * index is the reader's own place in it and goes round and round. */
inline float NextRand64(int &index) {
    if (index >= 64) {
        index = 0;
    }
    return g_randTable64[index++];
}
inline float NextRand48(int &index) {
    if (index >= 48) {
        index = 0;
    }
    return g_randTable48[index++];
}

#endif /* GAME_MIYAZAKISHARE_DLISTUTIL_H */
