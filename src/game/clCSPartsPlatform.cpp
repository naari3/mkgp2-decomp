/*
 * 0x8014219C..0x8014388C: clCSPartsPlatform, the podium of the result
 * screen. A camera fly-in over a stage
 * model with up to six posed character models (PoseChar). Vtable
 * clCSPartsPlatform uses the canonical CSParts base. The compiler emits its
 * vtable (__vt__17clCSPartsPlatform), base list and RTTI. Two shared
 * prop models (g_podiumPropA/g_podiumPropB) are reference-counted across PoseChars and
 * have their matrices copied from character joints each frame.
 * Built with -inline deferred, so the functions stand in reverse text order:
 * the RTTI names are made when the first member function is read, before the
 * file names the constructor and Spawn pool when they are generated.
 */
#include "game/types/str_fns.h"
#include "game/DemoKartScene.h"
#include "game/LObjList.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/miyazakishare/DListUtil.h"

#include "game/types/MtxTypes.h"

#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

#include "game/types/clCamera.h"

#include "game/types/LObjList.h"

extern "C" {
const char *g_ceremonyJointNames[6] = {
    "ceremony_take2_1_joint",
    "ceremony_take2_2_joint",
    "ceremony_take2_3_joint",
    "ceremony_take2_4_joint",
    "ceremony_take2_5_joint",
    "ceremony_take2_6_joint",
};
const char *g_podiumSetModelFiles[13] = {
    "mario_set.dat",
    "luigi_set.dat",
    "wario_set.dat",
    "peach_set.dat",
    "koopa_set.dat",
    "kinopio_set.dat",
    "donkey_set.dat",
    "yoshi_set.dat",
    "pacman_set.dat",
    "mspacman_set.dat",
    "monster_set.dat",
    "waluigi_set.dat",
    "mametch_set.dat",
};
clNormal3D *g_podiumPropA;
clNormal3D *g_podiumPropB;
HSD_JObj *g_podiumPropJointA;
HSD_JObj *g_podiumPropJointB;
int g_podiumPropRefs;

#include "sysdolphin/baselib/jobj.h"
#include "game/clNormal3D.h"
#include "game/LUT_Trig.h"
#include "game/types/mtx_fns.h"
}

#include "game/JObjInline.h"

