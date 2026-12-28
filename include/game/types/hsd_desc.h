#ifndef GAME_TYPES_HSD_DESC_H
#define GAME_TYPES_HSD_DESC_H

/*
 * Layouts of the HSD descriptors the game defines as static data and hands
 * to HSD_LObjLoadDesc / HSD_CObjLoadDesc (the same layouts as HSD_WObjDesc,
 * HSD_LightDesc and HSD_CObjDesc in libs/melee/src/sysdolphin/baselib).
 * Plain C types, so a data unit can use them without the HSD headers. The
 * 16-bit and 8-bit members are why these objects must not be written as
 * arrays of words: docs/notes/port_abi.md, "Static HSD descriptors".
 */
typedef struct BuiltinWObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ float pos[3];
    /* 0x10 */ void *robjdesc;
} BuiltinWObjDesc;

typedef struct BuiltinLightDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct BuiltinLightDesc *next;
    /* 0x08 */ unsigned short flags;
    /* 0x0A */ unsigned short attnflags;
    /* 0x0C */ unsigned char color[4];
    /* 0x10 */ BuiltinWObjDesc *position;
    /* 0x14 */ BuiltinWObjDesc *interest;
    /* 0x18 */ union {
        void *data;
        float *shininess;                    /* infinite light */
        struct BuiltinLightPointDesc *point; /* point light */
        struct BuiltinLightSpotDesc *spot;   /* spot light */
    } u;
} BuiltinLightDesc;

/* What BuiltinLightDesc.u points at for a point light and for a spot light
 * (HSD_LightPointDesc, HSD_LightSpotDesc); an infinite light points at its
 * shininess, a float. */
typedef struct BuiltinLightPointDesc {
    /* 0x00 */ float ref_br;
    /* 0x04 */ float ref_dist;
    /* 0x08 */ unsigned int dist_func;
} BuiltinLightPointDesc;

typedef struct BuiltinLightSpotDesc {
    /* 0x00 */ float cutoff;
    /* 0x04 */ unsigned int spot_func;
    /* 0x08 */ float ref_br;
    /* 0x0C */ float ref_dist;
    /* 0x10 */ unsigned int dist_func;
} BuiltinLightSpotDesc;

/* The "scene_data" public object of a scene archive: one camera with its
 * animations (Scene3D, clACamera) and a zero-terminated light list whose
 * entries each head a chain of light descriptions (SceneDrawList,
 * LObjList). The camera's animation is two links down,
 * camera->anim->value; each link may be null (clACamera.h walks them). */
typedef struct BuiltinSceneCameraAnim {
    /* 0x00 */ void *value;
} BuiltinSceneCameraAnim;

typedef struct BuiltinSceneCamera {
    /* 0x00 */ void *desc;  /* camera description (BuiltinCObjDesc layout) */
    /* 0x04 */ BuiltinSceneCameraAnim *anim;
} BuiltinSceneCamera;

typedef struct BuiltinSceneLight {
    /* 0x00 */ BuiltinLightDesc *desc;
} BuiltinSceneLight;

typedef struct BuiltinSceneDesc {
    /* 0x00 */ void *models;  /* not read by the game */
    /* 0x04 */ BuiltinSceneCamera *camera;
    /* 0x08 */ BuiltinSceneLight **lights;
} BuiltinSceneDesc;

/* Perspective camera (projection_type 1). */
typedef struct BuiltinCObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ unsigned short flags;
    /* 0x06 */ unsigned short projection_type;
    /* 0x08 */ short viewport[4];          /* xmin, xmax, ymin, ymax */
    /* 0x10 */ unsigned short scissor[4];  /* left, right, top, bottom */
    /* 0x18 */ BuiltinWObjDesc *eyepos;
    /* 0x1C */ BuiltinWObjDesc *interest;
    /* 0x20 */ float roll;
    /* 0x24 */ float *up_vector;
    /* 0x28 */ float nnear;
    /* 0x2C */ float ffar;
    /* 0x30 */ float fov;
    /* 0x34 */ float aspect;
} BuiltinCObjDesc;

/*
 * Static material description handed to HSD (the same layouts as
 * HSD_ImageDesc, HSD_TObjDesc, HSD_Material and HSD_MObjDesc). The image
 * itself is texture data, so it is an array of bytes.
 */
typedef struct BuiltinImageDesc {
    /* 0x00 */ void *img_ptr;
    /* 0x04 */ unsigned short width;
    /* 0x06 */ unsigned short height;
    /* 0x08 */ unsigned int format;
    /* 0x0C */ unsigned int mipmap;
    /* 0x10 */ float minLOD;
    /* 0x14 */ float maxLOD;
} BuiltinImageDesc;

typedef struct BuiltinTObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct BuiltinTObjDesc *next;
    /* 0x08 */ int id;
    /* 0x0C */ int src;
    /* 0x10 */ float rotate[3];
    /* 0x1C */ float scale[3];
    /* 0x28 */ float translate[3];
    /* 0x34 */ int wrap_s;
    /* 0x38 */ int wrap_t;
    /* 0x3C */ unsigned char repeat_s;
    /* 0x3D */ unsigned char repeat_t;
    /* 0x3E */ unsigned char pad_3E[2];
    /* 0x40 */ unsigned int blend_flags;
    /* 0x44 */ float blending;
    /* 0x48 */ int magFilt;
    /* 0x4C */ BuiltinImageDesc *imagedesc;
    /* 0x50 */ void *tlutdesc;
    /* 0x54 */ void *lod;
    /* 0x58 */ void *tev;
} BuiltinTObjDesc;

typedef struct BuiltinMaterial {
    /* 0x00 */ unsigned char ambient[4];
    /* 0x04 */ unsigned char diffuse[4];
    /* 0x08 */ unsigned char specular[4];
    /* 0x0C */ float alpha;
    /* 0x10 */ float shininess;
} BuiltinMaterial;

typedef struct BuiltinMObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ unsigned int rendermode;
    /* 0x08 */ BuiltinTObjDesc *texdesc;
    /* 0x0C */ BuiltinMaterial *mat;
    /* 0x10 */ void *renderdesc;
    /* 0x14 */ void *pedesc;
} BuiltinMObjDesc;

#endif
