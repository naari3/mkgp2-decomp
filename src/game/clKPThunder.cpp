/* clKPThunder: deferred emission puts Draw, Update, destructor, constructor
 * in target order. RTTI, base list and vtable are compiler-emitted. */
#include "game/types/clKPThunder.h"
extern "C" {
extern const float lbl_806D8CD4;
void DebugPrintf(const char *, ...);
void MObjDefaultClass_Override();
void MObjDefaultClass_Restore();
void Object_SetJObjScaleXYZ(clNormal3D *, float, float, float);
HSD_JObj *ResolveJointByName(clNormal3D *, const char *);
}

static inline HSD_JObj *GetChild(HSD_JObj *j) {
    if (j == 0) return 0;
    return j->child;
}

clKPThunder::clKPThunder(HSD_JObj *at) {
    DebugPrintf(" CreateMapEffect : clKPThunder\n");
    modelA = 0;
    modelB = 0;
    sparks[0].active = 0;
    sparks[1].active = 0;
    sparks[2].active = 0;
    sparks[3].active = 0;
    sparks[4].active = 0;
    joints[0] = 0;
    joints[1] = 0;
    joints[2] = 0;
    joints[3] = 0;
    cooldown = 0;
    randomIndex = 0;
    root = at;
    count = 0;
    for (HSD_JObj *j = GetChild(root); j; j = j->next) {
        count++;
    }
    MObjDefaultClass_Override();
    modelB = new clNormal3D("skythunder.dat", 0);
    MObjDefaultClass_Restore();
    modelA = new clNormal3D("KP_sky_kasan.dat", 1);
    if (modelB) {
        Object_SetJObjScaleXYZ(modelB, lbl_806D8CD4, lbl_806D8CD4, lbl_806D8CD4);
        joints[0] = ResolveJointByName(modelB, "ef_sky_thunder_thunder1_joint");
        joints[1] = ResolveJointByName(modelB, "ef_sky_thunder_thunder2_joint");
        joints[2] = ResolveJointByName(modelB, "ef_sky_thunder_thunder3_joint");
        joints[3] = ResolveJointByName(modelB, "ef_sky_thunder_thunder4_joint");
    }
}

clKPThunder::~clKPThunder() {
    if (modelA) delete modelA;
    if (modelB) delete modelB;
    DebugPrintf(" DeleteMapEffect : clKPThunder\n");
}

extern const float g_randTable64[64];
extern const float lbl_806D8CD0;

void clKPThunder::Update() {
    int i;
    int j;
    int v;
    unsigned char found;
    CourseSpark *s;
    if (this->modelB == 0) return;
    for (i = 0; i < 5; i++) {
        s = &this->sparks[i];
        if (s->active) {
            if (++s->timer > 0x50) s->active = 0;
        } else if (this->cooldown == 0) {
            v = (int)((float)this->count * g_randTable64[this->randomIndex]);
            found = 0;
            for (j = 0; j < 5; j++) {
                if (this->sparks[j].active && this->sparks[j].index == v) found = 1;
            }
            if (!found) {
                s->active = 1;
                s->timer = 0;
                s->index = v;
                this->cooldown = 5;
                this->cooldown = (int)(lbl_806D8CD0 * g_randTable64[this->randomIndex]);
            }
        }
    }
    this->randomIndex++;
    if (this->randomIndex >= 0x40) this->randomIndex = 0;
    if (this->cooldown > 0) this->cooldown--;
}

