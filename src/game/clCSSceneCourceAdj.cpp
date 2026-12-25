/* clCSSceneCourceAdj: 0x8015B70C..0x8015BED4.
 * Deferred generation emits the definitions below in reverse source order.
 * Vtable, base list and RTTI are emitted by MWCC from the real scene class.
 */

#include "game/misc3d/Draw2D.h"
#include "game/types/clSceneInterface.h"
#include "game/types/ViewerVec.h"
#include "game/types/clCamera.h"
#include "game/types/clNormal3D.h"
extern "C" {
#include "game/SpriteHandle.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void GXDrawDone();
#include "game/clNormal3D.h"
/* sysdolphin state functions: no header in include/ declares them */
void HSD_StateInvalidate(int);
}
#include "game/Scene_8015B790_private.h"

extern "C" {
struct InputManager;
#include "game/InputMgr.h"
clCamera *g_adjViewerScene;
clNormal3D *g_adjViewerModel;
float g_courseAdjFov;
int g_adjCourse;
int g_adjAxis;
int g_adjCourseRepeat;
int g_adjValueRepeat;
float g_adjModelX;
float g_adjModelZ;
ViewerVec g_adjEyePos;
void clCSSceneCourceAdj_LoadViewer(const char *, float);
#include "sysdolphin/baselib/cobj.h"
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
extern "C" clCSSceneCourceAdj *clCSSceneCourceAdj_Create() { return new clCSSceneCourceAdj; }
void clCSSceneCourceAdj::Destroy() { delete this; }
extern "C" {

/* baselib/cobj.h does not declare HSD_CObjSetRoll */
void HSD_CObjSetRoll(void *, float);
}

extern "C" void clCSSceneCourceAdj_LoadViewer(const char *resId, float scale) {
    GXDrawDone();
    if (g_adjViewerScene) {
        delete g_adjViewerScene;
        g_adjViewerScene = 0;
    }
    if (g_adjViewerModel) {
        Object_DtorWithGXSync(g_adjViewerModel, 1);
        g_adjViewerModel = 0;
    }
    if (resId) {
        g_adjViewerScene = new clCamera(resId);
        g_adjViewerModel = new clNormal3D(resId, 0);

        if (!g_adjViewerScene || !g_adjViewerModel) return;
        ViewerVec eye;
        eye.x = 0.0f;
        eye.y = scale;
        eye.z = 0.0f;
        g_adjEyePos = eye;
        void *camera = g_adjViewerScene->cobj;
        if (camera) {
            ViewerVec interest;
            interest.x = 0.0f;
            interest.y = 0.0f;
            interest.z = 0.0f;
            HSD_CObjSetEyePosition(camera, &g_adjEyePos);
            HSD_CObjSetInterest(camera, &interest);
            HSD_CObjSetRoll(camera, 1.5707964f);
            g_courseAdjFov = HSD_CObjGetFov(camera);
        }
    }
}

clCSSceneCourceAdj::~clCSSceneCourceAdj() {
    GXDrawDone();
    if (g_adjViewerScene) { delete g_adjViewerScene; g_adjViewerScene = 0; }
    if (g_adjViewerModel) { Object_DtorWithGXSync(g_adjViewerModel, 1); g_adjViewerModel = 0; }
    SpriteHandle_ResetAll();
}

void clCSSceneCourceAdj::Update() {
    if (InputMgr_GetPlayer(GetInputManager(),0)->GetAccelerator() > 0.7f) {
        if (g_adjCourseRepeat < 0) g_adjCourseRepeat = 0;
        else if (++g_adjCourseRepeat > 20) g_adjCourseRepeat = 18;
    } else if (InputMgr_GetPlayer(GetInputManager(),0)->GetBrake() > 0.7f) {
        if (g_adjCourseRepeat > 0) g_adjCourseRepeat = 0;
        else if (--g_adjCourseRepeat < -20) g_adjCourseRepeat = -18;
    } else g_adjCourseRepeat = 0;
    int selected = g_adjCourse;
    if (g_adjCourseRepeat == 1) { if (++selected >= 14) selected = 0; }
    if (g_adjCourseRepeat == -1) { if (--selected < 0) selected = 13; }
    if (g_adjCourse != selected) {
        g_adjCourse = selected;
        const CourseAdjModelEntry *models = g_adjCourseModels;
        clCSSceneCourceAdj_LoadViewer(models[selected].res, models[selected].scale);
        g_adjModelX = 0.0f;
        g_adjModelZ = 0.0f;
        return;
    }
    if (InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x400)) {
        if (++g_adjAxis >= 3) g_adjAxis = 0;
    } else {
        float axis = InputMgr_GetPlayer(GetInputManager(),0)->GetSteering();
        if (axis > 0.2f) {
            if (g_adjValueRepeat < 0) g_adjValueRepeat = 0;
            else if (++g_adjValueRepeat > 20) g_adjValueRepeat = 18;
        } else if (axis < (-0.2f)) {
            if (g_adjValueRepeat > 0) g_adjValueRepeat = 0;
            else if (--g_adjValueRepeat < -20) g_adjValueRepeat = -18;
        } else g_adjValueRepeat = 0;
    }
    float step = 0.0f;
    if (g_adjValueRepeat == 1 || g_adjValueRepeat == 20) { const float *steps = viewerSteps; step = steps[g_adjAxis]; }
    if (g_adjValueRepeat == -1 || g_adjValueRepeat == -20) { const float *steps = viewerSteps; step = -steps[g_adjAxis]; }
    if (InputMgr_GetPlayer(GetInputManager(),0)->IsHeld(0x2000)) step *= 10.0f;
    if (0.0f != step) {
        switch (g_adjAxis) {
        case 0: g_adjModelX += step; break;
        case 1: g_adjModelZ += step; break;
        case 2: g_adjEyePos.y += step; break;
        }
    }
    Draw2D_TextF0(1, 30.0f, 16.0f * (g_adjAxis + 1) + 60.0f, ">");
    Draw2D_TextF0(1, 30.0f, 60.0f, "COURCE %03d", g_adjCourse);
    Draw2D_TextF0(1, 50.0f, 76.0f, "X");
    Draw2D_TextF0(1, 50.0f, 92.0f, "Y");
    Draw2D_TextF0(1, 50.0f, 108.0f, "H");
    if (!g_adjViewerScene || !g_adjViewerModel) return;
    {
        g_adjViewerModel->SetJObjPositionX(g_adjModelX);
        g_adjViewerModel->SetJObjPositionZ(g_adjModelZ);
        /* fakematch (hand): natural code is `entry = &g_adjCourseModels[g_adjCourse]`.
           The target keeps the scaled index in the entry register and adds the
           table base to it, so the offset has to be a named value first.
           Tried 12-23, all with the same two registers swapped (index in r0,
           base in r4; 4 words): the pointer as above, a reference, the table
           through a local `models`, the index through a local, direct
           `g_adjCourseModels[g_adjCourse].x` three times, `entry = table;
           entry += index;` and `index + table`.
           12-24 (lane 3), same swap: `models` declared once at the top of
           Update and assigned in both blocks, two inline accessors
           (table, then &table[i]), `entry` declared at the top.
           12-25, still different: the index cast to unsigned, long or short,
           `g_adjCourse[g_adjCourseModels]`, one inline accessor (by value,
           by const reference, returning a pointer or a reference, taking
           the table), a non-const entry or table, one-element rows.
           12-25 (lane 1): g_adjCourse declared long, unsigned int or short.
           12-25 (fable thread), same swap: the drawing in an inline taking the
           entry, the index or its three fields, a table class with operator[],
           byte arithmetic in one expression in either order; the index, the
           table or the entry as a local assigned twice, and the size computed
           in two steps or by an inline (2750 forms).
           12-25 14:50Z: the table defined behind the function, the entry
           copied by value, the first field read through the index and the
           rest through the pointer (what amnet.c needed). The PCode: here the
           table address is formed in the entry's register and the index is
           added; the target forms `index * 36` there. */
        int off = g_adjCourse * 36;
        off += (int)g_adjCourseModels;
        const CourseAdjModelEntry *entry = (const CourseAdjModelEntry *)off;
        float size = 2.0f * entry->iconScale;
        Draw2D_SpriteScaledRotAlpha(0, 320.0f, 240.0f, size, size, 0.017453292f * -entry->iconY, 0.4f, entry->icon, 0);
        void *camera = g_adjViewerScene->cobj;
        if (camera) HSD_CObjSetEyePosition(camera, &g_adjEyePos);
    }
}

void clCSSceneCourceAdj::Draw() {
    if (g_adjViewerScene != 0 && g_adjViewerModel != 0) {
        if (g_adjViewerScene->Ready() == 1) {
            g_adjViewerScene->DebugFlush();
            Object_RenderJObjTree(g_adjViewerModel, 7);
            g_adjViewerScene->Render();
        }
    }
    SpriteHandle_DrawAllLayersThunk2();
    HSD_StateInvalidate(-1);
}
