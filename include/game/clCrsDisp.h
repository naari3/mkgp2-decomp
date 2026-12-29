#ifndef GAME_CLCRSDISP_H
#define GAME_CLCRSDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clCrsDisp;

extern "C" {

clCrsDisp *clCrsDisp_Create(int unused, int layer);

}

#include "game/types/Vec2.h"
#include "game/types/clCDispInterface.h"
#include "game/GameIds.h"
#include "game/FlowScene.h"
#include "game/types/KartDriver.h"
#include "game/types/PathEntry.h"
#include "game/types/MapInfo.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/KartItem.h"
#include "game/types/math_fns.h"

/*
 * 0x80218F40..0x80219FF4: course minimap HUD (vtable __vt__9clCrsDisp, base
 * __vt__16clCDispInterface shared with the start countdown in clRaceCountNum.cpp).
 *
 * sprites[0] is the course map, [1] the blinking own-kart ring, [2] the
 * own-kart marker and [3..10] the other karts in path order.
 */

extern "C" {
}

struct PathManager;

extern "C" {
extern const Vec2 g_crsDispPosByMode[3];
extern const MapInfo kCourseMapInfo[][3];
void SpriteHandle_GetResourceSize(int id, float *x, float *y);
}

static inline int CupIndex() {
    int cup;
    if ((cup = g_cupId) >= 9) {
        cup -= 8;
    }
    return cup;
}

struct clCrsDisp : clCDispInterface {
    /* state: the race HUD panel's steps; unlike clRecDisp the pop grows
     * and shrinks in one step */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 1 */
        STATE_POP = 2,
        STATE_SHOWN = 3,
        STATE_SLIDE_OUT = 4,
        STATE_HIDDEN = 5       /* releases its course resources */
    };
    int state;
    int layer;
    int sprites[11];
    int variant;
    int resId;
    int *order;
    PathManager *path;
    KartDriver *self;
    float x;
    float y;
    float rotation;              /* of the map, in radians */
    unsigned char smallMarker[8]; /* another player's marker, drawn at 0.7 */
    std::auto_ptr<clIntCounter> blink;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> zoom;
    float slideX;
    clCrsDisp(int unused, int layer_);
    virtual ~clCrsDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void UpdateMarkers();
    void SetPath(PathManager *pm);
    void Layout() {
        int m = 0;
        if (g_gameMode == GAMEMODE_TA) {
            m = 1;
        } else if (g_gameMode == GAMEMODE_VS) {
            m = 2;
        }
        x = g_crsDispPosByMode[m].x;
        y = g_crsDispPosByMode[m].y;
        rotation = 0.0f;
        float w, h;
        SpriteHandle_GetResourceSize(resId, &w, &h);
    }
    void WorldToMap(float *ppx, float *ppz);
};

#endif /* GAME_CLCRSDISP_H */