static inline void JObjSetMtxDirty(HSD_JObj *jobj) {
    if (jobj && !HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void JObjCopyMtx(HSD_JObj *jobj, MtxPtr mtx) {
    if (!jobj) {
        __assert("jobj.h", 0x495, "jobj");
    }
    if (!mtx) {
        __assert("jobj.h", 0x496, "mtx");
    }
    PSMTXCopy(mtx, jobj->mtx);
    jobj->flags |= 0x03800000;
    JObjSetMtxDirty(jobj);
}

static inline float JObjGetScaleX(HSD_JObj *jobj) {
    if (!jobj) {
        __assert("jobj.h", 0x383, "jobj");
    }
    return jobj->scale.x;
}

static inline float JObjGetScaleY(HSD_JObj *jobj) {
    if (!jobj) {
        __assert("jobj.h", 0x38F, "jobj");
    }
    return jobj->scale.y;
}

static inline float JObjGetScaleZ(HSD_JObj *jobj) {
    if (!jobj) {
        __assert("jobj.h", 0x39B, "jobj");
    }
    return jobj->scale.z;
}

static inline HSD_JObj *JObjGetParent(HSD_JObj *jobj) {
    return !jobj ? 0 : jobj->parent;
}

static inline float JObjGetRotationY(HSD_JObj *jobj) {
    if (!jobj) {
        __assert("jobj.h", 0x2FA, "jobj");
    }
    return jobj->rotate.y;
}

/* Inverse of the accumulated joint scale, so a prop keeps its own size. */
static inline void InvWorldScale(HSD_JObj *jobj, Mtx m) {
    if (jobj) {
        float sx, sy, sz;
        sx = sy = sz = 1.0f;
        do {
            sx *= JObjGetScaleX(jobj);
            sy *= JObjGetScaleY(jobj);
            sz *= JObjGetScaleZ(jobj);
            jobj = JObjGetParent(jobj);
        } while (jobj);
        PSMTXIdentity(m);
        PSMTXScale(m, 1.0f / sx, 1.0f / sy, 1.0f / sz);
    }
}

#include "game/types/FxData.h"

#include "game/CSParts.h"

/* .rodata 0x803608D0..0x80360C70 (TU-owned). The PoseChar ctor addresses the
 * scale table (+0x164), the joint-name format table (+0x2B4) and the two
 * prop file names (+0x384/+0x394) from the section start, so they are statics. */
static const float sPoseScale[13] = {
    0.9f, 0.9f, 0.9f, 0.9f, 1.0f, 1.0f, 1.0f, 0.9f, 0.9f, 0.9f, 1.0f, 0.87f, 1.0f,
};
static const char *const sPoseJointFmt[12] = {
    "chara_%s_1st_joint", "chara_%s_2st_joint", "chara_%s_3st_joint", "chara_%s_other_joint",
    "chara_1st_l_hand_joint", "chara_1st_r_hand_joint", "chara_2st_l_hand_joint", "chara_2st_r_hand_joint",
    "chara_3st_l_hand_joint", "chara_3st_r_hand_joint", "chara_other_l_hand_joint", "chara_other_r_hand_joint",
};
extern "C" {
/* Defined after the pose joint formats: its one long name, "mspacman",
 * follows their strings in .rodata (the short names go to .sdata2). */
const char *g_podiumCharacterNames[CHARA_COUNT] = {
    "mario",
    "luigi",
    "wario",
    "peach",
    "koopa",
    "kinopio",
    "donkey",
    "yoshi",
    "pacman",
    "mspacman",
    "monster",
    "waluigi",
    "mametch",
};
extern const Vec g_podiumCamEyeAt[6] = {
    {0.0f, 20.0f, 36.5f},
    {0.0f, 13.0f, -28.0f},
    {-0.0f, 4.197254f, 43.202705f},
    {0.0f, 13.0f, -28.0f},
    {0.0f, 3.0f, 64.57f},
    {0.0f, 13.0f, -28.0f},
};
extern const int g_podiumCamPhaseFrames[5] = {40, 140, 0, 40, 10};
}

/* The trophy and flower props are shared by every posed character. */
static inline void PodiumProps_Acquire(void) {
    if (g_podiumPropRefs == 0) {
        g_podiumPropA = 0;
        g_podiumPropB = 0;
        g_podiumPropJointA = 0;
        g_podiumPropJointB = 0;
        g_podiumPropA = new clNormal3D("trpy_hanyou.dat", 0);
        g_podiumPropB = new clNormal3D("flower.dat", 0);
        if (g_podiumPropA) {
            g_podiumPropJointA = g_podiumPropA->GetRootJObj();
        }
        if (g_podiumPropB) {
            g_podiumPropJointB = g_podiumPropB->GetRootJObj();
        }
    }
    ++g_podiumPropRefs;
}

static inline void PodiumProps_Release(void) {
    if (g_podiumPropRefs > 0) {
        if (--g_podiumPropRefs == 0) {
            if (g_podiumPropA) {
                delete g_podiumPropA;
            }
            if (g_podiumPropB) {
                delete g_podiumPropB;
            }
            g_podiumPropA = 0;
            g_podiumPropB = 0;
            g_podiumPropJointA = 0;
            g_podiumPropJointB = 0;
        }
    }
}

struct PoseChar {
    int kind;
    int place; /* podium place: 0, 1, 2 = 1st, 2nd, 3rd; -1 = off the podium */
    Vec pos;
    Vec rot;
    clNormal3D *model;
    HSD_JObj *head;
    HSD_JObj *propJointB;
    HSD_JObj *propJointA;
    float frame;

    PoseChar(int kind, int place, const Vec *pos, const Vec *rot, float *scale);
    ~PoseChar() {
        if (model) {
            delete model;
        }
        PodiumProps_Release();
    }
    void DrawScaled();
    void Draw();
};

#include "game/types/clCSPartsPlatform.h"

void clCSPartsPlatform::Start() {
    started = 1;
}

/* Loads the character's podium model at its own scale times *scale and
 * keeps the pose for the place (head joint and hand joints), hiding the
 * other three. Place 1 (2nd) takes the "3st" pose and place 2 (3rd) the
 * "2st" one; anything else the "other" pose. Nothing is loaded for a kind
 * out of range. */
PoseChar::PoseChar(int kind, int place, const Vec *pos, const Vec *rot, float *scale) {
    char nameA[32];
    char nameB[32];
    char nameC[32];
    char nameD[32];
    float s;

    PodiumProps_Acquire();
    this->kind = kind;
    this->place = place;
    this->pos.x = pos->x;
    this->pos.y = pos->y;
    this->pos.z = pos->z;
    this->rot.x = rot->x;
    this->rot.y = rot->y;
    this->rot.z = rot->z;
    model = 0;
    head = 0;
    propJointB = 0;
    propJointA = 0;
    frame = 0.0f;
    if (this->kind < 0 || this->kind >= CHARA_COUNT) {
        return;
    }
    s = *scale * sPoseScale[this->kind];
    model = new clNormal3D(g_podiumSetModelFiles[this->kind], 0);
    model->SetJObjScaleXYZ(s, s, s);
    model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    sprintf(nameA, sPoseJointFmt[0], g_podiumCharacterNames[kind]);
    sprintf(nameB, sPoseJointFmt[2], g_podiumCharacterNames[kind]);
    sprintf(nameC, sPoseJointFmt[1], g_podiumCharacterNames[kind]);
    sprintf(nameD, sPoseJointFmt[3], g_podiumCharacterNames[kind]);
    if (this->place == 0) {
        head = model->ResolveJointByName(nameA);
        propJointB = model->ResolveJointByName(sPoseJointFmt[4]);
        propJointA = model->ResolveJointByName(sPoseJointFmt[5]);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameB), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameC), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameD), JOBJ_HIDDEN);
    } else if (this->place == 1) {
        head = model->ResolveJointByName(nameB);
        propJointB = model->ResolveJointByName(sPoseJointFmt[8]);
        propJointA = model->ResolveJointByName(sPoseJointFmt[9]);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameA), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameC), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameD), JOBJ_HIDDEN);
    } else if (this->place == 2) {
        head = model->ResolveJointByName(nameC);
        propJointB = model->ResolveJointByName(sPoseJointFmt[6]);
        propJointA = model->ResolveJointByName(sPoseJointFmt[7]);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameA), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameB), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameD), JOBJ_HIDDEN);
    } else {
        head = model->ResolveJointByName(nameD);
        propJointB = model->ResolveJointByName(sPoseJointFmt[10]);
        propJointA = model->ResolveJointByName(sPoseJointFmt[11]);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameA), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameB), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(model->ResolveJointByName(nameC), JOBJ_HIDDEN);
    }
}

