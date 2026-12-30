#include "game/Debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/operator_new.h"
#include <dolphin/mtx.h>
#include "game/types/Vec.h"
#include "game/clNormal3D.h"
#include "game/types/GXChannel.h"
#include "game/types/clDNFlash.h"
#include "game/clGame.h"
#include "game/JObjInline.h"
#include "game/MtxTranslationInline.h"
#include "game/SafeDelete.h"
#include "game/types/HSD_JObj.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/KartDriver.h"
#include "game/speed_curves.h"
#include "game/unused_zero.h"

/*
 * clDNFlash (Waluigi Stadium camera flashes),
 * src/game/clDNFlash.cpp.
 * Flash points are read from DNA_cameraF_trans.dat into a 3x3 grid of
 * areas; while the player is near, flashes pop at random points of the
 * player's row and column, and a burst plays when the player drives through
 * one of four trigger boxes in the right direction. The TU owns .rodata
 * 0x803D0390..0x803D08A8, addressed off one hoisted base. The trigger box
 * bounds are dynamically initialized (__sinit_clDNFlash_cpp is the static
 * initializer, Max<float> / Min<float> follow it).
 */

extern "C++" {
}

struct KartDriver;

struct TriggerBox {
    Vec a;
    Vec b;
};

extern "C" {
extern const Vec g_dnFlashAreaMin[4];
extern const Vec g_dnFlashAreaMax[4];
int rand(void); /* MSL's <stdlib.h>, which game units are built without */
}

extern const float g_dnFlashScales[3];
extern const float g_dnFlashAreaX[3];
extern const float g_dnFlashAreaZ[3];
extern const TriggerBox g_dnFlashTriggerBoxes[4];

template <class T> T Min(const T &a, const T &b) {
    return a < b ? a : b;
}

template <class T> T Max(const T &a, const T &b) { return a > b ? a : b; }

/* The cell of a 3x3 grid that p is in (column by x, row by z), -1 outside
 * the grid. */
