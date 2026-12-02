/*
 * 0x8016E1C0..0x8016EACC: clKPChara, the Koopa course characters (Para-Troopas,
 * Koopa Troopas and Mecha-Koopas) standing by the track. Each one is a
 * clKPCharaData node with its placement and animation frame; the effect draws
 * them with one shared model per kind. The Koopa Troopas wake up when Koopa
 * (character 4) drives by.
 *
 * One TU (was Scene_8016E1C0.cpp, mapeffect/CoursePropCtor.cpp,
 * misc3d/fn_8016E7E4.c and misc3d/fn_8016E8E0.c). It owns .rodata
 * 0x8036D728..0x8036D91C, .data 0x80491150..0x80491200 and .sdata
 * 0x806CFA50..0x806CFA78; the compiler emits the class names, RTTI, base
 * lists and vtables.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/clKPCharaData.h"
#include "game/types/CoursePropResource.h"
#include "game/types/Vec3f.h"
#include "game/types/Vec3.h"
#include "game/types/KartDriver.h"

typedef float Mtx[3][4];

extern "C" {
unsigned char Cull_SphereVisible(Vec3f *, float);
void Object_SetField8_AndDirty(void *, float);
void clNormal3D_Exec(void *);
void Object_SetJObjPositionVec(void *, const Vec3f *);
void Object_SetJObjRotationY(void *, float);
void Object_SetJObjScaleXYZ(void *, float, float, float);
void Object_RenderJObjTree(void *, int);
void clNormal3D_SetScale(clNormal3D *, float, int, float, float, float);
void DebugPrintf(const char *, ...);
KartDriver *GetKartSlotKartVariant(int slot);
Mtx *KartDriver_GetKartRootMtx(KartDriver *k);
void Vec3_Subtract(const Vec3 *a, const Vec3 *b, Vec3 *out);
float PSVECSquareMag(const Vec3 *v);
extern int g_longRoundFlag, g_reverseRoundFlag;
extern const float lbl_806D8BA8;
extern const float lbl_806D8BAC;
extern const float lbl_806D8BB0;
extern const float lbl_806D8BB4;
extern const float lbl_806D8BB8;
extern const float lbl_806D8BBC;
extern const float lbl_806D8BC0;
extern const float lbl_806D8BC4;
extern const float lbl_806D8BC8;
extern const float lbl_806D8BCC;
}

/* Model, culling radius, height and scale of each kind. */
static const CoursePropResource sKinds[3] = {
    { "KPC_pata.dat", 20.0f, 20.0f, 1.0f },
    { "KPC_noko.dat", 20.0f, 15.0f, 1.0f },
    { "KPC_mec_koopa.dat", 15.0f, 7.0f, 5.0f }
};

/* kind: 0 Koopa Troopa, 1 Para-Troopa, 2 Mecha-Koopa. */
static const CoursePropData sNokoPata0 = { { 734.0f, 23.5f, -1962.5f }, -0.2617994f, 1 };
static const CoursePropData sNokoPata0Rev = { { 153.0f, 24.0f, 2282.5f }, 3.1415927f, 1 };
static const CoursePropData sNokoPata0Long = { { 972.0f, 23.5f, -1797.0f }, -1.5707964f, 1 };
static const CoursePropData sNokoPata0LongRev = { { 931.0f, 42.5f, -1614.0f }, -2.3561945f, 1 };
static const CoursePropData sNokoPata1 = { { 795.5f, 23.5f, -1944.0f }, -0.2617994f, 0 };
static const CoursePropData sNokoPata1Rev = { { 184.5f, 24.0f, 2279.0f }, 3.8397243f, 0 };
static const CoursePropData sNokoPata1Long = { { 963.5f, 23.5f, -1742.0f }, -1.5707964f, 0 };
static const CoursePropData sNokoPata1LongRev = { { 901.5f, 41.0f, -1528.0f }, -2.3561945f, 0 };
static const CoursePropData sMKoopa0 = { { -674.0f, 111.0f, -420.0f }, 0.0f, 2 };
static const CoursePropData sMKoopa1 = { { -590.5f, 111.0f, -515.5f }, 1.5707964f, 2 };
static const CoursePropData sMKoopa2 = { { -568.0f, 111.0f, 481.0f }, 3.4906585f, 2 };
static const CoursePropData sMKoopa3 = { { -461.5f, 111.5f, 555.0f }, 2.3561945f, 2 };

static const CoursePropData *sNormalProps[7] = {
    &sNokoPata0, &sNokoPata1, &sMKoopa0, &sMKoopa1, &sMKoopa2, &sMKoopa3, 0
};
static const CoursePropData *sReverseProps[7] = {
    &sNokoPata0Rev, &sNokoPata1Rev, &sMKoopa0, &sMKoopa1, &sMKoopa2, &sMKoopa3, 0
};
static const CoursePropData *sLongProps[3] = { &sNokoPata0Long, &sNokoPata1Long, 0 };
static const CoursePropData *sLongReverseProps[3] = { &sNokoPata0LongRev, &sNokoPata1LongRev, 0 };

class clKPChara : public clMapEffectParts {
public:
    clNormal3D *models[3];
    clKPCharaData *nodes;

