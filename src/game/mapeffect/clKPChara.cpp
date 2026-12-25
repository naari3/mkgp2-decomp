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
/* The base class has only inline virtuals here: its weak table is the
 * six zero words behind the clKPCharaData table (.data 0x80491200). */
#define CLMAPEFFECTPARTS_WEAK_TABLE
#include "game/types/clMapEffectParts.h"
#include "game/GameIds.h"
#include "game/types/clNormal3D.h"
#include "game/types/clKPCharaData.h"
#include "game/types/CoursePropResource.h"
#include "game/types/Vec3f.h"
#include "game/types/Vec3.h"
#include "game/types/KartDriver.h"

typedef float Mtx[3][4];

extern "C" {
#include "game/Cull_SphereInFrustum.h"
#include "game/clNormal3D.h"
#include "game/Debug.h"
#include "game/clGame.h"
#include "game/KartItem.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void Vec3_Subtract(const Vec3 *a, const Vec3 *b, Vec3 *out);
float PSVECSquareMag(const Vec3 *v);
}

/* Model, culling radius, height and scale of each kind. */
/* CoursePropData::kind of the Koopa course characters: index into sKinds. */
enum KPCharaKind {
    KPCHARA_PATA = 0,
    KPCHARA_NOKO = 1,
    KPCHARA_MKOOPA = 2
};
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

#include "game/types/clKPChara.h"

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
        k = RaceSlot_GetDriverPtr(i);
        if (k != 0 && k->chara == CHARA_BOWSER) {
            v.x = KartDriver_GetKartRootMtx(k)[3];
            v.y = KartDriver_GetKartRootMtx(k)[7];
            v.z = KartDriver_GetKartRootMtx(k)[11];
            Vec3_Subtract(&v, (const Vec3 *)data, &v);
            if (PSVECSquareMag(&v) < 250000.0f) near = 1;
            break;
        }
    }
    switch (state) {
    case STATE_IDLE:
        if (near) {
            state = STATE_NOTICE;
            frame = 41.0f;
        } else {
            nt = (frame += 1.0f);
            if (nt > 40.0f) frame = 0.0f;
        }
        break;
    case STATE_NOTICE:
        nt = (frame += 1.0f);
        if (nt > 59.0f) {
            state = STATE_WATCH;
            frame = 60.0f;
        }
        break;
    case STATE_WATCH:
        if (!near) {
            state = STATE_RETURN;
            frame = 101.0f;
        } else {
            nt = (frame += 1.0f);
            if (nt > 100.0f) frame = 60.0f;
        }
        break;
    case STATE_RETURN:
        nt = (frame += 1.0f);
        if (nt > 120.0f) {
            state = STATE_IDLE;
            frame = 0.0f;
        }
        break;
    default:
        state = STATE_IDLE;
        frame = 0.0f;
        break;
    }
}

inline void clKPCharaData_MKoopa::Update() {
    float t = (frame += 1.0f);
    if (t > 59.0f) {
        frame = 0.0f;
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
        clNormal3D_SetAnimLoop(models[i], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    }
    nodes = 0;
    const CoursePropData **items = SelectCourseProps();
    while (*items) {
        clKPCharaData *node;
        switch ((*items)->kind) {
        case KPCHARA_NOKO: node = new clKPCharaData_NokoPata(*items); break;
        case KPCHARA_PATA: node = new clKPCharaData_NokoPata(*items); break;
        case KPCHARA_MKOOPA: node = new clKPCharaData_MKoopa(*items); break;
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
            models[d->kind]->SetAnimFrame(node->frame);
            clNormal3D_Exec(models[d->kind]);
            Object_SetJObjPositionVec(models[d->kind], &d->position);
            Object_SetJObjRotationY(models[d->kind], d->yaw);
            Object_SetJObjScaleXYZ(models[d->kind], sKinds[d->kind].scale,
                                   sKinds[d->kind].scale, sKinds[d->kind].scale);
            Object_RenderJObjTree(models[d->kind], 7);
        }
    }
}
