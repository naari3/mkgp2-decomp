#ifndef GAME_TYPES_CLACAMERA_H
#define GAME_TYPES_CLACAMERA_H

#include "game/types/clCamera.h"

static inline void *Scene3DCameraAnim_Value(Scene3DCameraAnim *anim) {
    if (anim == 0) {
        return 0;
    }
    return anim->value;
}
static inline void *Scene3DCamera_Anim(Scene3DCamera *camera) {
    if (camera == 0) {
        return 0;
    }
    return Scene3DCameraAnim_Value(camera->anim);
}
static inline void *Scene3DDesc_CameraAnim(Scene3DDesc *desc) {
    if (desc == 0) {
        return 0;
    }
    return Scene3DCamera_Anim(desc->camera);
}

extern "C" {
void HSD_CObjAddAnim(void *cobj, void *anim);
void HSD_CObjReqAnim(void *cobj, float frame);
void HSD_CObjAnim(void *cobj);
}

/* A clCamera that plays the camera animation of its scene (0x3090 bytes,
 * vtable __vt__9clACamera). Everything but the destructor is inline.
 *
 * CLACAMERA_EXTERN_DTOR: only declare the destructor, so the unit emits no
 * weak copy of it and of the vtable. */
struct clACamera : clCamera {
    unsigned char restart; /* 0x3084: the next Tick shows frame as is */
    float speed;           /* 0x3088 */
    float frame;           /* 0x308C */
    clACamera(const char *path) : clCamera(path) {
        speed = -1.0f;
        frame = 0.0f;
    }
    clACamera(const char *path, float s, float f) : clCamera(path) {
        speed = s;
        frame = f;
    }
#ifdef CLACAMERA_EXTERN_DTOR
    virtual ~clACamera();
#else
    virtual ~clACamera() {}
#endif
    void Start(float f, float s) {
        if (cobj) {
            restart = 1;
            frame = f;
            speed = s;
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
};

#endif /* GAME_TYPES_CLACAMERA_H */