    clKPChara();
    virtual ~clKPChara();
    virtual void Update();
    virtual void Draw();
};

/* Definitions in reverse address order: -inline deferred emits them backwards.
 * The three clKPCharaData Update functions are inline (weak), so their tables
 * come at the end of .data (clKPChara, MKoopa, NokoPata, then the base) and
 * the base's name after MKoopa's; declared non-inline, the base table comes
 * before MKoopa's (docs/notes/rtti_classes.md, clKPChara). */

static inline const CoursePropData **SelectCourseProps() {
    if (!g_longRoundFlag) {
        if (!g_reverseRoundFlag) return sNormalProps;
        else return sReverseProps;
    } else {
        if (!g_reverseRoundFlag) return sLongProps;
        else return sLongReverseProps;
    }
}

inline void clKPCharaData_NokoPata::Update() {
    KartDriver *k;
    unsigned char near = 0;
    int i;
    Vec3 v;
    float nt;
    for (i = 0; i < 8; i++) {
        k = GetKartSlotKartVariant(i);
        if (k != 0 && k->chara == 4) {
            v.x = (*KartDriver_GetKartRootMtx(k))[0][3];
            v.y = (*KartDriver_GetKartRootMtx(k))[1][3];
            v.z = (*KartDriver_GetKartRootMtx(k))[2][3];
            Vec3_Subtract(&v, (const Vec3 *)data, &v);
            if (PSVECSquareMag(&v) < lbl_806D8BB4) near = 1;
            break;
        }
    }
    switch (reserved) {
    case 0:
        if (near) {
            reserved = 1;
            frame = lbl_806D8BB8;
        } else {
            nt = frame + lbl_806D8BAC; frame = nt;
            if (nt > lbl_806D8BBC) frame = lbl_806D8BA8;
        }
        break;
    case 1:
        nt = frame + lbl_806D8BAC; frame = nt;
        if (nt > lbl_806D8BB0) {
            reserved = 2;
            frame = lbl_806D8BC0;
        }
        break;
    case 2:
        if (!near) {
            reserved = 3;
            frame = lbl_806D8BC4;
        } else {
            nt = frame + lbl_806D8BAC; frame = nt;
            if (nt > lbl_806D8BC8) frame = lbl_806D8BC0;
        }
        break;
    case 3:
        nt = frame + lbl_806D8BAC; frame = nt;
        if (nt > lbl_806D8BCC) {
            reserved = 0;
            frame = lbl_806D8BA8;
        }
        break;
    default:
        reserved = 0;
        frame = lbl_806D8BA8;
        break;
    }
}

inline void clKPCharaData_MKoopa::Update() {
    float t = frame + lbl_806D8BAC;
    frame = t;
    if (t > lbl_806D8BB0) {
        frame = lbl_806D8BA8;
    }
}

void clKPCharaData::Append(clKPCharaData *item) {
    if (next != 0) {
        next->Append(item);
    } else {
        next = item;
    }
}

clKPChara::clKPChara() {
    DebugPrintf(" CreateMapEffect : clKPChara\n");
    for (int i = 0; i < 3; i++) {
        models[i] = new clNormal3D(sKinds[i].resource, 0);
        clNormal3D_SetScale(models[i], 0.0f, 0, lbl_806D8BAC, 0.0f, 0.0f);
    }
    nodes = 0;
    const CoursePropData **items = SelectCourseProps();
    while (*items) {
        clKPCharaData *node;
        switch ((*items)->kind) {
        case 1: node = new clKPCharaData_NokoPata(*items); break;
        case 0: node = new clKPCharaData_NokoPata(*items); break;
        case 2: node = new clKPCharaData_MKoopa(*items); break;
        default: node = new clKPCharaData(*items); break;
        }
        if (nodes) nodes->Append(node);
        else nodes = node;
        items++;
    }
}

clKPChara::~clKPChara() {
    int i;

    for (i = 0; i < 3; i++) {
        if (models[i]) {
            delete models[i];
        }
    }
    if (nodes) {
        delete nodes;
    }
    DebugPrintf(" DeleteMapEffect : clKPChara\n");
}

void clKPChara::Update() {
    clKPCharaData *node;

    for (node = nodes; node != 0; node = node->next) {
        node->Update();
    }
}

void clKPChara::Draw() {
    clKPCharaData *node;

    for (node = nodes; node != 0; node = node->next) {
        const CoursePropData *d = node->data;
        Vec3f pos;

        pos.x = d->position.x;
        pos.y = d->position.y;
        pos.z = d->position.z;
        pos.y = pos.y + sKinds[d->kind].height;
        if (Cull_SphereVisible(&pos, sKinds[d->kind].radius)) {
            Object_SetField8_AndDirty(models[d->kind], node->frame);
            clNormal3D_Exec(models[d->kind]);
            Object_SetJObjPositionVec(models[d->kind], &d->position);
            Object_SetJObjRotationY(models[d->kind], d->yaw);
            Object_SetJObjScaleXYZ(models[d->kind], sKinds[d->kind].scale,
                                   sKinds[d->kind].scale, sKinds[d->kind].scale);
            Object_RenderJObjTree(models[d->kind], 7);
        }
    }
}
