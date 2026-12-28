#ifndef GAME_ORTHOCAM_H
#define GAME_ORTHOCAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HSD_CObj;
struct CamView {
    unsigned char active;
    struct HSD_CObj *cobj;
    float left;   /* the frustum handed to HSD_CObjSetFrustum */
    float right;
    float top;
    float bottom;
    CamView();     /* OrthoCam.cpp, inline */
    void Free();   /* OrthoCam.cpp, inline: unref the camera and free */
    float GetFov();
    float GetAspect();
    void ShiftFrustum(float x, float y);
    void End();
    void SetupLights();
    unsigned char Begin();
};

extern "C" {

int OrthoCam_Acquire();
CamView *OrthoCam_GetView();
void OrthoCam_Release();

}

#endif /* GAME_ORTHOCAM_H */
