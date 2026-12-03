/* clNormal3D and BananaField are C++ classes: declare them before the C part names them. */
#pragma cplusplus on
#include "game/types/clNormal3D.h"
#include "game/types/Banana.h"
#include "game/types/BananaField.h"
#pragma cplusplus reset

/* BananaField_Render (0x80196AA0): draws idle bananas, then the bouncing/fading hit ones. */

extern const float lbl_806D95B8;
extern const float lbl_806D95BC;
extern const float lbl_806D95C0;
extern const float lbl_806D95C4;
extern const float lbl_806D95C8;
extern const float lbl_806D95CC;
extern const float lbl_806D95D0;
extern const float lbl_806D95D4;
extern void Object_SetJObjRotationX(void *obj, float v);
extern void Object_SetJObjRotationZ(void *obj, float v);
extern void Object_SetColorAlphaOnly(void *obj, float a, int idx);
extern void Object_SetJObjPositionXYZ(void *obj, float x, float y, float z);
extern void Object_RenderJObjTree(void *obj, int flags);
extern float LUT_Sin12Bit(float a);
extern float LookupCos(float a);
extern float LookupSin(float a);

void BananaField_Render(BananaField *self) {
    Banana *b;
    float yofs;

    if (self->model == 0 || self->items == 0 || self->count == 0) {
        return;
    }
    Object_SetJObjRotationX(self->model, lbl_806D95B8);
    Object_SetJObjRotationZ(self->model, lbl_806D95B8);
    Object_SetColorAlphaOnly(self->model, lbl_806D95BC, 0);
    b = self->items;
    yofs = lbl_806D95C0;
    for (; b < self->items + self->count; b++) {
        if (b->state == 0) {
            Object_SetJObjPositionXYZ(self->model, b->x, yofs + b->y, b->z);
            Object_RenderJObjTree(self->model, 7);
        }
    }
    for (b = self->items; b < self->items + self->count; b++) {
        if (b->state == 1) {
            Object_SetJObjPositionXYZ(self->model, b->x, lbl_806D95C4 * LUT_Sin12Bit(lbl_806D95C8 * b->timer) + b->y, b->z);
            Object_SetJObjRotationX(self->model, lbl_806D95CC * (lbl_806D95D0 * b->timer) * LookupCos(b->angle));
            Object_SetJObjRotationZ(self->model, lbl_806D95CC * (lbl_806D95D0 * b->timer) * LookupSin(b->angle));
            Object_SetColorAlphaOnly(self->model, lbl_806D95BC - lbl_806D95D4 * b->timer, 0);
            Object_RenderJObjTree(self->model, 7);
        }
    }
}

/* BananaField_CheckCollision (0x80196C5C): tests each idle banana against the kart
 * and starts its hit animation. */

#include "game/types/Vec.h"

extern int g_characterId;
extern const float lbl_806D95D8;
extern int BananaField_TestHitBox(int chara, float (*mtx)[4], Vec *pos, float radius); /* the caller tests only the low byte (clrlwi.) */
extern double atan2(double, double);

void BananaField_CheckCollision(BananaField *self, char *kart) {
    Banana *b;
    Vec pos;

    if (self->model == 0 || self->items == 0 || self->count == 0) {
        return;
    }
    self->hit = 0;
    for (b = self->items; b < self->items + self->count; b++) {
        if (b->state == 0) {
            pos.x = b->x;
            pos.y = lbl_806D95D0 + b->y;
            pos.z = b->z;
            if ((unsigned char)BananaField_TestHitBox(g_characterId, (float (*)[4])kart, &pos, lbl_806D95D0)) {
                self->hit = 1;
                b->state = 1;
                b->timer = lbl_806D95B8;
                b->angle = atan2(*(float *)(kart + 0xC) - b->x, *(float *)(kart + 0x2C) - b->z);
            }
        } else if (b->state == 1) {
            b->timer += lbl_806D95BC;
            if (b->timer > lbl_806D95D8) {
                b->state = 2;
            }
        }
    }
}

