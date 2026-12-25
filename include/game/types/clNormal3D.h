#ifndef GAME_TYPES_CLNORMAL3D_H
#define GAME_TYPES_CLNORMAL3D_H

struct HSD_JObj;
#include "game/types/AnimRow.h"
struct Quat;

/* A model loaded from a .dat archive (clNormal3D::Load). 0x5C bytes. The
 * class file is src/game/clNormal3D.cpp; the destructor there is
 * Object_DtorWithGXSync. */
struct clNormal3D {
    unsigned char _pad_00;        /* +0x00 */
    unsigned char quatRotations;  /* +0x01: the joint rotations were converted to
                                   * quaternions (Exec then drives savedRotation);
                                   * cleared when they are put back */
    unsigned char changed;        /* +0x02: frame was set since the last Exec */
    unsigned char animated;       /* +0x03: an animation row is attached (the joints
                                   * then need no dependency check) */
    int   jointCount;     /* +0x04 */
    float frame;          /* +0x08: animation frame, -1 = none */
    float loopFrame;      /* +0x0c: where the frame goes back to past endFrame */
    float endFrame;       /* +0x10: 0 = no loop */
    float speed;          /* +0x14: added to frame by Exec */
    float (*mtx)[4];      /* +0x18: copied into boundJoint each frame (Object_BindMatrixSource);
                           * when set, the getters use it, not the root joint */
    float (*animMtx)[4];  /* +0x1c: the same, set by SetAnimBinding */
    Quat *savedRotation;  /* +0x20: joint rotations kept across Exec */
    struct clRom *archive;  /* +0x24: the .dat FileLoader_Open loaded */
    AnimRows *sceneData;  /* +0x28: the archive's public symbol */
    HSD_JObj *root;       /* +0x2c */
    HSD_JObj *model;      /* +0x30: built by clModelM_Construct; used instead of root when set */
    AnimRow *row;         /* +0x34: the attached animation */
    unsigned char flag_38;        /* +0x38 */
    unsigned char flag_39;        /* +0x39 */
    unsigned char _pad_3a[2];     /* +0x3a */
    HSD_JObj *boundJoint; /* +0x3c: the joint mtx/animMtx drive (the root by default) */
    HSD_JObj **table;     /* +0x40: every joint of the model */
    int   count;          /* +0x44: entries in table, -1 before Load */
    unsigned char enabled;        /* +0x48 */
    unsigned char _pad_49[3];     /* +0x49 */
    float colorR;       /* +0x4c */
    float colorG;       /* +0x50 */
    float colorB;       /* +0x54 */
    float colorA;       /* +0x58 */
    clNormal3D(const char *file, unsigned char useSkinModel);
    ~clNormal3D();

    int Load(const char *path, int slot, unsigned char construct);
    void ReleaseAnimResource();
    void SetEnabled(unsigned char value);
    void SetFlags(unsigned int flags, HSD_JObj *jobj);
    void SetJObjFlagsAll(unsigned int flags);
    int SetAnimSpeed(float speed);
    int SetAnimFrame(float frame);
    void ClearJObjFlagsAll(unsigned int flags);
    void SetJObjPositionX(float x);
    void SetJObjPositionY(float y);
    void SetJObjPositionZ(float z);
    void SetJObjScaleVec(float *scale);
    float GetJObjRotationX();
    float GetJObjRotationZ();
    float (*GetJObjLocalMatrix())[4];
    float GetAnimFrame();
    int DriveAnimAndSkin(float frame, float speed, clNormal3D *source);
    int SetAnimBinding(float (*mtx)[4], HSD_JObj *jobj);
    int RenderJObjEx(HSD_JObj *jobj, int mode);
};

#endif /* GAME_TYPES_CLNORMAL3D_H */
