/*
 * 0x8014219C..0x8014388C: clCSPartsPlatform, the podium of the result
 * screen: a camera fly-in over a stage model with up to six posed
 * character models (PoseChar). clCSPartsPlatform uses the canonical CSParts
 * base; the compiler emits its vtable (__vt__17clCSPartsPlatform), base list
 * and RTTI. Two shared prop models (g_podiumTrophy, g_podiumFlower) are
 * reference-counted across the PoseChars and have their matrices copied
 * from character joints each frame.
 * Built with -inline deferred, so the functions stand in reverse text order:
 * the RTTI names are made when the first member function is read, before the
 * file names the constructor and Spawn pool when they are generated.
 */
#include "game/DegToRad.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/str_fns.h"
#include "game/DemoKartScene.h"
#include "game/LObjList.h"
#include "game/GameIds.h"
#include "game/miyazakishare/DListUtil.h"

#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"

#include "game/clNormal3D.h"

#include "game/types/clCamera.h"

#include "sysdolphin/baselib/jobj.h"
#include "game/LUT_Trig.h"
#include <dolphin/mtx.h>
#include "game/JObjInline.h"
#include "game/CSParts.h"
#include "game/types/clCSPartsPlatform.h"
#include "game/types/Vec3c.h"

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
clNormal3D *g_podiumTrophy;
clNormal3D *g_podiumFlower;
HSD_JObj *g_podiumTrophyJoint;
HSD_JObj *g_podiumFlowerJoint;
int g_podiumPropRefs;

}

static void JObjCopyMtx(HSD_JObj *jobj, MtxPtr mtx) {
    HSD_JObjCopyMtx(jobj, mtx);
    jobj->flags |= JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARNT | JOBJ_MTX_INDEPEND_SRT;
    HSD_JObjSetMtxDirty(jobj);
}

/* Inverse of the accumulated joint scale, so a prop keeps its own size. */
static void InvWorldScale(HSD_JObj *jobj, Mtx m) {
    if (jobj) {
        float sx, sy, sz;
        sx = sy = sz = 1.0f;
        do {
            sx *= HSD_JObjGetScaleX(jobj);
            sy *= HSD_JObjGetScaleY(jobj);
            sz *= HSD_JObjGetScaleZ(jobj);
            jobj = HSD_JObjGetParent(jobj);
        } while (jobj);
        PSMTXIdentity(m);
        PSMTXScale(m, 1.0f / sx, 1.0f / sy, 1.0f / sz);
    }
}

/* .rodata 0x803608D0..0x80360C70 (TU-owned). The PoseChar ctor addresses the
 * scale table (+0x164), the joint-name format table (+0x2B4) and the two
 * prop file names (+0x384/+0x394) from the section start, so they are
 * statics. */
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
static void PodiumProps_Acquire(void) {
    if (g_podiumPropRefs == 0) {
        g_podiumTrophy = 0;
        g_podiumFlower = 0;
        g_podiumTrophyJoint = 0;
        g_podiumFlowerJoint = 0;
        g_podiumTrophy = new clNormal3D("trpy_hanyou.dat", 0);
        g_podiumFlower = new clNormal3D("flower.dat", 0);
        if (g_podiumTrophy) {
            g_podiumTrophyJoint = g_podiumTrophy->GetRootJObj();
        }
        if (g_podiumFlower) {
            g_podiumFlowerJoint = g_podiumFlower->GetRootJObj();
        }
    }
    ++g_podiumPropRefs;
}

/* Drops one user of the trophy and flower models; the last one frees them. */
static void PodiumProps_Release(void) {
    if (g_podiumPropRefs > 0) {
        if (--g_podiumPropRefs == 0) {
            if (g_podiumTrophy) {
                delete g_podiumTrophy;
            }
            if (g_podiumFlower) {
                delete g_podiumFlower;
            }
            g_podiumTrophy = 0;
            g_podiumFlower = 0;
            g_podiumTrophyJoint = 0;
            g_podiumFlowerJoint = 0;
        }
    }
}

