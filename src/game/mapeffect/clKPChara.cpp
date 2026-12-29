/*
 * 0x8016E1C0..0x8016EACC: clKPChara, the Koopa course characters (Para-Troopas,
 * Koopa Troopas and Mecha-Koopas) standing by the track. Each one is a
 * clKPCharaData node with its placement and animation frame; the effect draws
 * them with one shared model per kind. The Koopa Troopas and Para-Troopas
 * react when Bowser (CHARA_BOWSER) comes within 500 units.
 *
 * It owns .rodata 0x8036D728..0x8036D91C, .data
 * 0x80491150..0x80491200 and .sdata 0x806CFA50..0x806CFA78; the compiler
 * emits the class names, RTTI, base lists and vtables.
 */
/* The base class has only inline virtuals: this unit's dropped table is the
 * six zero words behind the clKPCharaData table (.data 0x80491200). */
#include "game/DegToRad.h"
#include "game/types/clMapEffectParts.h"
#include "game/GameIds.h"
#include "game/types/clNormal3D.h"
#include "game/types/CoursePropData.h"
#include "game/types/CoursePropResource.h"
#include "game/types/Vec.h"
#include "game/types/KartDriver.h"

#include "game/Cull_SphereInFrustum.h"
#include "game/clNormal3D.h"
#include "game/Debug.h"
#include "game/clGame.h"
#include "game/KartItem.h"
#include <dolphin/mtx.h>
#include "game/types/clKPChara.h"

/* CoursePropData::kind of the Koopa course characters: index into sKinds. */
enum KPCharaKind {
    KPCHARA_PATA = 0,  /* Para-Troopa */
    KPCHARA_NOKO = 1,  /* Koopa Troopa */
    KPCHARA_MKOOPA = 2 /* Mecha-Koopa */
};
/* Model, culling radius, height and scale of each kind. */
static const CoursePropResource sKinds[3] = {
    { "KPC_pata.dat", 20.0f, 20.0f, 1.0f },
    { "KPC_noko.dat", 20.0f, 15.0f, 1.0f },
    { "KPC_mec_koopa.dat", 15.0f, 7.0f, 5.0f }
};

static const CoursePropData sNokoPata0 = { { 734.0f, 23.5f, -1962.5f }, MTXDegToRad(-15.0f), KPCHARA_NOKO };
static const CoursePropData sNokoPata0Rev = { { 153.0f, 24.0f, 2282.5f }, MTXDegToRad(180.0f), KPCHARA_NOKO };
static const CoursePropData sNokoPata0Long = { { 972.0f, 23.5f, -1797.0f }, MTXDegToRad(-90.0f), KPCHARA_NOKO };
static const CoursePropData sNokoPata0LongRev = { { 931.0f, 42.5f, -1614.0f }, MTXDegToRad(-135.0f), KPCHARA_NOKO };
static const CoursePropData sNokoPata1 = { { 795.5f, 23.5f, -1944.0f }, MTXDegToRad(-15.0f), KPCHARA_PATA };
static const CoursePropData sNokoPata1Rev = { { 184.5f, 24.0f, 2279.0f }, MTXDegToRad(220.0f), KPCHARA_PATA };
static const CoursePropData sNokoPata1Long = { { 963.5f, 23.5f, -1742.0f }, MTXDegToRad(-90.0f), KPCHARA_PATA };
static const CoursePropData sNokoPata1LongRev = { { 901.5f, 41.0f, -1528.0f }, MTXDegToRad(-135.0f), KPCHARA_PATA };
static const CoursePropData sMKoopa0 = { { -674.0f, 111.0f, -420.0f }, 0.0f, KPCHARA_MKOOPA };
static const CoursePropData sMKoopa1 = { { -590.5f, 111.0f, -515.5f }, MTXDegToRad(90.0f), KPCHARA_MKOOPA };
static const CoursePropData sMKoopa2 = { { -568.0f, 111.0f, 481.0f }, MTXDegToRad(200.0f), KPCHARA_MKOOPA };
static const CoursePropData sMKoopa3 = { { -461.5f, 111.5f, 555.0f }, MTXDegToRad(135.0f), KPCHARA_MKOOPA };

static const CoursePropData *sNormalProps[7] = {
    &sNokoPata0, &sNokoPata1, &sMKoopa0, &sMKoopa1, &sMKoopa2, &sMKoopa3, 0
};
static const CoursePropData *sReverseProps[7] = {
    &sNokoPata0Rev, &sNokoPata1Rev, &sMKoopa0, &sMKoopa1, &sMKoopa2, &sMKoopa3, 0
};
static const CoursePropData *sLongProps[3] = { &sNokoPata0Long, &sNokoPata1Long, 0 };
static const CoursePropData *sLongReverseProps[3] = { &sNokoPata0LongRev, &sNokoPata1LongRev, 0 };

/* One animated character of clKPChara:
 * a list node with its course placement and animation frame. */
