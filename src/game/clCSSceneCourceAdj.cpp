/* clCSSceneCourceAdj (0x8015B70C..0x8015BED4, "COURCE" on screen): a debug
 * scene that shows each course model (g_adjCourseModels) from above with its
 * course map sprite laid over it at 40 % alpha, for lining the two up: the
 * model's X and Z and the camera height (X, Y, H on screen) move with the
 * wheel, the cancel button picks which one, and the item button held makes steps ten
 * times larger. Deferred generation emits
 * the definitions below in reverse source order. */

#include "game/DegToRad.h"
#include "game/InputButtons.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/clSceneInterface.h"
#include "game/types/Vec.h"
#include "game/types/clCamera.h"
#include "game/types/clNormal3D.h"
#include "game/SpriteHandle.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/state.h"
#include "game/InputMgr.h"
#include "sysdolphin/baselib/cobj.h"
#include "game/types/clInputInterface.h"

/* game/clCSSceneCourceAdj.cpp, the debug course / course map alignment viewer. */
/* One course of the viewer: its model and scale, and the course map sprite
 * drawn over it (sprite id, scale, angle in degrees). The viewer never reads
 * unused10; by its values it is an offset (x, z) and a scale (x, z). */
struct CourseAdjModelEntry {
    const char *res;
    float scale;
    int icon;
    float iconScale;
    float unused10[4];
    float iconAngle;
};

extern "C" {
#include <dolphin/gx/GXManage.h>

struct InputManager;
clCamera *g_adjViewerScene;
clNormal3D *g_adjViewerModel;
float g_courseAdjFov;
int g_adjCourse;
int g_adjAxis;
int g_adjCourseRepeat;
int g_adjValueRepeat;
float g_adjModelX;
float g_adjModelZ;
Vec g_adjEyePos;
void clCSSceneCourceAdj_LoadViewer(const char *, float);
}
// The viewer owns this shared course-model and adjustment-step table.
extern "C" const CourseAdjModelEntry g_adjCourseModels[14] = {
    {"MR_highway_short_A.dat", 10000.0f, 57, 1.0f, -25.0f, -2.0f, 0.032f, 0.034f, 0.0f},
    {"MR_highway_long_A.dat", 13000.0f, 56, 0.75f, -33.0f, 25.0f, 0.025f, 0.025f, 0.0f},
    {"DK_jungle_short_a.dat", 7000.0f, 59, 0.8f, -15.0f, 3.0f, 0.033f, 0.033f, 0.0f},
    {"DK_jungle_long_a.dat", 13000.0f, 58, 0.75f, 18.0f, 38.0f, 0.024f, 0.024f, 40.0f},
    {"WC_dcity_short_A.dat", 17000.0f, 61, 0.7f, -18.0f, 43.0f, 0.024f, 0.024f, 0.0f},
    {"WC_dcity_long_A.dat", 20000.0f, 60, 0.7f, -63.0f, 37.0f, 0.023f, 0.023f, 0.0f},
    {"PC_land_short_a.dat", 22000.0f, 64, 0.7f, 11.0f, 74.0f, 0.021f, 0.021f, 0.0f},
    {"PC_land_long_a.dat", 22000.0f, 62, 0.7f, 57.0f, 53.0f, 0.022f, 0.022f, 0.0f},
    {"PC_land_long_a.dat", 22000.0f, 63, 0.7f, -178.0f, 73.0f, 0.019f, 0.019f, 0.0f},
    {"KP_castle_ground_A.dat", 10000.0f, 66, 1.0f, -20.0f, -7.0f, 0.024f, 0.024f, 0.0f},
    {"KP_castle_ground_B.dat", 15000.0f, 65, 0.75f, -18.0f, 16.0f, 0.023f, 0.022f, 0.0f},
    {"RB_road_short_a.dat", 15000.0f, 67, 0.7f, -79.0f, 1.0f, 0.019f, 0.019f, 0.0f},
    {"RB_road_short_a.dat", 18000.0f, 69, 0.7f, 49.0f, -38.0f, 0.019f, 0.019f, 0.0f},
    {"RB_road_long_a.dat", 18000.0f, 68, 0.7f, 110.0f, -38.0f, 0.025f, 0.025f, 0.0f},
};
static const float viewerSteps[3] = {10.0f, 10.0f, 10.0f};