void PoseChar::Draw() {
    Mtx m;
    Mtx s;

    if (kind < 0 || kind >= CHARA_COUNT) {
        return;
    }
    if (kind == CHARA_MAMETCH) {
        DrawScaled();
        return;
    }
    model->RenderJObjTree(7);
    if (place == 0 && g_podiumPropJointA && propJointA) {
        PSMTXCopy(HSD_JObjGetMtxPtr(propJointA), m);
        if (kind == CHARA_TOAD) {
            PSMTXIdentity(s);
            PSMTXScale(s, 0.7f, 0.7f, 0.7f);
            PSMTXConcat(m, s, m);
        }
        JObjCopyMtx(g_podiumPropJointA, m);
        g_podiumPropA->RenderJObjTree(7);
    }
    if (place == 1 && g_podiumPropJointB && propJointA) {
        JObjCopyMtx(g_podiumPropJointB, HSD_JObjGetMtxPtr(propJointA));
        g_podiumPropB->RenderJObjTree(7);
    }
    if ((place == 0 || place == 2) && g_podiumPropJointB && propJointB) {
        JObjCopyMtx(g_podiumPropJointB, HSD_JObjGetMtxPtr(propJointB));
        g_podiumPropB->RenderJObjTree(7);
    }
}

/* Draw for Mametchi: like Draw, but the trophy (first place) and the
 * flowers are drawn at 0.7 of their size with the world scale of the prop
 * joints taken out. */
