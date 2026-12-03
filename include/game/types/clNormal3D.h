#ifndef GAME_TYPES_CLNORMAL3D_H
#define GAME_TYPES_CLNORMAL3D_H

/* A model loaded from a .dat archive (clNormal3D_Load). 0x5C bytes. The
 * constructor is clNormal3D_Construct.c; the destructor is
 * Object_DtorWithGXSync. */
struct clNormal3D {
    unsigned char _pad_00;        /* +0x00 */
    unsigned char flag_01;        /* +0x01 */
    unsigned char _pad_02;        /* +0x02 */
    unsigned char flag_03;        /* +0x03 (Ghidra plate "loaded") */
    unsigned char _pad_04[4];     /* +0x04 */
    float scaleSpeed;     /* +0x08 */
    unsigned char _pad_0c[12];    /* +0x0c */
    int   pos_18;         /* +0x18 */
    int   pos_1c;         /* +0x1c */
    int   pos_20;         /* +0x20 */
    void *archive;        /* +0x24 */
    void *sceneData;      /* +0x28 */
    void *jobjRoot;       /* +0x2c */
    void *modelM;         /* +0x30 */
    unsigned char _pad_34[4];     /* +0x34 */
    unsigned char flag_38;        /* +0x38 */
    unsigned char flag_39;        /* +0x39 */
    unsigned char _pad_3a[2];     /* +0x3a */
    int   animIdx;        /* +0x3c */
    void *jobjList;       /* +0x40 */
    int   jobjCount;      /* +0x44 */
    unsigned char enabled;        /* +0x48 */
    unsigned char _pad_49[3];     /* +0x49 */
    float alpha_4c;       /* +0x4c */
    float alpha_50;       /* +0x50 */
    float alpha_54;       /* +0x54 */
    float alpha_58;       /* +0x58 */
    clNormal3D(const char *file, int useSkinModel);
    ~clNormal3D();
};

#endif /* GAME_TYPES_CLNORMAL3D_H */
