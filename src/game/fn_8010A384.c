#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
typedef float Mtx44[4][4];

extern void GetSpawnPosition(void *out, float x, float y, float z);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void Effect_SeC2_PositionalUpdate(void);
extern void Vec3_Copy(void *dst, void *src);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Vec3_Lerp(void *dst, Vec *a, Vec *b, float t);
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern float KartFxParam_GetConst1p5(void *kart);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern float BuildOrientationFromYaw(float yaw);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Matrix4_Identity(Mtx44 m);
extern void Matrix4_PreMultiplyRotX(Mtx44 dst, Mtx44 src, float a);
extern void Matrix4_PreMultiplyRotY(Mtx44 dst, Mtx44 src, float a);
extern void Matrix4_PreMultiplyRotZ(Mtx44 dst, Mtx44 src, float a);
extern void Matrix4_PreMultiplyTranslation(Mtx44 dst, Mtx44 src, float x, float y, float z);
extern void Mtx44_Scale_Uniform(Mtx44 dst, Mtx44 src, float s);
extern void Mtx44_Translate(Mtx44 dst, Mtx44 src, Vec *v);
extern void Effect_BindRes5Aor5B_AnimSpeed(void *e, Mtx44 m, float speed);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);

extern unsigned char lbl_805DF3D0[];

#define KART_FLAGS(k) (*(unsigned long long *)(*(unsigned char **)((unsigned char *)(k) + 0x304) + 0x10))