void PoseChar::DrawScaled() {
    Mtx a;
    Mtx b;

    model->RenderJObjTree(7);
    if ((place == 0 || place == 1) && propJointA) {
        InvWorldScale(propJointA, a);
        a[0][0] *= 0.7f;
        a[1][1] *= 0.7f;
        a[2][2] *= 0.7f;
        PSMTXConcat(HSD_JObjGetMtxPtr(propJointA), a, a);
    }
    if ((place == 0 || place == 2) && propJointB) {
        InvWorldScale(propJointB, b);
        b[0][0] *= 0.7f;
        b[1][1] *= 0.7f;
        b[2][2] *= 0.7f;
        PSMTXConcat(HSD_JObjGetMtxPtr(propJointB), b, b);
    }
    if (place == 0 && g_podiumPropJointA && propJointA) {
        JObjCopyMtx(g_podiumPropJointA, a);
        g_podiumPropA->RenderJObjTree(7);
    }
    if (place == 1 && g_podiumPropJointB && propJointA) {
        JObjCopyMtx(g_podiumPropJointB, a);
        g_podiumPropB->RenderJObjTree(7);
    }
    if ((place == 0 || place == 2) && g_podiumPropJointB && propJointB) {
        JObjCopyMtx(g_podiumPropJointB, b);
        g_podiumPropB->RenderJObjTree(7);
    }
}

clCSPartsPlatform::clCSPartsPlatform(unsigned char setCam) {
    started = 0;
    timer = 0;
    state = CAM_WAIT;
    stage = 0;
    cam = 0;
    lights = 0;
    for (int k = 0; k < 6; k++) {
        chars[k] = 0;
    }
    stage = new clNormal3D("ceremony.dat", 0);
    stage->ClearJObjFlagsAll(JOBJ_HIDDEN);
    stage->SetFlags(0x40000000, 0);
    stage->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    cam = new clCamera("ceremony.dat");
    lights = new LObjList("ceremony.dat", 1);
    if (setCam == 1) {
        Vec v;
        v.x = g_podiumCamEyeAt[0].x;
        v.y = g_podiumCamEyeAt[0].y;
        v.z = g_podiumCamEyeAt[0].z;
        cam->SetEyePosition(&v);
        v.x = g_podiumCamEyeAt[1].x;
        v.y = g_podiumCamEyeAt[1].y;
        v.z = g_podiumCamEyeAt[1].z;
        cam->SetInterest(&v);
    }
}

clCSPartsPlatform::~clCSPartsPlatform() {
    int i;

    delete stage;
    delete cam;
    delete lights;
    for (i = 0; i < 6; i++) {
        if (chars[i]) {
            delete chars[i];
        }
    }
}

/* Places character kind at ceremony joint slot (0-5); slots 0-2 are the
 * podium places (the winner a little forward, second and third at 0.9 of
 * their size), 3-5 face half a turn from their joint. 0 for a bad slot or
 * kind, or a slot already taken. */
unsigned char clCSPartsPlatform::Spawn(int slot, int kind) {
    float scale;
    Vec pos;
    Vec rot;
    int place;
    HSD_JObj *joint;

    if (slot < 0 || slot >= 6) {
        return 0;
    }
    if (kind < 0 || kind >= CHARA_COUNT) {
        return 0;
    }
    if (chars[slot]) {
        return 0;
    }
    scale = 1.0f;
    if (slot < 3) {
        place = slot;
    } else {
        place = -1;
    }
    joint = stage->ResolveJointByName(g_ceremonyJointNames[slot]);
    HSD_JObjGetTranslation(joint, &pos);
    joint = stage->ResolveJointByName(g_ceremonyJointNames[slot]);
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (place == 0) {
        pos.z += 2.0f;
    }
    if (place == 1) {
        scale = 0.9f;
    }
    if (place == 2) {
        scale = 0.9f;
    }
    if (place == -1) {
        rot.y = JObjGetRotationY(joint) - 3.1415927f;
    }
    chars[slot] = new PoseChar(kind, place, &pos, &rot, &scale);
    return 1;
}