static inline int AreaIndexV(const Vec &pos) {
    int ix = -1;
    int iz = ix;
    for (int i = 0; i < 3; i++) {
        if (pos.x < g_dnFlashAreaX[i]) {
            ix = i;
            break;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (pos.z > g_dnFlashAreaZ[i]) {
            iz = i;
            break;
        }
    }
    if (ix < 0 || iz < 0) {
        return -1;
    }
    return ix + iz * 3;
}
extern const float g_dnFlashScales[3] = {9.0f, 11.0f, 7.0f};
extern const float g_dnFlashAreaX[3] = {2000.0f, 3300.0f, 10000.0f};
extern const float g_dnFlashAreaZ[3] = {-3700.0f, -5700.0f, -15000.0f};
extern const TriggerBox g_dnFlashTriggerBoxes[4] = {
    {{4709.0f, 0.0f, -5895.0f}, {4493.0f, 0.0f, -5820.0f}},
    {{3515.0f, 0.0f, -7468.0f}, {3428.0f, 0.0f, -7700.0f}},
    {{4300.0f, 0.0f, -2580.0f}, {4265.0f, 0.0f, -2455.0f}},
    {{3150.0f, 0.0f, -3577.0f}, {3220.0f, 0.0f, -3683.0f}},
};

/* The cell of a 3 x 3 grid over the course that (x, z) is in, or -1. */
static int SpawnArea(const float *xLimits, const float *zLimits, float x, float z) {
    int ix = -1;
    int iz = ix;
    for (int i = 0; i < 3; i++) {
        if (x < xLimits[i]) {
            ix = i;
            break;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (z > zLimits[i]) {
            iz = i;
            break;
        }
    }
    if (ix < 0 || iz < 0) {
        return -1;
    }
    return ix + iz * 3;
}

inline void FlashPart::StartPart(FlashPoint *pt) {
    pt->used = 1;
    owner = pt;
    active = 1;
    life = 8;
    scale = g_dnFlashScales[rand() % 3];
    dscale = 3.0f;
    alpha = 1.0f;
}

/* Deferred code generation: the definitions below are in reverse address
 * order (docs/notes/rtti_classes.md, clDNFlash). */

#define BOX(i) g_dnFlashTriggerBoxes[i]
/* Bounds of the trigger boxes. Dynamically initialized: the compiler's static
 * initializer is __sinit_clDNFlash_cpp, Min<float> / Max<float> follow it. */
const Vec g_dnFlashAreaMin[4] = {
    { Min(BOX(0).a.x, BOX(0).b.x), 0.0f, Min(BOX(0).a.z, BOX(0).b.z) },
    { Min(BOX(1).a.x, BOX(1).b.x), 0.0f, Min(BOX(1).a.z, BOX(1).b.z) },
    { Min(BOX(2).a.x, BOX(2).b.x), 0.0f, Min(BOX(2).a.z, BOX(2).b.z) },
    { Min(BOX(3).a.x, BOX(3).b.x), 0.0f, Min(BOX(3).a.z, BOX(3).b.z) },
};
const Vec g_dnFlashAreaMax[4] = {
    { Max(BOX(0).a.x, BOX(0).b.x), 0.0f, Max(BOX(0).a.z, BOX(0).b.z) },
    { Max(BOX(1).a.x, BOX(1).b.x), 0.0f, Max(BOX(1).a.z, BOX(1).b.z) },
    { Max(BOX(2).a.x, BOX(2).b.x), 0.0f, Max(BOX(2).a.z, BOX(2).b.z) },
    { Max(BOX(3).a.x, BOX(3).b.x), 0.0f, Max(BOX(3).a.z, BOX(3).b.z) },
};
#undef BOX

static const int maxFlashCount = 50;

void FlashPart::Init() {
    active = 0;
    scale = 1.0f;
    alpha = 0.0f;
    dscale = 0.0f;
    life = 0;
    owner = 0;
}

void FlashPart::Start(FlashPoint *pt) { StartPart(pt); }

/* Grows the flash each frame and fades it over its last 5; when its life
 * ends it frees its point. */
void FlashPart::Tick() {
    if (!active) {
        return;
    }
    if (--life <= 0) {
        owner->used = 0;
        owner = 0;
        active = 0;
        return;
    }
    scale += dscale;
    if (life <= 5) {
        alpha -= 0.2f;
    }
}

/* Loads the camera flash model, then sorts the points of the
 * DNA_cameraF_trans.dat path into the 3 x 3 areas (at most 30 each). A point
 * outside the grid would loop forever: `continue` skips the step to the next
 * joint (original_bugs.md). */
clDNFlash::clDNFlash(HSD_JObj *) {
    fx = 0;
    timer = 0;
    inside = 0;
    burst = 0;
    DebugPrintf(" CreateMapEffect : clDNFlash\n");
    fx = new clNormal3D("ef_camflash.dat", 1);
    JObjTree_SetPEPreset(fx->GetRootJObj(), PE_PRESET_ADD);
    HSD_JObjSetFlags(fx->GetRootJObj(), JOBJ_BILLBOARD);
    for (int i = 0; i < 20; i++) {
        parts[i].active = 0;
        parts[i].owner = 0;
    }
    for (int i = 0; i < 20; i++) {
        counts[i] = 0;
    }
    free[0] = free[1] = 0;
    clNormal3D *path = new clNormal3D("DNA_cameraF_trans.dat", 0);
    float(*lm)[4] = path->GetJObjLocalMatrix();
    HSD_JObj *jobj = path->GetRootJObj();
    HSD_JObj *next = 0;
    for (; jobj; jobj = next) {
        Vec p;
        HSD_JObjGetTranslation(jobj, &p);
        PSMTXMultVec(lm, &p, &p);
        int area = AreaIndexV(p);
        if (area < 0) {
            continue;
        }
        if (counts[area] < 30) {
            points[area][counts[area]].pos.x = p.x;
            points[area][counts[area]].pos.y = p.y;
            points[area][counts[area]].pos.z = p.z;
            points[area][counts[area]].used = 0;
            counts[area]++;
        }
        next = HSD_JObjGetNext(jobj);
        if (next == 0) {
            next = HSD_JObjGetChild(jobj);
        }
    }
    delete path;
}

clDNFlash::~clDNFlash() {
    SAFE_DELETE(fx);
    DebugPrintf(" DeleteMapEffect : clDNFlash\n");
}

/* A flash at a random interval (0-9 frames), and one more every frame for
 * 180 frames after the player crosses the trigger line; then ages the 20
 * flashes. */
void clDNFlash::Update() {
    if (Check() == 1) {
        burst = 180;
    }
    if (--timer <= 0) {
        Spawn();
        timer = rand() % 10;
    }
    if (burst > 0) {
        Spawn();
        burst--;
    }
    for (int i = 0; i < 20; i++) {
        if (!parts[i].active) {
            if (free[0]) {
                free[1] = &parts[i];
            } else {
                free[0] = &parts[i];
            }
        } else if (--parts[i].life <= 0) {
            parts[i].owner->used = 0;
            parts[i].owner = 0;
            parts[i].active = 0;
        } else {
            parts[i].scale += parts[i].dscale;
            if (parts[i].life <= 5) {
                parts[i].alpha -= 0.2f;
            }
        }
    }
}

/* A camera flash at a free point in the player's row or column of the grid
 * (the five cells of that cross, starting at a random one). */
void clDNFlash::Spawn() {
    int list[5];

    if (g_playerRenderObj == 0) {
        return;
    }
    const float (*m)[4] = g_playerRenderObj->GetKartRootMtx();
    int area = SpawnArea(g_dnFlashAreaX, g_dnFlashAreaZ, m[0][3], m[2][3]);
    if (area < 0) {
        return;
    }
    int n = 0;
    int col = area % 3;
    list[n++] = area - col;
    list[n++] = list[0] + 1;
    list[n++] = list[1] + 1;
    if (area != col) {
        list[n++] = col;
    }
    if (area != col + 3) {
        list[n++] = col + 3;
    }
    if (area != col + 6) {
        list[n++] = col + 6;
    }
    FlashPoint *pt = 0;
    int start = rand() % 5;
    for (int tries = 0; tries < 5; tries++) {
        int k = rand() % counts[list[start]];
        int count = Min(counts[list[start]], maxFlashCount);
        for (int j = 0; j < count; j++) {
            if (k >= counts[list[start]]) {
                k = 0;
            }
            if (points[list[start]][k].used != 1) {
                pt = &points[list[start]][k];
                break;
            }
            k++;
        }
        if (pt) {
            break;
        }
        if (++start >= 5) {
            start = 0;
        }
    }
    if (pt == 0) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (free[i]) {
            free[i]->StartPart(pt);
            free[i] = 0;
            return;
        }
    }
}

/* 1 on the frame the player enters the course's trigger area driving across
 * its line (the box depends on the long and reverse flags). */
unsigned char clDNFlash::Check() {
    if (burst > 0) {
        return 0;
    }
    KartDriver *k;
    if ((k = g_playerRenderObj) == 0) {
        return 0;
    }
    const float (*m)[4] = k->GetKartRootMtx();
    int t = 0;
    float x = m[0][3];
    float z = m[2][3];
    if (g_longRoundFlag == 1) {
        t = 2;
    }
    if (g_reverseRoundFlag == 1) {
        t++;
    }
    unsigned char prev = inside;
    inside = 0;
    float mnx = g_dnFlashAreaMin[t].x;
    if (x < mnx) {
        return 0;
    }
    if (x > g_dnFlashAreaMax[t].x) {
        return 0;
    }
    if (z < g_dnFlashAreaMin[t].z) {
        return 0;
    }
    if (z > g_dnFlashAreaMax[t].z) {
        return 0;
    }
    float nx;
    float dx = g_dnFlashTriggerBoxes[t].b.x - g_dnFlashTriggerBoxes[t].a.x;
    float nz = g_dnFlashTriggerBoxes[t].b.z - g_dnFlashTriggerBoxes[t].a.z;
    nx = -dx;
    nx *= k->GetVelocityPtr()->z;
    if (nz * k->GetVelocityPtr()->x + nx < 0.0f) {
        return 0;
    }
    inside = 1;
    return prev != 1;
}

/* Draws each of the 20 live flashes as a copy of the effect model at its
 * owner's position, scaled and faded. */
void clDNFlash::Draw() {
    if (fx == 0) {
        return;
    }
    GXChannel ch(fx->GetRootJObj(), HSD_JObjGetDObj(fx->GetRootJObj()), RENDER_XLU, 1);
    for (int i = 0; i < 20; i++) {
        if (parts[i].active && parts[i].owner) {
            Mtx m;
            PSMTXScale(m, parts[i].scale, parts[i].scale, parts[i].scale);
            Mtx_SetTranslation(m, parts[i].owner->pos);
            fx->SetColorAlphaOnly(parts[i].alpha);
            ch.PushTransform(m);
        }
    }
}
