#ifndef GAME_TYPES_CLACAMERA_H
#define GAME_TYPES_CLACAMERA_H

#include "game/types/clCamera.h"
#include "sysdolphin/baselib/cobj.h"

struct HSD_CameraAnim;

static inline struct HSD_CameraAnim *Scene3DCameraAnim_Value(Scene3DCameraAnim *anim) {
    if (anim == 0) {
        return 0;
    }
    return (struct HSD_CameraAnim *)anim->value;
}

static inline struct HSD_CameraAnim *Scene3DCamera_Anim(Scene3DCamera *camera) {
    if (camera == 0) {
        return 0;
    }
    return Scene3DCameraAnim_Value(camera->anim);
}

static inline struct HSD_CameraAnim *Scene3DDesc_CameraAnim(Scene3DDesc *desc) {
    if (desc == 0) {
        return 0;
    }
    return Scene3DCamera_Anim(desc->camera);
}

/* A clCamera that plays the camera animation of its scene (0x3090 bytes,
 * vtable __vt__9clACamera). */
struct clACamera : clCamera {
    unsigned char restart; /* 0x3084: the next Tick shows frame as is */
    float speed;           /* 0x3088 */
    float frame;           /* 0x308C */
    clACamera(const char *path) : clCamera(path) {
        speed = -1.0f;
        frame = 0.0f;
    }
    clACamera(const char *path, float animSpeed, float startFrame) : clCamera(path) {
        speed = animSpeed;
        frame = startFrame;
    }
    virtual ~clACamera() {}
    void Start(float startFrame, float animSpeed) {
        if (cobj) {
            restart = 1;
            frame = startFrame;
            speed = animSpeed;
            HSD_CObjAddAnim(cobj, Scene3DDesc_CameraAnim(desc));
            HSD_CObjReqAnim(cobj, frame);
            HSD_CObjAnim(cobj);
        }
    }
    void Tick(float still) {
        if (still != speed) {
            if (restart) {
                restart = 0;
            } else {
                frame += speed;
            }
            HSD_CObjReqAnim(cobj, frame);
            HSD_CObjAnim(cobj);
        }
    }
    /* Jumps to frame f, unless the camera or f is before the start; the next
     * Tick then shows that frame as is. */
    void SetFrame(float f) {
        if (frame < 0.0f || f < 0.0f) {
            return;
        }
        restart = 1;
        frame = f;
    }
};

#endif /* GAME_TYPES_CLACAMERA_H */
