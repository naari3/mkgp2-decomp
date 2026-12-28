#ifndef GAME_ORTHOCAM_H
#define GAME_ORTHOCAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HSD_CObj;
typedef struct CamView {
    unsigned char active;
    struct HSD_CObj *cobj;
    float left;   /* the frustum handed to HSD_CObjSetFrustum */
    float right;
    float top;
    float bottom;
#ifdef __cplusplus
    CamView();     /* OrthoCam.cpp, inline */
    void Free();   /* OrthoCam.cpp, inline: unref the camera and free */
    float GetFov();
    float GetAspect();
    void ShiftFrustum(float x, float y);
    void End();
    void SetupLights();
    unsigned char Begin();
#endif
} CamView;

#ifdef __cplusplus
extern "C" {
#endif

int OrthoCam_Acquire(void);
CamView *OrthoCam_GetView(void);
void OrthoCam_Release(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ORTHOCAM_H */