class clKPCharaData {
public:
    /* state (clKPCharaData_NokoPata::Update): idle loop until a kart comes
     * within 500, a turn towards it, a watching loop while it stays near,
     * and a turn back once it has gone. */
    enum State {
        STATE_IDLE = 0,
        STATE_NOTICE = 1,
        STATE_WATCH = 2,
        STATE_RETURN = 3
    };
    clKPCharaData *next;
    int state; /* State */
    const CoursePropData *data;
    float frame;
    virtual void Update() {}
    clKPCharaData(const CoursePropData *d) : next(0), state(STATE_IDLE), data(d), frame(0.0f) {}
    ~clKPCharaData() {
        if (next) {
            delete next;
        }
    }
    void Append(clKPCharaData *item);
};
class clKPCharaData_MKoopa : public clKPCharaData {
public:
    virtual void Update();
    clKPCharaData_MKoopa(const CoursePropData *d) : clKPCharaData(d) {}
};
class clKPCharaData_NokoPata : public clKPCharaData {
public:
    virtual void Update();
    clKPCharaData_NokoPata(const CoursePropData *d) : clKPCharaData(d) {}
};

/* Definitions in reverse address order: -inline deferred emits them backwards.
 * The three clKPCharaData Update functions are inline (weak), so their tables
 * come at the end of .data (clKPChara, MKoopa, NokoPata, then the base) and
 * the base's name after MKoopa's; declared non-inline, the base table comes
 * before MKoopa's (docs/notes/rtti_classes.md, clKPChara). */

static const CoursePropData **SelectCourseProps() {
    if (!g_longRoundFlag) {
        if (!g_reverseRoundFlag) {
            return sNormalProps;
        } else {
            return sReverseProps;
        }
    } else {
        if (!g_reverseRoundFlag) {
            return sLongProps;
        } else {
            return sLongReverseProps;
        }
    }
}

/* The Koopa Paratroopa watches Bowser: when the first Bowser kart (only
 * the first is tested) comes within 500, it turns to look (frames 41..59),
 * watches while he stays (60..100), then turns back (101..120); otherwise
 * it idles on frames 0..40. */
inline void clKPCharaData_NokoPata::Update() {
    KartDriver *k;
    unsigned char near = 0;
    Vec v;
    for (int i = 0; i < 8; i++) {
        k = RaceSlot_GetDriverPtr(i);
        if (k != 0 && k->chara == CHARA_BOWSER) {
            v.x = k->GetKartRootMtx()[0][3];
            v.y = k->GetKartRootMtx()[1][3];
            v.z = k->GetKartRootMtx()[2][3];
            PSVECSubtract(&v, (const Vec *)data, &v);
            if (PSVECSquareMag(&v) < 250000.0f) {
                near = 1;
            }
            break;
        }
    }
    switch (state) {
    case STATE_IDLE:
        if (near) {
            state = STATE_NOTICE;
            frame = 41.0f;
        } else {
            if ((frame += 1.0f) > 40.0f) {
                frame = 0.0f;
            }
        }
        break;
    case STATE_NOTICE:
        if ((frame += 1.0f) > 59.0f) {
            state = STATE_WATCH;
            frame = 60.0f;
        }
        break;
    case STATE_WATCH:
        if (!near) {
            state = STATE_RETURN;
            frame = 101.0f;
        } else {
            if ((frame += 1.0f) > 100.0f) {
                frame = 60.0f;
            }
        }
        break;
    case STATE_RETURN:
        if ((frame += 1.0f) > 120.0f) {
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
    if ((frame += 1.0f) > 59.0f) {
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
        models[i]->SetAnimLoop();
    }
    nodes = 0;
    const CoursePropData **items = SelectCourseProps();
    while (*items) {
        clKPCharaData *node;
        switch ((*items)->kind) {
        case KPCHARA_NOKO:
            node = new clKPCharaData_NokoPata(*items);
            break;
        case KPCHARA_PATA:
            node = new clKPCharaData_NokoPata(*items);
            break;
        case KPCHARA_MKOOPA:
            node = new clKPCharaData_MKoopa(*items);
            break;
        default:
            node = new clKPCharaData(*items);
            break;
        }
        if (nodes) {
            nodes->Append(node);
        } else {
            nodes = node;
        }
        items++;
    }
}

clKPChara::~clKPChara() {
    for (int i = 0; i < 3; i++) {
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
    for (clKPCharaData *node = nodes; node != 0; node = node->next) {
        node->Update();
    }
}

/* Draws each castle character in view on its own frame, place, turn and
 * its kind's scale. */
void clKPChara::Draw() {
    for (clKPCharaData *node = nodes; node != 0; node = node->next) {
        const CoursePropData *d = node->data;
        Vec pos;

        pos = d->position;
        pos.y += sKinds[d->kind].height;
        if (Cull_SphereVisible(&pos, sKinds[d->kind].radius)) {
            models[d->kind]->SetAnimFrame(node->frame);
            models[d->kind]->Exec();
            models[d->kind]->SetJObjPositionVec(&d->position);
            models[d->kind]->SetJObjRotationY(d->yaw);
            models[d->kind]->SetJObjScaleXYZ(sKinds[d->kind].scale, sKinds[d->kind].scale,
                                             sKinds[d->kind].scale);
            models[d->kind]->RenderJObjTree(7);
        }
    }
}
