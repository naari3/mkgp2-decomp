/* clCrsDisp, the course minimap HUD (layout in game/types/clCrsDisp.h). */
#include "game/clCrsDisp.h"
#include "game/DegToRad.h"
#include "game/types/clCrsDisp.h"
#include "game/types/KartDriver.h"
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/types/PathManager.h"
#include "game/types/math_fns.h"
#include "game/CounterPop.h"

/* Minimap markers. The map images themselves (RES_CP_MAP_*, one per course and
 * round length) are picked in the constructor. */
enum CrsDispResource {
    RES_MARKER_SELF = 0xBCC,      /* the local player's kart */
    RES_MARKER_PLAYER_1 = 0xBCD,  /* + slot 0..3; versus uses these, also for the local kart */
    RES_MARKER_OTHER = 0xBD1,     /* any other kart */
    RES_MARKER_SELF_GLOW = 0xBD2  /* blinks under the local player's marker */
};

clCrsDisp::clCrsDisp(int unused, int layer_)
    : state(STATE_WAIT), layer(layer_), variant(0), resId(0), order(0), path(0), self(0), x(0.0f), y(0.0f),
      rotation(0.0f), blink(new clIntCounter), slide(new clFloatCounter), zoom(new clFloatCounter) {
    zoom->Set(1.0f, 1.0f, 1);
    order = new int[8];
    resId = RES_CP_MAP_MH01;
    int cup = CupIndex();
    int longRound = g_longRoundFlag;
    switch (cup) {
    case CUP_MR:
        resId = longRound == 0 ? RES_CP_MAP_MH01 : RES_CP_MAP_MH02;
        break;
    case CUP_DK:
        resId = longRound == 0 ? RES_CP_MAP_DK01 : RES_CP_MAP_DK02;
        break;
    case CUP_WC:
        resId = longRound == 0 ? RES_CP_MAP_DC01 : RES_CP_MAP_DC02;
        break;
    case CUP_PC:
        resId = longRound == 0 ? RES_CP_MAP_PL01 : RES_CP_MAP_PL02_1;
        if (resId == RES_CP_MAP_PL02_1) {
            PreloadResource(RES_CP_MAP_PL02_2);
        }
        break;
    case CUP_KP:
        resId = longRound == 0 ? RES_CP_MAP_KC01 : RES_CP_MAP_KC02;
        break;
    case CUP_RB:
        PreloadResource(RES_CP_MAP_RR00);
        resId = longRound == 0 ? RES_CP_MAP_RR01 : RES_CP_MAP_RR02;
        PreloadResource(resId);
        resId = RES_CP_MAP_RR00;
        break;
    case CUP_YI:
        resId = longRound == 0 ? RES_CP_MAP_YP01 : RES_CP_MAP_YP02;
        break;
    case CUP_DN:
        resId = longRound == 0 ? RES_CP_MAP_WS01 : RES_CP_MAP_WS02;
        break;
    default:
        resId = longRound == 0 ? RES_CP_MAP_MH01 : RES_CP_MAP_MH02;
        break;
    }
    PreloadResource(resId);
    PreloadResource(RES_MARKER_SELF);
    PreloadResource(RES_MARKER_SELF_GLOW);
    PreloadResource(RES_MARKER_OTHER);
    for (int i = 0; i < 4; i++) {
        PreloadResource(i + RES_MARKER_PLAYER_1);
    }
    if (CupIndex() == CUP_RB) {
        variant = 0;
    } else {
        variant = g_longRoundFlag;
    }
    Layout();
    slideX = -220.0f;
    for (int i = 0; i < 8; i++) {
        order[i] = -1;
    }
    blink->Set(0x7F, 0xFF, 30);
    {
        ResCtrl a;
        a.resId = resId;
        sprites[0] = a.CreateHandle(layer);
    }
    {
        ResCtrl b;
        b.resId = RES_MARKER_OTHER;
        for (int i = 3; i < 11; i++) {
            sprites[i] = b.CreateHandle(layer);
        }
    }
    {
        ResCtrl c;
        c.resId = RES_MARKER_SELF_GLOW;
        sprites[1] = c.CreateHandle(layer);
    }
    {
        ResCtrl d;
        d.resId = RES_MARKER_SELF;
        sprites[2] = d.CreateHandle(layer);
    }
    for (int i = 0; i < 11; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    for (int i = 0; i < 8; i++) {
        smallMarker[i] = 0;
    }
}

clCrsDisp::~clCrsDisp() {
    for (int i = 0; i < 11; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
    delete[] order;
    ReleaseResource(resId);
    switch (CupIndex()) {
    case CUP_PC:
        ReleaseResource(RES_CP_MAP_PL02_2);
        break;
    case CUP_RB:
        ReleaseResource(RES_CP_MAP_RR00);
        break;
    }
    ReleaseResource(RES_MARKER_SELF);
    ReleaseResource(RES_MARKER_SELF_GLOW);
    ReleaseResource(RES_MARKER_OTHER);
    for (int j = 0; j < 4; j++) {
        ReleaseResource(j + RES_MARKER_PLAYER_1);
    }
}

extern "C" clCrsDisp *clCrsDisp_Create(int unused, int layer) { return new clCrsDisp(unused, layer); }

static bool IsDisplayPlayer(int playerId) { return playerId == GetDisplayBufferIndex(); }

/* Collects the karts the course map shows (up to 8, playable characters
 * only) and remembers the one on this screen. */
void clCrsDisp::SetPath(PathManager *pm) {
    if (pm == 0) {
        return;
    }
    path = pm;
    PathEntry *e;
    int n = 0;
    for (int i = 0; i < 8; i++) {
        e = pm->GetEntry(i);
        if (e == 0 || e->node == -1) {
            continue;
        }
        int c = e->kart->chara;
        if (c <= -1 || c >= 13) {
            continue;
        }
        if (IsDisplayPlayer(e->kart->slot)) {
            self = e->kart;
        }
        order[n] = i;
        n++;
        if (n >= 8) {
            break;
        }
    }
}

static void RotateMapPoint(float angle, float *px, float *pz, float *rx, float *rz) {
    if (0.0f != angle) {
        float s = sinf(angle);
        float c = cosf(angle);
        *rx = *px * c - *pz * s;
        *rz = *px * s + *pz * c;
    } else {
        *rx = *px;
        *rz = *pz;
    }
}

/* World x/z to screen position on the map: course rotation, per-course scale
 * and offset, clamped to +-500 before the offset. */
inline void clCrsDisp::WorldToMap(float *ppx, float *ppz) {
    float &px = *ppx;
    float &pz = *ppz;
    const MapInfo *mi;
    float rot = (mi = &kCourseMapInfo[CupIndex()][variant])->rot;
    float ang = MTXDegToRad(rot);
    ang += rotation;
    float rx;
    float rz;
    RotateMapPoint(ang, ppx, ppz, &rx, &rz);
    rx *= mi->sx;
    rz *= mi->sy;
    if (rx < -500.0f) {
        rx = -500.0f;
    } else if (rx > 500.0f) {
        rx = 500.0f;
    }
    if (rz < -500.0f) {
        rz = -500.0f;
    } else if (rz > 500.0f) {
        rz = 500.0f;
    }
    rx += mi->ox;
    rz += mi->oy;
    rx -= slideX;
    px = x + rx;
    pz = y + rz;
}

static void SetMarkerVisible(int sprite, int showAll, bool sameSegment) {
    unsigned char visible = 0;
    if (showAll || sameSegment) {
        visible = 1;
    }
    SpriteHandle_SetActiveFlag(sprite, visible);
}

/* Places a marker per kart: this screen's own (with the blinking halo in
 * sprites[1]), other players smaller, CPUs plain; a CPU that has finished is
 * hidden. Outside Yoshi Island only karts on the same map part are shown.
 * Note: SetPath packs kart indices into order[], but this tests order[i]
 * and then reads entry i itself. */
void clCrsDisp::UpdateMarkers() {
    float px = 0.0f;
    float pz = 0.0f;
    PathEntry *e;
    struct {
        int mySegment;
        int showAll;
        int playerId;
    } marker;
    int i;
    int slot;
    int me = GetDisplayBufferIndex();
    marker.mySegment = self->lapSegment;
    if (g_cupId == CUP_YI) {
        marker.showAll = 1;
    } else {
        marker.showAll = 0;
    }
    for (i = 7; i >= 0; i--) {
        if (order[i] == -1) {
            continue;
        }
        e = path->GetEntry(i);
        slot = i + 3;
        marker.playerId = e->kart->slot;
        if (marker.playerId >= 0 && marker.playerId <= 3) {
            if (marker.playerId == me) {
                slot = 2;
                int res = RES_MARKER_SELF;
                if (g_gameMode == GAMEMODE_VS) {
                    res = marker.playerId + RES_MARKER_PLAYER_1;
                }
                SpriteLayer_SetResource(sprites[2], res);
            } else {
                SpriteLayer_SetResource(sprites[slot], marker.playerId + RES_MARKER_PLAYER_1);
                smallMarker[i] = 1;
            }
        } else if (marker.playerId == 4 && e->kart->goalReached == 1) {
            SpriteHandle_SetActiveFlag(sprites[slot], 0);
            continue;
        } else {
            SpriteLayer_SetResource(sprites[slot], RES_MARKER_OTHER);
            SpriteHandle_SetScale(sprites[slot], 1.0f, 1.0f);
            smallMarker[i] = 0;
        }
        float (*m)[4] = e->kart->GetKartRootMtx();
        px = m[0][3];
        pz = m[2][3];
        WorldToMap(&px, &pz);
        SpriteHandle_SetPos(sprites[slot], px, pz);
        SetMarkerVisible(sprites[slot], marker.showAll, marker.mySegment == e->kart->lapSegment);
        if (marker.playerId == me) {
            SpriteHandle_SetCornerAlpha(sprites[1], blink->Value());
            SpriteHandle_SetPos(sprites[1], px, pz);
            SpriteHandle_SetActiveFlag(sprites[1], 1);
        }
    }
}

/* Slides the map in during the countdown, pops it at "GO", and slides it out
 * when hideTimer runs out. Courses with several map parts (Pac-Man long,
 * Rainbow Road) switch picture by the own kart's lapSegment. Once hidden it
 * releases the map picture again on every later frame. */
void clCrsDisp::Update() {
    int res;
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
            slide->Set(-220.0f, 0.0f, 7);
        }
        break;
    case STATE_SLIDE_IN:
        slideX = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_READY;
            slideX = 0.0f;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            zoom->Set(1.0f, 1.2f, 4);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (zoom->Done() && 1.0f == zoom->Value()) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_SLIDE_OUT:
        slideX = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
            for (int i = 0; i < 11; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
                SpriteHandle_RecomputeCull(sprites[i]);
            }
        }
        break;
    case STATE_HIDDEN:
        ReleaseResource(resId);
        switch (CupIndex()) {
        case CUP_PC:
            ReleaseResource(RES_CP_MAP_PL02_2);
            break;
        case CUP_RB:
            ReleaseResource(RES_CP_MAP_RR00);
            break;
        }
        return;
    default:
        return;
    }
    if (hideTimer > 0) {
        hideTimer--;
        if (hideTimer <= 0) {
            hideTimer = 0;
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, -220.0f, 7);
        }
    }
    if (self != 0) {
        int cup = CupIndex();
        int longRound = g_longRoundFlag;
        if (cup == CUP_PC) {
            if (longRound == 1) {
                if (self->lapSegment == 0) {
                    variant = 1;
                    resId = RES_CP_MAP_PL02_1;
                } else {
                    variant = 2;
                    resId = RES_CP_MAP_PL02_2;
                }
            }
        } else if (cup == CUP_RB) {
            if (self->lapSegment == 0) {
                variant = 0;
                resId = RES_CP_MAP_RR00;
            } else if (longRound == 0) {
                variant = 1;
                resId = RES_CP_MAP_RR01;
            } else {
                variant = 2;
                resId = RES_CP_MAP_RR02;
            }
        }
    }
    if (path != 0) {
        int cup = CupIndex();
        int longRound = g_longRoundFlag;
        res = resId;
        if (cup == CUP_PC) {
            if (longRound == 1) {
                Layout();
            }
        } else if (cup == CUP_RB) {
            Layout();
        }
        SpriteHandle_SetPos(sprites[0], x - slideX, y);
        SpriteHandle_SetRot(sprites[0], rotation);
        SpriteLayer_SetResource(sprites[0], res);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        UpdateMarkers();
    }
    blink->Step();
    if (blink->Done()) {
        if (blink->Value() == 0x7F) {
            blink->Set(0x7F, 0xFF, 30);
        } else {
            blink->Set(0xFF, 0x7F, 30);
        }
    }
    zoom->Step();
    ScaleCounter_ContinuePop(zoom);
    float z = zoom->Value();
    for (int i = 0; i < 3; i++) {
        SpriteHandle_SetScale(sprites[i], z, z);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    for (int i = 3; i < 11; i++) {
        float s;
        if (smallMarker[i - 3] == 1) {
            s = 0.7f * zoom->Value();
        } else {
            s = zoom->Value();
        }
        SpriteHandle_SetScale(sprites[i], s, s);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

void clCrsDisp::Draw() {}

void clCrsDisp::Start(int n) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = n + 1;
    }
}