/* Animates the stage and the characters: the winner's pose plays to frame
 * 180 and then loops 120-179, the others loop their first 30 frames (60
 * for Waluigi and Mametchi). Once started, the camera waits, swings its
 * eye over the arc and holds (see CamPhase). */
void clCSPartsPlatform::Update() {
    PoseChar *c;
    int i;
    float t;
    Vec p0;
    Vec p1;
    Vec p2;
    Vec eye;
    Vec viewport;

    stage->Exec();
    for (i = 0; i < 6; i++) {
        c = chars[i];
        if (c && c->kind >= 0 && c->kind < CHARA_COUNT) {
            c->frame += 1.0f;
            if (c->place == 0) {
                if (c->frame >= 180.0f) {
                    c->frame = 120.0f;
                }
            } else if (c->kind == CHARA_WALUIGI || c->kind == CHARA_MAMETCH) {
                if (c->frame >= 60.0f) {
                    c->frame = 0.0f;
                }
            } else {
                if (c->frame >= 30.0f) {
                    c->frame = 0.0f;
                }
            }
            c->model->SetJObjPositionVec(&c->pos);
            c->model->SetRotationQuat(c->rot.x, c->rot.y, c->rot.z);
            c->model->SetAnimFrame(c->frame);
            c->model->Exec();
        }
    }
    if (started) {
        cam->GetEyePosition(&eye);
        cam->GetInterest(&viewport);
        switch (state) {
        case CAM_WAIT:
            if (timer >= g_podiumCamPhaseFrames[0]) {
                timer = 0;
                state = CAM_SWEEP;
            }
            break;
        case CAM_SWEEP: {
            t = 0.5f * LUTTrig_CosDeg(180.0f * (1.0f - (float)timer / (float)g_podiumCamPhaseFrames[1])) +
                0.5f;
            p0 = g_podiumCamEyeAt[0];
            p1 = g_podiumCamEyeAt[2];
            p2 = g_podiumCamEyeAt[4];
            Curve_SinArcPoint(&p0, &p1, &p2, &eye, t);
            if (timer >= g_podiumCamPhaseFrames[1]) {
                timer = 0;
                state = CAM_HOLD;
            }
            break;
        }
        case CAM_WAIT_B:
            if (timer >= g_podiumCamPhaseFrames[2]) {
                timer = 0;
                state = CAM_ARC_B;
            }
            break;
        case CAM_ARC_B: {
            t = 0.5f * ((float)timer / (float)g_podiumCamPhaseFrames[3]) + 0.5f;
            p0 = g_podiumCamEyeAt[0];
            p1 = g_podiumCamEyeAt[2];
            p2 = g_podiumCamEyeAt[4];
            Curve_SinArcPoint(&p0, &p1, &p2, &eye, t);
            if (timer >= g_podiumCamPhaseFrames[3]) {
                timer = 0;
                state = CAM_HOLD;
            }
            break;
        }
        case CAM_HOLD:
            if (timer >= g_podiumCamPhaseFrames[4]) {
                timer = 0;
                state = CAM_DONE;
            }
            break;
        }
        cam->SetEyePosition(&eye);
        cam->SetInterest(&viewport);
        timer++;
    }
}

void clCSPartsPlatform::Render() {
    HSD_JObj *root;
    HSD_JObj *front;
    HSD_JObj *back;
    int i;

    if (cam->Ready()) {
        lights->ApplyForCObj();
        cam->DebugFlush();
        root = stage->GetRootJObj();
        front = !root ? 0 : root->child;
        back = !front ? 0 : front->next;
        stage->RenderJObjTree(1);
        stage->RenderJObjEx(back, 6);
        for (i = 5; i >= 0; i--) {
            if (chars[i]) {
                chars[i]->Draw();
            }
        }
        stage->RenderJObjEx(front, 6);
        cam->Render();
    }
}

bool clCSPartsPlatform::IsDone() {
    return state == CAM_DONE;
}