static inline unsigned char Kart_IsFlag200(void *kart)
{
    unsigned char result;
    if ((KART_FLAGS(kart) & 0x20000000000ULL) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

void fn_8010A384(ItemObject *self, unsigned char *sub)
{
    Mtx44 m;
    Vec t;
    Vec t2;
    Vec t3;
    Vec t4;
    Vec b;
    Vec a;
    Vec p;
    float w;

    switch (self->step) {
    case 0:
        *(unsigned int *)(sub + 0x8) = 10;
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            *(float *)(sub + 0x14) = 0.0f;
            *(unsigned char **)(sub + 0x4C) = DrawEffect_SpawnDirect(Effect_SeC2_PositionalUpdate);
            *(float *)(sub + 0x18) = 0.0f;
            Vec3_Copy(sub + 0x34, &self->position);
            Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(*(void **)(sub + 0x9C)));
            t.y += 25.0f;
            Vec3_Copy(sub + 0x34, &t);
            self->subStep++;
        case 1:
            *(float *)(sub + 0x14) += 0.05f;
            if (1.0f < *(float *)(sub + 0x14)) {
                *(float *)(sub + 0x14) = 1.0f;
            }
            if (1.0f == *(float *)(sub + 0x14) && Kart_IsFlag200(*(void **)(sub + 0x9C)) == 1) {
                self->subStep++;
            }
            if (!(KART_FLAGS(*(void **)(sub + 0x9C)) & 0x400000000ULL)) {
                self->subStep = 3;
            }
            break;
        case 2:
            *(float *)(sub + 0x18) += 0.016666668f;
            if (1.0f < *(float *)(sub + 0x18)) {
                *(float *)(sub + 0x18) = 1.0f;
            }
            if (!(KART_FLAGS(*(void **)(sub + 0x9C)) & 0x20000000000ULL)) {
                *(float *)(sub + 0x14) = 0.0f;
                self->subStep++;
            }
            break;
        case 3:
            *(float *)(sub + 0x14) += 0.05f;
            if (1.0f < *(float *)(sub + 0x14)) {
                *(float *)(sub + 0x14) = 1.0f;
            }
            *(float *)(sub + 0x18) = *(float *)(sub + 0x18) - 0.016666668f;
            if (*(float *)(sub + 0x18) < 0.0f) {
                *(float *)(sub + 0x18) = 0.0f;
                self->sprite.alpha = self->sprite.alpha - 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    if (*(unsigned char **)(sub + 0x4C)) {
                        (*(unsigned char **)(sub + 0x4C))[0xC9] = 1;
                    }
                    *(unsigned char **)(sub + 0x4C) = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    return;
                }
            }
            break;
        }
        if (!Kart_IsFlag200(*(void **)(sub + 0x9C))) {
            Mtx44_GetTranslation_RowMajor(&t2, KartDriver_GetKartRootMtx(*(void **)(sub + 0x9C)));
            t2.y += 25.0f;
            Vec3_Copy(sub + 0x34, &t2);
        }
        if (1.0f != *(float *)(sub + 0x14) || !(KART_FLAGS(*(void **)(sub + 0x9C)) & 0x20000000000ULL)) {
            a = self->position;
            b = *(Vec *)(sub + 0x34);
            Vec3_Lerp(&self->position, &b, &a, *(float *)(sub + 0x14));
        }
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 1.570796f, 0.17453289f);
        w = *(float *)(sub + 0x14);
        self->rotation.y =
            self->rotation.y * (1.0f - w) + w * Vec3_HorizontalYawTo(&self->position, lbl_805DF3D0 + 0x80);
        Item_DecayVelocityScalar(self, KartFxParam_GetConst1p5(*(void **)(sub + 0x9C)));
        if (*(unsigned char **)(sub + 0x9C) && *(unsigned int *)(sub + 0x8) == 0) {
            unsigned char *fl = *(unsigned char **)(*(unsigned char **)(sub + 0x9C) + 0x304);
            if (!(*(unsigned long long *)(fl + 0x10) & 0x400000000ULL)) {
                *(unsigned int *)(sub + 0x4) = 0;
            }
            if (*(unsigned long long *)(fl + 0x10) & 0x10000ULL) {
                if (*(unsigned char **)(sub + 0x4C)) {
                    (*(unsigned char **)(sub + 0x4C))[0xC9] = 1;
                }
                *(unsigned char **)(sub + 0x4C) = 0;
                Mtx44_GetTranslation_RowMajor(&t3, KartDriver_GetKartRootMtx(*(void **)(sub + 0x9C)));
                Vec3_Subtract_DestFirst(sub + 0x34, &self->position, &t3);
                GetSpawnPosition(sub + 0x40, 0.0f, 1.0f, 1.0f);
                Vec2_RotateY(sub + 0x40, sub + 0x40, BuildOrientationFromYaw(3.141592f + self->rotation.y));
                self->step = 2;
                self->subStep = 0;
                return;
            }
        }
        if (FinalLapCoinJump_CheckActiveForObject(*(void **)(sub + 0x9C))) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (*(unsigned char **)(sub + 0x4C)) {
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotX(m, m, -1.570796f);
            Matrix4_PreMultiplyTranslation(m, m, 0.0f, 0.0f, 1.0f);
            Mtx44_Scale_Uniform(m, m, 1.8f * self->scale);
            Matrix4_PreMultiplyRotZ(m, m, self->rotation.z);
            Matrix4_PreMultiplyRotX(m, m, self->rotation.x);
            Matrix4_PreMultiplyRotY(m, m, self->rotation.y);
            p = self->position;
            Mtx44_Translate(m, m, &p);
            if (self->sprite.animated != 0) {
                Effect_BindRes5Aor5B_AnimSpeed(*(void **)(sub + 0x4C), m, *(float *)(sub + 0x18));
            } else {
                Effect_BindRes5Aor5B_AnimSpeed(*(void **)(sub + 0x4C), m, 0.0f);
            }
        }
        break;
    case 2:
        self->sprite.animated = 1;
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        *(float *)(sub + 0x44) += -0.1f;
        Vec3_Add_DestFirst(sub + 0x34, sub + 0x34, sub + 0x40);
        Mtx44_GetTranslation_RowMajor(&t4, KartDriver_GetKartRootMtx(*(void **)(sub + 0x9C)));
        Vec3_Add_DestFirst(&self->position, &t4, sub + 0x34);
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.17453289f);
        break;
    }
}