struct PoseChar {
    int kind;
    int place; /* podium place: 0, 1, 2 = 1st, 2nd, 3rd; -1 = off the podium */
    Vec pos;
    Vec rot;
    clNormal3D *model;
    HSD_JObj *pose; /* the place's pose joint (chara_<name>_<n>st_joint); not read */
    HSD_JObj *leftHand;
    HSD_JObj *rightHand;
    float frame;

    PoseChar(int kind, int place, const Vec *pos, const Vec *rot, float *scale);
    ~PoseChar() {
        if (model) {
            delete model;
        }
        PodiumProps_Release();
    }
    void DrawScaled();
    void FindJoints(const char *name, int prop);
    void HideJoint(const char *name);
    void Draw();
};

void clCSPartsPlatform::Start() {
    started = 1;
}

inline void PoseChar::FindJoints(const char *name, int prop) {
    pose = model->ResolveJointByName(name);
    leftHand = model->ResolveJointByName(sPoseJointFmt[prop]);
    rightHand = model->ResolveJointByName(sPoseJointFmt[prop + 1]);
}

inline void PoseChar::HideJoint(const char *name) {
    HSD_JObjSetFlagsAll(model->ResolveJointByName(name), JOBJ_HIDDEN);
}

/* Loads the character's podium model at its own scale times *scale and
 * keeps the pose for the place (pose joint and hand joints), hiding the
 * other three. Place 1 (2nd) takes the "3st" pose and place 2 (3rd) the
 * "2st" one; anything else the "other" pose. Nothing is loaded for a kind
 * out of range. In the *_set.dat models the two poses are mirror images:
 * "2st" raises the right hand, "3st" the left (bind pose, every character
 * with both). With this pairing Draw puts the flower in the lowered hand of
 * 2nd and 3rd place; paired by name it would be in the raised one. On
 * screen (the PC port) that looks intended: both raise the hand on the
 * winner's side and hold the flower on the outer side. */
PoseChar::PoseChar(int kind, int place, const Vec *pos, const Vec *rot, float *scale) {
    char nameA[32];
    char nameB[32];
    char nameC[32];
    char nameD[32];

    PodiumProps_Acquire();
    this->kind = kind;
    this->place = place;
    this->pos = *pos;
    this->rot = *rot;
    model = 0;
    pose = 0;
    leftHand = 0;
    rightHand = 0;
    frame = 0.0f;
    if (this->kind < 0 || this->kind >= CHARA_COUNT) {
        return;
    }
    float s = *scale * sPoseScale[this->kind];
    model = new clNormal3D(g_podiumSetModelFiles[this->kind], 0);
    model->SetJObjScaleXYZ(s, s, s);
    model->SetAnimLoop();
    sprintf(nameA, sPoseJointFmt[0], g_podiumCharacterNames[kind]);
    sprintf(nameB, sPoseJointFmt[2], g_podiumCharacterNames[kind]);
    sprintf(nameC, sPoseJointFmt[1], g_podiumCharacterNames[kind]);
    sprintf(nameD, sPoseJointFmt[3], g_podiumCharacterNames[kind]);
    if (this->place == 0) {
        FindJoints(nameA, 4);
        HideJoint(nameB);
        HideJoint(nameC);
        HideJoint(nameD);
    } else if (this->place == 1) {
        FindJoints(nameB, 8);
        HideJoint(nameA);
        HideJoint(nameC);
        HideJoint(nameD);
    } else if (this->place == 2) {
        FindJoints(nameC, 6);
        HideJoint(nameA);
        HideJoint(nameB);
        HideJoint(nameD);
    } else {
        FindJoints(nameD, 10);
        HideJoint(nameA);
        HideJoint(nameB);
        HideJoint(nameC);
    }
}

/* Draws the posed character (Mametchi scaled) and its props: the trophy in
 * the winner's right hand (smaller for Toad), a flower in the right hand
 * of 2nd place and in the left hand of 1st and 3rd. */
