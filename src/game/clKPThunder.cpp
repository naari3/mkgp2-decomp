/* clKPThunder (0x8016FE44..0x801706C8): the lightning over the volcano on
 * the Bowser cup's course (skythunder.dat, KP_sky_kasan.dat). Up to five
 * strikes run at once, each at a random child of the anchor joint for 80
 * frames, with a random pause between new ones; Draw shows two of the four
 * bolt joints at a visible strike. Deferred emission puts Draw, Update,
 * destructor and constructor in target order. */
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clKPThunder.h"
extern "C" {
#include "game/Debug.h"
#include "game/clNormal3D.h"
}

static inline HSD_JObj *GetChild(HSD_JObj *j) {
    if (j == 0) {
        return 0;
    }
    return j->child;
}

clKPThunder::clKPThunder(HSD_JObj *at) {
    DebugPrintf(" CreateMapEffect : clKPThunder\n");
    volcano = 0;
    thunder = 0;
    for (int i = 0; i < 5; i++) {
        sparks[i].active = 0;
    }
    for (int i = 0; i < 4; i++) {
        joints[i] = 0;
    }
    cooldown = 0;
    randomIndex = 0;
    root = at;
    count = 0;
    for (HSD_JObj *j = GetChild(root); j; j = j->next) {
        count++;
    }
    MObjDefaultClass_Override();
    thunder = new clNormal3D("skythunder.dat", 0);
    MObjDefaultClass_Restore();
    volcano = new clNormal3D("KP_sky_kasan.dat", 1);
    if (thunder) {
        thunder->SetJObjScaleXYZ(0.08f, 0.08f, 0.08f);
        joints[0] = thunder->ResolveJointByName("ef_sky_thunder_thunder1_joint");
        joints[1] = thunder->ResolveJointByName("ef_sky_thunder_thunder2_joint");
        joints[2] = thunder->ResolveJointByName("ef_sky_thunder_thunder3_joint");
        joints[3] = thunder->ResolveJointByName("ef_sky_thunder_thunder4_joint");
    }
}

clKPThunder::~clKPThunder() {
    if (volcano) {
        delete volcano;
    }
    if (thunder) {
        delete thunder;
    }
    DebugPrintf(" DeleteMapEffect : clKPThunder\n");
}

void clKPThunder::Update() {
    int i;
    int j;
    int v;
    unsigned char found;
    CourseSpark *s;
    if (this->thunder == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        s = &this->sparks[i];
        if (s->active) {
            if (++s->timer > 0x50) {
                s->active = 0;
            }
        } else if (this->cooldown == 0) {
            v = (int)((float)this->count * g_randTable64[this->randomIndex]);
            found = 0;
            for (j = 0; j < 5; j++) {
                if (this->sparks[j].active && this->sparks[j].index == v) {
                    found = 1;
                }
            }
            if (!found) {
                s->active = 1;
                s->timer = 0;
                s->index = v;
                this->cooldown = 5;
                this->cooldown = (int)(10.0f * g_randTable64[this->randomIndex]);
            }
        }
    }
    this->randomIndex++;
    if (this->randomIndex >= 0x40) {
        this->randomIndex = 0;
    }
    if (this->cooldown > 0) {
        this->cooldown--;
    }
}

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void __assert(char *, int, char *);
#include "game/Cull_SphereInFrustum.h"
#include "sysdolphin/baselib/jobj.h"
}
#include "game/JObjNav.h"
static inline void Check(HSD_JObj *j, int line) {
    if (!j) {
        __assert("jobj.h", line, "jobj");
    }
}
#define Clamp01(value) ((value) < 0.0f ? 0.0f : ((value) > 1.0f ? 1.0f : (value)))
static inline void ApplyTransform(clKPThunder *s, HSD_JObj *j) {
    Check(j, 0x3F1);
    s->thunder->SetJObjPositionX(j->translate.x);
    Check(j, 0x3FD);
    s->thunder->SetJObjPositionY(j->translate.y);
    Check(j, 0x409);
    s->thunder->SetJObjPositionZ(j->translate.z);
    Check(j, 0x2EC);
    s->thunder->SetJObjRotationX(j->rotate.x);
    Check(j, 0x2FA);
    s->thunder->SetJObjRotationY(j->rotate.y);
    Check(j, 0x308);
    s->thunder->SetJObjRotationZ(j->rotate.z);
    Check(j, 0x3F1);
    s->volcano->SetJObjPositionX(j->translate.x);
    Check(j, 0x3FD);
    s->volcano->SetJObjPositionY(j->translate.y);
    Check(j, 0x409);
    s->volcano->SetJObjPositionZ(j->translate.z);
    Check(j, 0x2EC);
    s->volcano->SetJObjRotationX(j->rotate.x);
    Check(j, 0x2FA);
    s->volcano->SetJObjRotationY(j->rotate.y);
    Check(j, 0x308);
    s->volcano->SetJObjRotationZ(j->rotate.z);
}
void clKPThunder::Draw() {
    if (this->thunder == 0 || this->volcano == 0) {
        return;
    }
    for (int i = 0; i < 5; i++) {
        CourseSpark *spark = &this->sparks[i];
        if (spark->active) {
            HSD_JObj *j = HSD_JObjGetChild(this->root);
            for (int n = 0; n < spark->index; n++) {
                j = HSD_JObjGetNext(j);
            }
            Check(j, 0x3E4);
            float pos[3];
            pos[0] = j->translate.x;
            pos[1] = j->translate.y;
            pos[2] = j->translate.z;
            if (Cull_SphereVisible((Vec *)pos, 2200.0f)) {
                for (int k = 0; k < 4; k++) {
                    HSD_JObjSetFlags(this->joints[k], JOBJ_HIDDEN);
                }
                unsigned char alphaA, alphaB;
                HSD_JObj *a, *b;
                switch (spark->index & 3) {
                case 0:
                    a = this->joints[0];
                    b = this->joints[1];
                    break;
                case 1:
                    a = this->joints[2];
                    b = this->joints[3];
                    break;
                case 2:
                    a = this->joints[0];
                    b = this->joints[2];
                    break;
                case 3:
                    a = this->joints[3];
                    b = this->joints[1];
                    break;
                default:
                    a = 0;
                    b = 0;
                    break;
                }
                alphaA = 255.0f - 255.0f * Clamp01((float)(spark->timer - 5) / 60.0f);
                alphaB = 255.0f - 255.0f * Clamp01((float)(spark->timer - 10) / 60.0f);
                if (alphaA) {
                    JObj_SetAdjustColorAlpha(a, alphaA);
                    HSD_JObjClearFlags(a, JOBJ_HIDDEN);
                }
                if (alphaB && spark->timer > 5) {
                    JObj_SetAdjustColorAlpha(b, alphaB);
                    HSD_JObjClearFlags(b, JOBJ_HIDDEN);
                }
                if (j) {
                    ApplyTransform(this, j);
                }
                this->thunder->RenderJObjTree(7);
                unsigned char alpha = alphaA > alphaB ? alphaA : alphaB;
                float opacity = (float)alpha / 255.0f;
                this->volcano->SetColorAlphaOnly(opacity, 0);
                this->volcano->RenderJObjTree(7);
            }
        }
    }
}
