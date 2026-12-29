#ifndef GAME_TYPES_HSD_DESC_H
#define GAME_TYPES_HSD_DESC_H

/*
 * Layouts of the HSD descriptors the game defines as static data and hands
 * to HSD_LObjLoadDesc / HSD_CObjLoadDesc: sysdolphin's own types, as
 * libs/melee/src/sysdolphin/baselib has them, written with plain C types so
 * that a game unit can use them without the HSD headers (HSD_CObjDesc only
 * in its perspective form, the one the game uses). The
 * 16-bit and 8-bit members are why these objects must not be written as
 * arrays of words: docs/notes/port_abi.md, "Static HSD descriptors".
 */
struct HSD_WObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ float pos[3];
    /* 0x10 */ void *robjdesc;
};

struct HSD_LightDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct HSD_LightDesc *next;
    /* 0x08 */ unsigned short flags;
    /* 0x0A */ unsigned short attnflags;
    /* 0x0C */ unsigned char color[4];
    /* 0x10 */ HSD_WObjDesc *position;
    /* 0x14 */ HSD_WObjDesc *interest;
    /* 0x18 */ union {
        void *data;
        float *shininess;                    /* infinite light */
        struct HSD_LightPointDesc *point; /* point light */
        struct HSD_LightSpotDesc *spot;   /* spot light */
    } u;
};

/* What HSD_LightDesc.u points at for a point light and for a spot light
 * (HSD_LightPointDesc, HSD_LightSpotDesc); an infinite light points at its
 * shininess, a float. */
struct HSD_LightPointDesc {
    /* 0x00 */ float ref_br;
    /* 0x04 */ float ref_dist;
    /* 0x08 */ unsigned int dist_func;
};

struct HSD_LightSpotDesc {
    /* 0x00 */ float cutoff;
    /* 0x04 */ unsigned int spot_func;
    /* 0x08 */ float ref_br;
    /* 0x0C */ float ref_dist;
    /* 0x10 */ unsigned int dist_func;
};

/* The "scene_data" public object of a scene archive: one camera with its
 * animations (Scene3D, clACamera) and a zero-terminated light list whose
 * entries each head a chain of light descriptions (SceneDrawList,
 * LObjList). The camera's animation is two links down,
 * camera->anim->value; each link may be null (clACamera.h walks them). */
struct BuiltinSceneCameraAnim {
    /* 0x00 */ void *value;
};

struct BuiltinSceneCamera {
    /* 0x00 */ void *desc;  /* camera description (HSD_CObjDesc layout) */
    /* 0x04 */ BuiltinSceneCameraAnim *anim;
};

struct BuiltinSceneLight {
    /* 0x00 */ HSD_LightDesc *desc;
};

struct BuiltinSceneDesc {
    /* 0x00 */ void *models;  /* not read by the game */
    /* 0x04 */ BuiltinSceneCamera *camera;
    /* 0x08 */ BuiltinSceneLight **lights;
};

/* Perspective camera (projection_type 1). */
struct HSD_CObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ unsigned short flags;
    /* 0x06 */ unsigned short projection_type;
    /* 0x08 */ short viewport[4];          /* xmin, xmax, ymin, ymax */
    /* 0x10 */ unsigned short scissor[4];  /* left, right, top, bottom */
    /* 0x18 */ HSD_WObjDesc *eyepos;
    /* 0x1C */ HSD_WObjDesc *interest;
    /* 0x20 */ float roll;
    /* 0x24 */ float *up_vector;
    /* 0x28 */ float nnear;
    /* 0x2C */ float ffar;
    /* 0x30 */ float fov;
    /* 0x34 */ float aspect;
};

/*
 * Static material description handed to HSD. The image
 * itself is texture data, so it is an array of bytes.
 */
struct HSD_ImageDesc {
    /* 0x00 */ void *img_ptr;
    /* 0x04 */ unsigned short width;
    /* 0x06 */ unsigned short height;
    /* 0x08 */ unsigned int format;
    /* 0x0C */ unsigned int mipmap;
    /* 0x10 */ float minLOD;
    /* 0x14 */ float maxLOD;
};

struct HSD_TObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct HSD_TObjDesc *next;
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
    /* 0x4C */ HSD_ImageDesc *imagedesc;
    /* 0x50 */ void *tlutdesc;
    /* 0x54 */ void *lod;
    /* 0x58 */ void *tev;
};

struct HSD_Material {
    /* 0x00 */ unsigned char ambient[4];
    /* 0x04 */ unsigned char diffuse[4];
    /* 0x08 */ unsigned char specular[4];
    /* 0x0C */ float alpha;
    /* 0x10 */ float shininess;
};

struct HSD_MObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ unsigned int rendermode;
    /* 0x08 */ HSD_TObjDesc *texdesc;
    /* 0x0C */ HSD_Material *mat;
    /* 0x10 */ void *renderdesc;
    /* 0x14 */ void *pedesc;
};

#endif
