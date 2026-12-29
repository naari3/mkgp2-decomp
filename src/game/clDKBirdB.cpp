/*
 * 0x80169E34..0x8016A2C0: the flock of birds on the DK course (three markers
 * that fly along a curve when a kart comes close), clDKBirdB, and the weak
 * copy of its base clMapEffectParts that mwld kept for every map effect
 * (other units' tables point at its Enable / Draw). One TU with its .rodata
 * (model name, paths, names, the two DebugPrintf texts), .data (base table,
 * base list, clDKBirdB table) and .sdata (model name pointer, two records).
 *
 * -inline deferred, so the definitions below are in reverse address order.
 * clMapEffectParts's members are inline in game/types/clMapEffectParts.h, and
 * -sym on puts them in that header's .text after the file's.
 */

#include "game/miyazakishare/DListUtil.h"
#include "game/mapobject/mapobject.h"
#include "game/types/Vec.h"

#include "game/types/MarkerPath.h"
#include "game/types/KartDriver.h"
#include "game/types/clNormal3D.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/clNormal3D.h"
#include "game/clGame.h"
#include "game/KartItem.h"
#include <dolphin/mtx.h>
#include "game/types/operator_new.h"
#include "game/Debug.h"
#include "game/types/size_t.h"
#include "game/types/clMapEffectParts.h"

/* DKBirdMarker::state: a bird waits until a local kart comes near its
 * trigger point, flies its arc once, and waits again only after the kart
 * has left. */
enum DKBirdState {
    DKBIRD_WAIT = 0,
    DKBIRD_FLY = 1,
    DKBIRD_LANDED = 2
};

typedef struct DKBirdMarker {
    int state; /* DKBirdState */
    float t;
    float frame;
    Vec pos;
    float rotY;
} DKBirdMarker;

static const char *sModelName = "DKA_bbird.dat";
static const MarkerPath sPaths[3] = {
    { { 495.8888f, 219.7291f, -338.612f }, { 837.8581f, 86.7647f, -338.786f }, { 1179.826f, 219.7291f, -338.96f } },
    { { 839.8747f, 303.484f, 1954.701f }, { 646.2736f, 79.5133f, 1742.35f }, { 416.6758f, 94.8638f, 1459.574f } },
    { { -386.827f, 219.7291f, -1117.14f }, { -44.8578f, 86.7647f, -1117.32f }, { 297.111f, 219.7291f, -1117.49f } }
};

/* The flock of birds on the DK course: three markers that fly along a curve
 * when a kart comes close. */
#include "game/types/clDKBirdB.h"

clDKBirdB::clDKBirdB() {
    DebugPrintf(" CreateMapEffect : clDKBirdB\n");
    model = new clNormal3D(sModelName, 0);
    model->SetAnimLoop();
    markers = new DKBirdMarker[3];
    markers[0].state = DKBIRD_WAIT;
    markers[1].state = DKBIRD_WAIT;
    markers[2].state = DKBIRD_WAIT;
}

clDKBirdB::~clDKBirdB() {
    delete model;
    delete[] markers;
    DebugPrintf(" DeleteMapEffect : clDKBirdB\n");
}

/* Only the first local player's kart counts: the inner loop reuses i and
 * the function returns after it. A waiting bird takes off when that kart
 * is within 1000 units of the middle point of its path and flies the sine
 * arc start - middle - end in 180 frames, facing along its motion; a
 * landed bird waits again once the kart is farther away than that. */
void clDKBirdB::Update() {
    KartDriver *kart;
    Vec kp;
    Vec d;

    for (int i = 0; i < 8; i++) {
        kart = RaceSlot_GetDriverPtr(i);
        if (kart && kart->localPlayer) {
            kp.x = kart->GetKartRootMtx()[0][3];
            kp.y = kart->GetKartRootMtx()[1][3];
            kp.z = kart->GetKartRootMtx()[2][3];
            for (i = 0; i < 3; i++) {
                PSVECSubtract(&sPaths[i].trigger, &kp, &d);
                if (PSVECSquareMag(&d) < 1000000.0f) {
                    if (markers[i].state == DKBIRD_WAIT) {
                        markers[i].state = DKBIRD_FLY;
                        markers[i].t = 0.0f;
                        markers[i].frame = 0.0f;
                        kp = sPaths[i].start;
                    }
                } else if (markers[i].state == DKBIRD_LANDED) {
                    markers[i].state = DKBIRD_WAIT;
                }
                if (markers[i].state == DKBIRD_FLY) {
                    markers[i].frame += 1.0f;
                    markers[i].t += 1.0f / 180.0f;
                    if (markers[i].t < 1.0f) {
                        d.x = markers[i].pos.x;
                        d.y = markers[i].pos.y;
                        d.z = markers[i].pos.z;
                        Curve_SinArcPoint(&sPaths[i].start, &sPaths[i].trigger, &sPaths[i].end,
                                          &markers[i].pos, markers[i].t);
                        markers[i].rotY =
                            atan2(markers[i].pos.x - d.x, markers[i].pos.z - d.z);
                    } else {
                        markers[i].state = DKBIRD_LANDED;
                    }
                }
            }
            return;
        }
    }
}

/* Draws each flying bird in view at its frame, place and heading. */
void clDKBirdB::Draw() {
    for (int i = 0; i < 3; i++) {
        if (markers[i].state == DKBIRD_FLY && Cull_SphereVisible(&markers[i].pos, 30.0f)) {
            model->SetAnimFrame(markers[i].frame);
            model->Exec();
            model->SetJObjPositionVec(&markers[i].pos);
            model->SetJObjRotationY(markers[i].rotY);
            model->RenderJObjTree(7);
        }
    }
}

/* ASSUMED: a second map effect, written last in the file, that nothing uses
 * and the linker dropped whole. What shows it: the base's table and name stand
 * in front of clDKBirdB's, which takes another class whose table is made
 * first; the base's inline members come out as Enable, destructor, Update,
 * Draw only when that class overrides Update and Draw and not Enable; and the
 * pool starts with 1.0f and 0.0f, ahead of clDKBirdB::Draw's 30. Its name,
 * its members and the bodies are not known. */
class clDroppedMapEffect : public clMapEffectParts {
public:
    clDroppedMapEffect();
    virtual ~clDroppedMapEffect();
    virtual void Update();
    virtual void Draw();
    float scale;
    float frame;
};

clDroppedMapEffect::clDroppedMapEffect() {
    scale = 1.0f;
    frame = 0.0f;
}

clDroppedMapEffect::~clDroppedMapEffect() {}

void clDroppedMapEffect::Update() {}

void clDroppedMapEffect::Draw() {}
