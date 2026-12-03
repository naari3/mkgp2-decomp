#ifndef GAME_TYPES_SCENE3DDESC_H
#define GAME_TYPES_SCENE3DDESC_H

/* The scene description a clCamera loads from its archive (clCamera +0x2C).
 * The camera's animation is two links down: desc->camera->anim->value.
 * Each link may be null (clACamera.h walks them). */
typedef struct Scene3DCameraAnim {
    void *value;
} Scene3DCameraAnim;

typedef struct Scene3DCamera {
    void *desc;
    Scene3DCameraAnim *anim;
} Scene3DCamera;

typedef struct Scene3DDesc {
    void *models;
    Scene3DCamera *camera;
} Scene3DDesc;


#endif /* GAME_TYPES_SCENE3DDESC_H */