extern "C" {
extern char lbl_806D8C98[7], lbl_806D8CA0[5];
void __assert(char *, int, char *);
unsigned char Cull_SphereVisible(float *, float);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void SetJObjDObjsFlag(HSD_JObj *, unsigned int);
void Object_SetJObjPositionX(clNormal3D *, float);
void Object_SetJObjPositionY(clNormal3D *, float);
void Object_SetJObjField40(clNormal3D *, float);
void Object_SetJObjRotationX(clNormal3D *, float);
void Object_SetJObjRotationY(clNormal3D *, float);
void Object_SetJObjRotationZ(clNormal3D *, float);
void Object_RenderJObjTree(clNormal3D *, int);
void Object_SetColorAlphaOnly(clNormal3D *, float, int);
}
static inline HSD_JObj *Child(HSD_JObj *j) {
    if (j == 0) {
        return 0;
    }
    return j->child;
}
static inline HSD_JObj *Next(HSD_JObj *j) {
    if (j == 0) {
        return 0;
    }
    return j->next;
}
static inline void Check(HSD_JObj *j, int line) {
    if (!j) __assert(lbl_806D8C98, line, lbl_806D8CA0);
}
#define Clamp01(value) ((value) < 0.0f ? 0.0f : ((value) > 1.0f ? 1.0f : (value)))
static inline void ApplyTransform(clKPThunder *s, HSD_JObj *j) {
    Check(j, 0x3F1);
    Object_SetJObjPositionX(s->modelB, j->translate.x);
    Check(j, 0x3FD);
    Object_SetJObjPositionY(s->modelB, j->translate.y);
    Check(j, 0x409);
    Object_SetJObjField40(s->modelB, j->translate.z);
    Check(j, 0x2EC);
    Object_SetJObjRotationX(s->modelB, j->rotate.x);
    Check(j, 0x2FA);
    Object_SetJObjRotationY(s->modelB, j->rotate.y);
    Check(j, 0x308);
    Object_SetJObjRotationZ(s->modelB, j->rotate.z);
    Check(j, 0x3F1);
    Object_SetJObjPositionX(s->modelA, j->translate.x);
    Check(j, 0x3FD);
    Object_SetJObjPositionY(s->modelA, j->translate.y);
    Check(j, 0x409);
    Object_SetJObjField40(s->modelA, j->translate.z);
    Check(j, 0x2EC);
    Object_SetJObjRotationX(s->modelA, j->rotate.x);
    Check(j, 0x2FA);
    Object_SetJObjRotationY(s->modelA, j->rotate.y);
    Check(j, 0x308);
    Object_SetJObjRotationZ(s->modelA, j->rotate.z);
}
static inline void SetAlpha(clNormal3D *m, unsigned char alpha) {
    Object_SetColorAlphaOnly(m, (float)alpha / 255.0f, 0);
}
void clKPThunder::Draw() {
    if (this->modelB == 0 || this->modelA == 0) return;
    for (int i=0; i<5; i++) {
        CourseSpark *spark = &this->sparks[i];
        if (spark->active) {
            HSD_JObj *j = Child(this->root);
            for (int n=0; n<spark->index; n++) j=Next(j);
            Check(j, 0x3E4);
            float pos[3];
            pos[0]=j->translate.x; pos[1]=j->translate.y; pos[2]=j->translate.z;
            if (Cull_SphereVisible(pos, 2200.0f)) {
                for (int k=0; k<4; k++) HSD_JObjSetFlags(this->joints[k], 0x10);
                int alphaA, alphaB;
                HSD_JObj *a, *b;
                switch (spark->index & 3) {
                case 0: a=this->joints[0]; b=this->joints[1]; break;
                case 1: a=this->joints[2]; b=this->joints[3]; break;
                case 2: a=this->joints[0]; b=this->joints[2]; break;
                case 3: a=this->joints[3]; b=this->joints[1]; break;
                default: a=0; b=0; break;
                }
                alphaA=(int)(255.0f - 255.0f * Clamp01((float)(spark->timer-5)/60.0f));
                alphaB=(int)(255.0f - 255.0f * Clamp01((float)(spark->timer-10)/60.0f));
                if ((unsigned char)alphaA) {
                    SetJObjDObjsFlag(a, alphaA);
                    HSD_JObjClearFlags(a, 0x10);
                }
                if ((unsigned char)alphaB && spark->timer>5) {
                    SetJObjDObjsFlag(b, alphaB);
                    HSD_JObjClearFlags(b, 0x10);
                }
                if (j) ApplyTransform(this,j);
                Object_RenderJObjTree(this->modelB,7);
                int alpha = (unsigned char)alphaA > (unsigned char)alphaB ? alphaA : alphaB;
                float opacity = (float)(unsigned char)alpha / 255.0f;
                Object_SetColorAlphaOnly(this->modelA, opacity, 0);
                Object_RenderJObjTree(this->modelA,7);
            }
        }
    }
}