#pragma cplusplus on
extern "C" {
void *AllocArray(int size);
void Object_SetJObjScaleXYZ(void *, float, float, float);
void Object_SetJObjRotationY(void *, float);
void clNormal3D_SetScale(void *, float, int, float, float, float);
int Object_SetField8_AndDirty(void *, float);
void clNormal3D_Exec(void *);
unsigned char IsSpawnTableTerminator(void *);
unsigned char Terrain_GetGroundHeight(float *pos, float *height, int, int);
extern char lbl_8037DA7C[];
}

struct SpawnEntry {
    float pos[3];
    int extra;
};

extern SpawnEntry *g_bananaSpawnTables[2];

BananaField::BananaField(int course) {
    SpawnEntry *spawn;
    int i;
    float height;

    model = 0;
    items = 0;
    count = 0;
    hit = 0;
    model = new clNormal3D(lbl_8037DA7C, 1);
    Object_SetJObjScaleXYZ(model, 2.5f, 2.5f, 2.5f);
    Object_SetJObjRotationY(model, 3.141592f);
    clNormal3D_SetScale(model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetField8_AndDirty(model, 153.0f);
    clNormal3D_Exec(model);
    spawn = g_bananaSpawnTables[course];
    count = 0;
    while (1) {
        if (IsSpawnTableTerminator(&spawn[count])) {
            break;
        }
        count++;
    }
    if (count <= 0) {
        count = 0;
        return;
    }
    items = (Banana *)AllocArray(count * sizeof(Banana));
    for (i = 0; i < count; i++) {
        items[i].state = 0;
        items[i].x = spawn[i].pos[0];
        items[i].y = spawn[i].pos[1];
        items[i].z = spawn[i].pos[2];
        if (Terrain_GetGroundHeight(&items[i].x, &height, 0, 0)) {
            items[i].y = height;
        }
    }
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* BananaField_TestHitBox (0x80196F60): oriented-box test of a point against the kart
 * matrix, using the per-character half extents in BananaField_TestHitBox_rodata_8037D9E0. */

extern Vec BananaField_TestHitBox_rodata_8037D9E0[];
extern float Vec3_Dot(const Vec *a, const Vec *b);
extern float Vec3_Magnitude(const Vec *v);
extern void PSVECScale(const Vec *src, Vec *dst, float s);

int BananaField_TestHitBox(int chara, float (*mtx)[4], Vec *pos, float radius) {
    Vec *ext = &BananaField_TestHitBox_rodata_8037D9E0[chara];
    Vec rel;
    Vec axis;
    float mag;
    float d;
    float lim;

    rel.x = pos->x - mtx[0][3];
    rel.y = pos->y - mtx[1][3];
    rel.z = pos->z - mtx[2][3];
    axis.x = mtx[0][1];
    axis.y = mtx[1][1];
    axis.z = mtx[2][1];
    if (Vec3_Dot(&rel, &axis) < -radius) {
        return 0;
    }
    axis.x = mtx[0][0];
    axis.y = mtx[1][0];
    axis.z = mtx[2][0];
    mag = Vec3_Magnitude(&axis);
    if (lbl_806D95B8 != mag) {
        PSVECScale(&axis, &axis, lbl_806D95BC / mag);
    }
    d = Vec3_Dot(&rel, &axis);
    lim = ext->z * mag + radius;
    if (d > lim) {
        return 0;
    }
    if (d < -lim) {
        return 0;
    }
    axis.x = mtx[0][2];
    axis.y = mtx[1][2];
    axis.z = mtx[2][2];
    mag = Vec3_Magnitude(&axis);
    if (lbl_806D95B8 != mag) {
        PSVECScale(&axis, &axis, lbl_806D95BC / mag);
    }
    d = Vec3_Dot(&rel, &axis);
    if (d > ext->x * mag + radius) {
        return 0;
    }
    return !(d < -(ext->y * mag));
}