struct clCSSceneCourceAdj : clSceneInterface {
    virtual ~clCSSceneCourceAdj();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    clCSSceneCourceAdj() {
        SpriteHandle_ResetAll();
        g_adjCourse = 0;
        g_adjAxis = 0;
        g_adjCourseRepeat = 0;
        g_adjValueRepeat = 0;
        clCSSceneCourceAdj_LoadViewer(g_adjCourseModels[0].res, g_adjCourseModels[0].scale);
        g_adjModelZ = g_adjModelX = 0.0f;
    }
};
extern "C" clSceneInterface *clCSSceneCourceAdj_Create() { return new clCSSceneCourceAdj; }
void clCSSceneCourceAdj::Destroy() {
    delete this;
}

/* Replaces the viewed course with resId (none frees it): its scene and
 * model, the camera looking straight down from height scale, turned 90
 * degrees, and its field of view saved. */
extern "C" void clCSSceneCourceAdj_LoadViewer(const char *resId, float scale) {
    GXDrawDone();
    if (g_adjViewerScene) {
        delete g_adjViewerScene;
        g_adjViewerScene = 0;
    }
    if (g_adjViewerModel) {
        delete g_adjViewerModel;
        g_adjViewerModel = 0;
    }
    if (resId) {
        g_adjViewerScene = new clCamera(resId);
        g_adjViewerModel = new clNormal3D(resId, 0);

        if (!g_adjViewerScene || !g_adjViewerModel) {
            return;
        }
        Vec eye;
        eye.x = 0.0f;
        eye.y = scale;
        eye.z = 0.0f;
        g_adjEyePos = eye;
        HSD_CObj *camera = g_adjViewerScene->cobj;
        if (camera) {
            Vec interest;
            interest.x = 0.0f;
            interest.y = 0.0f;
            interest.z = 0.0f;
            HSD_CObjSetEyePosition(camera, &g_adjEyePos);
            HSD_CObjSetInterest(camera, &interest);
            HSD_CObjSetRoll(camera, MTXDegToRad(90.0f));
            g_courseAdjFov = HSD_CObjGetFov(camera);
        }
    }
}

clCSSceneCourceAdj::~clCSSceneCourceAdj() {
    GXDrawDone();
    if (g_adjViewerScene) {
        delete g_adjViewerScene;
        g_adjViewerScene = 0;
    }
    if (g_adjViewerModel) {
        delete g_adjViewerModel;
        g_adjViewerModel = 0;
    }
    SpriteHandle_ResetAll();
}

/* The pedal and brake step to the next or previous of the 14 courses, one
 * per press, and load its model at offset 0. Otherwise the cancel button picks
 * the value and the wheel steps it once, then every third frame after 20
 * frames held. Then prints the values. */
