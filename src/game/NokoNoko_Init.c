#pragma cplusplus on
/* Observed allocation sizes; external constructors own unobserved fields.
 * Automatic new-expression cleanup replaces the old manual exception tables. */
#include "game/types/clNormal3D.h"
#include "game/types/Vec3.h"
struct NokoEntity {
    NokoEntity *next;
    unsigned char opaque04[60];
    NokoEntity(const Vec3 *);
    ~NokoEntity() {}
};
#include "game/types/SpawnRow.h"
extern "C" {
extern unsigned char g_nokonokoEnable;
extern NokoEntity *g_nokonokoHead;
extern clNormal3D *g_nokonokoModels[];
extern Vec3 g_nokonokoHitPos;
extern const char *NokoNoko_Init_data_80495D34[];
extern SpawnRow NokoNoko_Init_data_80495C28[];
extern float NokoNoko_data_806CFBD8, g_nokonokoHitRadius;
extern int g_nokonokoRandIndex;
extern const float lbl_806D9324, lbl_806D931C, lbl_806D9354;
unsigned int OSGetTick(void);
unsigned char IsSpawnTableTerminator(const SpawnRow *);
int clNormal3D_SetScale(clNormal3D *, float, unsigned int, float, float, float);
void Object_SetJObjScaleXYZ(clNormal3D *, float, float, float);
}
static inline void DestroyNormals() {
    clNormal3D **cursor = g_nokonokoModels;
    int i = 0;
    for (; i < 4; ++i, ++cursor) {
        if (*cursor) delete *cursor;
    }
}
extern "C" void NokoNoko_Init(float value) {
    if (g_nokonokoEnable) {
        while (g_nokonokoHead) {
            NokoEntity *p = g_nokonokoHead;
            g_nokonokoHead = p->next;
            delete p;
        }
        DestroyNormals();
    }
    g_nokonokoHead = 0;
    g_nokonokoModels[0] = 0;
    g_nokonokoModels[1] = 0;
    g_nokonokoModels[2] = 0;
    g_nokonokoModels[3] = 0;
    unsigned int tick = OSGetTick();
    int seconds = (int)(tick / (*(volatile unsigned int *)0x800000F8 >> 2));
    g_nokonokoEnable = 0;
    g_nokonokoHitPos.x = lbl_806D9324;
    g_nokonokoHitPos.y = lbl_806D9324;
    g_nokonokoHitPos.z = lbl_806D9324;
    g_nokonokoHitRadius = lbl_806D9324;
    g_nokonokoRandIndex = seconds % 64;
    g_nokonokoModels[0] = new clNormal3D(NokoNoko_Init_data_80495D34[0], 0);
    clNormal3D_SetScale(g_nokonokoModels[0], lbl_806D9324, 0, lbl_806D931C, lbl_806D9324, lbl_806D9324);
    Object_SetJObjScaleXYZ(g_nokonokoModels[0], lbl_806D9354, lbl_806D9354, lbl_806D9354);
    g_nokonokoModels[1] = new clNormal3D(NokoNoko_Init_data_80495D34[1], 0);
    clNormal3D_SetScale(g_nokonokoModels[1], lbl_806D9324, 0, lbl_806D931C, lbl_806D9324, lbl_806D9324);
    Object_SetJObjScaleXYZ(g_nokonokoModels[1], lbl_806D9354, lbl_806D9354, lbl_806D9354);
    g_nokonokoModels[2] = new clNormal3D(NokoNoko_Init_data_80495D34[2], 0);
    clNormal3D_SetScale(g_nokonokoModels[2], lbl_806D9324, 0, lbl_806D931C, lbl_806D9324, lbl_806D9324);
    Object_SetJObjScaleXYZ(g_nokonokoModels[2], lbl_806D9354, lbl_806D9354, lbl_806D9354);
    g_nokonokoModels[3] = new clNormal3D(NokoNoko_Init_data_80495D34[3], 1);
    clNormal3D_SetScale(g_nokonokoModels[3], lbl_806D9324, 0, lbl_806D931C, lbl_806D9324, lbl_806D9324);
    Object_SetJObjScaleXYZ(g_nokonokoModels[3], lbl_806D9354, lbl_806D9354, lbl_806D9354);
    NokoEntity *tail = 0;
    for (SpawnRow *row = NokoNoko_Init_data_80495C28; !IsSpawnTableTerminator(row); ++row) {
        Vec3 pos;
        pos.x = row->x;
        pos.y = row->y;
        pos.z = row->z;
        NokoEntity *node = new NokoEntity(&pos);
        if (node) {
            if (tail) tail->next = node;
            else g_nokonokoHead = node;
            tail = node;
        }
    }
    NokoNoko_data_806CFBD8 = value;
    g_nokonokoHitPos.x = lbl_806D9324;
    g_nokonokoHitPos.y = lbl_806D9324;
    g_nokonokoHitPos.z = lbl_806D9324;
    g_nokonokoHitRadius = lbl_806D9324;
    g_nokonokoEnable = 1;
}