extern "C" {
const Vec2 g_crsDispPosByMode[3] = {
    { 561.0f, 260.0f },
    { 561.0f, 260.0f },
    { 561.0f, 260.0f }
};
const MapInfo kCourseMapInfo[9][3] = {
    {
        { -25.0f, -2.0f, 0.032f, 0.034f, 0.0f },
        { -33.0f, 25.0f, 0.025f, 0.025f, 0.0f },
        { 0.0f, 0.0f, 0.03f, 0.03f, 0.0f },
    },
    {
        { -9.4f, -3.0f, 0.034f, 0.033f, 0.0f },
        { -27.6f, 21.4f, 0.028f, 0.026f, 0.0f },
        { 0.0f, 0.0f, 0.03f, 0.03f, 0.0f },
    },
    {
        { 7.6f, -6.96f, 0.041f, 0.039f, 0.0f },
        { 42.4f, 43.5f, 0.025f, 0.026f, 36.6f },
        { 0.0f, 0.0f, 0.03f, 0.03f, 0.0f },
    },
    {
        { 0.7f, 38.0f, 0.029f, 0.0256f, 0.0f },
        { -33.2f, 24.6f, 0.024f, 0.0214f, 0.0f },
        { 0.0f, 0.0f, 0.03f, 0.03f, 0.0f },
    },
    {
        { 51.02f, 59.7f, 0.0229f, 0.0202f, 0.0f },
        { 92.0f, 65.6f, 0.0261f, 0.0242f, 0.0f },
        { -176.2f, 87.6f, 0.0219f, 0.0211f, 0.0f },
    },
    {
        { -4.48f, -18.3f, 0.029f, 0.026f, 0.0f },
        { -14.8f, 3.48f, 0.025f, 0.0221f, 0.0f },
        { 0.0f, 0.0f, 0.03f, 0.03f, 0.0f },
    },
    {
        { -110.1f, 2.36f, 0.0286f, 0.026f, 0.0f },
        { 117.5f, -45.5f, 0.0223f, 0.02f, 0.0f },
        { 151.8f, -40.7f, 0.0332f, 0.0297f, 0.0f },
    },
    {
        { -39.4f, 88.1f, 0.0104f, 0.009f, 27.38f },
        { 45.2f, 75.9f, 0.011f, 0.01f, -0.08f },
        { 0.0f, 0.0f, 0.03f, 0.03f, 0.0f },
    },
    {
        { -55.28f, 93.2f, 0.024f, 0.023f, 0.0f },
        { -51.7f, 91.0f, 0.0226f, 0.023f, 0.0f },
        { 0.0f, 0.0f, 0.03f, 0.03f, 0.0f }
    },
};
}