void clCSSceneCourceAdj::Update() {
    if (GetInputManager()->GetPlayer(0)->GetAccelerator() > 0.7f) {
        if (g_adjCourseRepeat < 0) {
            g_adjCourseRepeat = 0;
        } else if (++g_adjCourseRepeat > 20) {
            g_adjCourseRepeat = 18;
        }
    } else if (GetInputManager()->GetPlayer(0)->GetBrake() > 0.7f) {
        if (g_adjCourseRepeat > 0) {
            g_adjCourseRepeat = 0;
        } else if (--g_adjCourseRepeat < -20) {
            g_adjCourseRepeat = -18;
        }
    } else {
        g_adjCourseRepeat = 0;
    }
    int selected = g_adjCourse;
    if (g_adjCourseRepeat == 1) {
        if (++selected >= 14) {
            selected = 0;
        }
    }
    if (g_adjCourseRepeat == -1) {
        if (--selected < 0) {
            selected = 13;
        }
    }
    if (g_adjCourse != selected) {
        g_adjCourse = selected;
        clCSSceneCourceAdj_LoadViewer(g_adjCourseModels[selected].res, g_adjCourseModels[selected].scale);
        g_adjModelX = 0.0f;
        g_adjModelZ = 0.0f;
        return;
    }
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL)) {
        if (++g_adjAxis >= 3) {
            g_adjAxis = 0;
        }
    } else {
        float axis = GetInputManager()->GetPlayer(0)->GetSteering();
        if (axis > 0.2f) {
            if (g_adjValueRepeat < 0) {
                g_adjValueRepeat = 0;
            } else if (++g_adjValueRepeat > 20) {
                g_adjValueRepeat = 18;
            }
        } else if (axis < (-0.2f)) {
            if (g_adjValueRepeat > 0) {
                g_adjValueRepeat = 0;
            } else if (--g_adjValueRepeat < -20) {
                g_adjValueRepeat = -18;
            }
        } else {
            g_adjValueRepeat = 0;
        }
    }
    float step = 0.0f;
    if (g_adjValueRepeat == 1 || g_adjValueRepeat == 20) {
        step = viewerSteps[g_adjAxis];
    }
    if (g_adjValueRepeat == -1 || g_adjValueRepeat == -20) {
        step = -viewerSteps[g_adjAxis];
    }
    if (GetInputManager()->GetPlayer(0)->IsHeld(INPUT_ITEM)) {
        step *= 10.0f;
    }
    if (0.0f != step) {
        switch (g_adjAxis) {
        case 0:
            g_adjModelX += step;
            break;
        case 1:
            g_adjModelZ += step;
            break;
        case 2:
            g_adjEyePos.y += step;
            break;
        }
    }
    Draw2D_TextF0(1, 30.0f, 16.0f * (g_adjAxis + 1) + 60.0f, ">");
    Draw2D_TextF0(1, 30.0f, 60.0f, "COURCE %03d", g_adjCourse);
    Draw2D_TextF0(1, 50.0f, 76.0f, "X");
    Draw2D_TextF0(1, 50.0f, 92.0f, "Y");
    Draw2D_TextF0(1, 50.0f, 108.0f, "H");
    if (!g_adjViewerScene || !g_adjViewerModel) {
        return;
    }
    {
        g_adjViewerModel->SetJObjPositionX(g_adjModelX);
        g_adjViewerModel->SetJObjPositionZ(g_adjModelZ);
        Draw2D_SpriteScaledRotAlpha(0, 320.0f, 240.0f, 2.0f * g_adjCourseModels[g_adjCourse].iconScale,
                                    2.0f * g_adjCourseModels[g_adjCourse].iconScale,
                                    MTXDegToRad(-g_adjCourseModels[g_adjCourse].iconAngle), 0.4f,
                                    g_adjCourseModels[g_adjCourse].icon, 0);
        HSD_CObj *camera = g_adjViewerScene->cobj;
        if (camera) {
            HSD_CObjSetEyePosition(camera, &g_adjEyePos);
        }
    }
}

/* The course model being adjusted, then the sprites. */
void clCSSceneCourceAdj::Draw() {
    if (g_adjViewerScene != 0 && g_adjViewerModel != 0) {
        if (g_adjViewerScene->Ready() == 1) {
            g_adjViewerScene->DebugFlush();
            g_adjViewerModel->RenderJObjTree(7);
            g_adjViewerScene->Render();
        }
    }
    SpriteHandle_DrawAllLayersThunk2();
    HSD_StateInvalidate(HSD_STATE_ALL);
}
