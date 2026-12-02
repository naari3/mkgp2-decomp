#ifndef GAME_TYPES_SCENE3DVIEW_H
#define GAME_TYPES_SCENE3DVIEW_H

/* The members of a Scene3D (0x3084 bytes, C++ class with a __vt__9clCGameKP at 0)
 * that the C helpers read through a plain pointer. */
typedef struct Scene3DView {
    unsigned char pad_0000[4];
    void *camera;                    /* 0x0004: HSD_CObj */
    unsigned char pad_0008[0x20];
    void *active;                    /* 0x0028: nonzero once the camera is set up */
    unsigned char pad_002C[0x3008];
    unsigned char projection[0x48];  /* 0x3034 */
    float nearZ;                     /* 0x307C */
    float farZ;                      /* 0x3080 */
} Scene3DView;

#endif /* GAME_TYPES_SCENE3DVIEW_H */
