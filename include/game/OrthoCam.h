#ifndef GAME_ORTHOCAM_H
#define GAME_ORTHOCAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

typedef struct CamView {
    unsigned char active;
    void *cobj;
    float a;
    float b;
    float c;
    float d;
#ifdef __cplusplus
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
