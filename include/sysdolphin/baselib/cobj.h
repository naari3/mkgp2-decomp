#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_COBJ_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_COBJ_H

/* The camera object functions of src/sysdolphin/baselib/cobj.c that the game
 * calls, with the definitions' types: HSD_CObj and HSD_CObjDesc stay
 * incomplete here, sysdolphin's Vec3 is the game's struct Vec, a Mtx /
 * MtxPtr is float (*)[4], and bool is int. */

/* HSD_CObjGetProjectionType / HSD_CObjSetProjectionType: sysdolphin's
 * values. */
#define PROJ_PERSPECTIVE 1
#define PROJ_FRUSTUM 2
#define PROJ_ORTHO 3

#ifdef __cplusplus
extern "C" {
#endif

struct HSD_CObj;
struct HSD_CObjDesc;
struct HSD_CameraAnim;
struct Vec;

void HSD_CObjAddAnim(struct HSD_CObj *cobj, struct HSD_CameraAnim *canim);
void HSD_CObjAnim(struct HSD_CObj *cobj);
void HSD_CObjReqAnim(struct HSD_CObj *cobj, float startframe);
void HSD_CObjSetupViewingMtx(struct HSD_CObj *cobj);
int HSD_CObjSetCurrent(struct HSD_CObj *cobj);
void HSD_CObjEndCurrent(void);
void HSD_CObjGetInterest(struct HSD_CObj *cobj, struct Vec *interest);
void HSD_CObjSetInterest(struct HSD_CObj *cobj, struct Vec *interest);
void HSD_CObjGetEyePosition(struct HSD_CObj *cobj, struct Vec *position);
void HSD_CObjSetEyePosition(struct HSD_CObj *cobj, struct Vec *position);
int HSD_CObjGetUpVector(struct HSD_CObj *cobj, struct Vec *up);
void HSD_CObjGetViewingMtx(struct HSD_CObj *cobj, float mtx[3][4]);
float (*HSD_CObjGetViewingMtxPtr(struct HSD_CObj *cobj))[4];
float (*HSD_CObjGetInvViewingMtxPtr(struct HSD_CObj *cobj))[4];
void HSD_CObjSetRoll(struct HSD_CObj *cobj, float roll);
float HSD_CObjGetFov(struct HSD_CObj *cobj);
float HSD_CObjGetAspect(struct HSD_CObj *cobj);
float HSD_CObjGetNear(struct HSD_CObj *cobj);
void HSD_CObjSetNear(struct HSD_CObj *cobj, float near);
float HSD_CObjGetFar(struct HSD_CObj *cobj);
void HSD_CObjSetFar(struct HSD_CObj *cobj, float far);
int HSD_CObjGetProjectionType(struct HSD_CObj *cobj);
void HSD_CObjSetProjectionType(struct HSD_CObj *cobj, unsigned int proj_type);
void HSD_CObjSetPerspective(struct HSD_CObj *cobj, float fov, float aspect);
void HSD_CObjSetFrustum(struct HSD_CObj *cobj, float top, float bottom, float left, float right);
void HSD_CObjGetPerspective(struct HSD_CObj *cobj, float *top, float *bottom);
struct HSD_CObj *HSD_CObjGetCurrent(void);
struct HSD_CObj *HSD_CObjLoadDesc(struct HSD_CObjDesc *desc);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_COBJ_H */