void PoseChar::Draw() {

    if (kind < 0 || kind >= CHARA_COUNT) {
        return;
    }
    if (kind == CHARA_MAMETCH) {
        DrawScaled();
        return;
    }
    model->RenderJObjTree(7);
    if (place == 0 && g_podiumTrophyJoint && rightHand) {
        Mtx m;
        PSMTXCopy(HSD_JObjGetMtxPtr(rightHand), m);
        if (kind == CHARA_TOAD) {
            Mtx s;
            PSMTXIdentity(s);
            PSMTXScale(s, 0.7f, 0.7f, 0.7f);
            PSMTXConcat(m, s, m);
        }
        JObjCopyMtx(g_podiumTrophyJoint, m);
        g_podiumTrophy->RenderJObjTree(7);
    }
    if (place == 1 && g_podiumFlowerJoint && rightHand) {
        JObjCopyMtx(g_podiumFlowerJoint, HSD_JObjGetMtxPtr(rightHand));
        g_podiumFlower->RenderJObjTree(7);
    }
    if ((place == 0 || place == 2) && g_podiumFlowerJoint && leftHand) {
        JObjCopyMtx(g_podiumFlowerJoint, HSD_JObjGetMtxPtr(leftHand));
        g_podiumFlower->RenderJObjTree(7);
    }
}

static inline void ShrinkHand(HSD_JObj *&hand, Mtx &m) {
    InvWorldScale(hand, m);
    for (int i = 0; i < 3; i++) {
        m[i][i] *= 0.7f;
    }
    PSMTXConcat(HSD_JObjGetMtxPtr(hand), m, m);
}

/* Draw for Mametchi: like Draw, but the trophy (first place) and the
 * flowers are drawn at 0.7 of their size with the world scale of the prop
 * joints taken out. */
void PoseChar::DrawScaled() {
    Mtx a;
    Mtx b;

    model->RenderJObjTree(7);
    if ((place == 0 || place == 1) && rightHand) {
        ShrinkHand(rightHand, a);
    }
    if ((place == 0 || place == 2) && leftHand) {
        ShrinkHand(leftHand, b);
    }
    if (place == 0 && g_podiumTrophyJoint && rightHand) {
        JObjCopyMtx(g_podiumTrophyJoint, a);
        g_podiumTrophy->RenderJObjTree(7);
    }
    if (place == 1 && g_podiumFlowerJoint && rightHand) {
        JObjCopyMtx(g_podiumFlowerJoint, a);
        g_podiumFlower->RenderJObjTree(7);
    }
    if ((place == 0 || place == 2) && g_podiumFlowerJoint && leftHand) {
        JObjCopyMtx(g_podiumFlowerJoint, b);
        g_podiumFlower->RenderJObjTree(7);
    }
}

clCSPartsPlatform::clCSPartsPlatform(unsigned char setCam) {
    started = 0;
    timer = 0;
    state = CAM_WAIT;
    stage = 0;
    cam = 0;
    lights = 0;
    for (int i = 0; i < 6; i++) {
        chars[i] = 0;
    }
    stage = new clNormal3D("ceremony.dat", 0);
    stage->ClearJObjFlagsAll(JOBJ_HIDDEN);
    stage->SetFlags(RENDER_XLU, 0);
    stage->SetAnimLoop();
    cam = new clCamera("ceremony.dat");
    lights = new LObjList("ceremony.dat", 1);
    if (setCam == 1) {
        Vec v;
        v = g_podiumCamEyeAt[0];
        cam->SetEyePosition(&v);
        v = g_podiumCamEyeAt[1];
        cam->SetInterest(&v);
    }
}

clCSPartsPlatform::~clCSPartsPlatform() {
    delete stage;
    delete cam;
    delete lights;
    for (int i = 0; i < 6; i++) {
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
    Vec pos;
    Vec rot;
    int place;

    if (slot < 0 || slot >= 6) {
        return 0;
    }
    if (kind < 0 || kind >= CHARA_COUNT) {
        return 0;
    }
    if (chars[slot]) {
        return 0;
    }
    float scale = 1.0f;
    if (slot < 3) {
        place = slot;
    } else {
        place = -1;
    }
    HSD_JObj *joint = stage->ResolveJointByName(g_ceremonyJointNames[slot]);
    HSD_JObjGetTranslation(joint, &pos);
    joint = stage->ResolveJointByName(g_ceremonyJointNames[slot]);
    SetVec(&rot, 0.0f, 0.0f, 0.0f);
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
        rot.y = HSD_JObjGetRotationY(joint) - MTXDegToRad(180.0f);
    }
    chars[slot] = new PoseChar(kind, place, &pos, &rot, &scale);
    return 1;
}

static inline void EyeOnArc(Vec &p0, Vec &p1, Vec &p2, Vec &eye, float t) {
    p0 = g_podiumCamEyeAt[0];
    p1 = g_podiumCamEyeAt[2];
    p2 = g_podiumCamEyeAt[4];
    Curve_SinArcPoint(&p0, &p1, &p2, &eye, t);
}

/* Animates the stage and the characters: the winner's pose plays to frame
 * 180 and then loops 120-179, the others loop their first 30 frames (60
 * for Waluigi and Mametchi). Once started, the camera waits, swings its
 * eye over the arc and holds (see CamPhase). */
void clCSPartsPlatform::Update() {
    PoseChar *c;

    stage->Exec();
    for (int i = 0; i < 6; i++) {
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
            } else if (c->frame >= 30.0f) {
                c->frame = 0.0f;
            }
            c->model->SetJObjPositionVec(&c->pos);
            c->model->SetRotationQuat(c->rot.x, c->rot.y, c->rot.z);
            c->model->SetAnimFrame(c->frame);
            c->model->Exec();
        }
    }
    if (started) {
        Vec p0;
        Vec p1;
        Vec p2;
        Vec eye;
        Vec viewport;
        float t;
        cam->GetEyePosition(&eye);
        cam->GetInterest(&viewport);
        switch (state) {
        case CAM_WAIT:
            if (timer >= g_podiumCamPhaseFrames[CAM_WAIT]) {
                timer = 0;
                state = CAM_SWEEP;
            }
            break;
        case CAM_SWEEP: {
            t = 0.5f * LUTTrig_CosDeg(180.0f * (1.0f - (float)timer / (float)g_podiumCamPhaseFrames[CAM_SWEEP])) +
                0.5f;
            EyeOnArc(p0, p1, p2, eye, t);
            if (timer >= g_podiumCamPhaseFrames[CAM_SWEEP]) {
                timer = 0;
                state = CAM_HOLD;
            }
            break;
        }
        case CAM_WAIT_B:
            if (timer >= g_podiumCamPhaseFrames[CAM_WAIT_B]) {
                timer = 0;
                state = CAM_ARC_B;
            }
            break;
        case CAM_ARC_B: {
            t = 0.5f * ((float)timer / (float)g_podiumCamPhaseFrames[CAM_ARC_B]) + 0.5f;
            EyeOnArc(p0, p1, p2, eye, t);
            if (timer >= g_podiumCamPhaseFrames[CAM_ARC_B]) {
                timer = 0;
                state = CAM_HOLD;
            }
            break;
        }
        case CAM_HOLD:
            if (timer >= g_podiumCamPhaseFrames[CAM_HOLD]) {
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

/* Draws the podium's back half, then the characters, then its front half
 * over them. */
void clCSPartsPlatform::Render() {

    if (cam->Ready()) {
        lights->ApplyForCObj();
        cam->DebugFlush();
        HSD_JObj *root = stage->GetRootJObj();
        HSD_JObj *front = !root ? 0 : root->child;
        HSD_JObj *back = !front ? 0 : front->next;
        stage->RenderJObjTree(1);
        stage->RenderJObjEx(back, 6);
        for (int i = 5; i >= 0; i--) {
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
