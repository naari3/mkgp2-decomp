/* clCSSceneCourceAdj: 0x8015B70C..0x8015BED4.
 * Deferred generation emits the definitions below in reverse source order.
 * Vtable, base list and RTTI are emitted by MWCC from the real scene class.
 */

#include "game/types/clSceneInterface.h"
#include "game/types/ViewerVec.h"
struct ViewerScene3D {
    virtual ~ViewerScene3D();
    virtual unsigned char IsReady();
    virtual void Draw();
    void *camera;
    char opaque[0x3084 - 8];
    ViewerScene3D(unsigned int);
};
struct ViewerNormal3D { char opaque[0x5c]; ViewerNormal3D(unsigned int, int); };
extern "C" {
void SpriteHandle_ResetAll();
void GXDrawDone();
void Object_DtorWithGXSync(void *, int);
void CObj_DebugVizPathFlush(ViewerScene3D *);
void Object_RenderJObjTree(void *, int);
void SpriteHandle_DrawAllLayersThunk2();
void HSD_StateInvalidate(int);
}
#include "game/Scene_8015B790_private.h"

extern "C" {
void *GetInputManager(); ViewerInput *InputMgr_GetPlayer(void *, int);
extern int g_adjCourse, g_adjAxis, g_adjCourseRepeat, g_adjValueRepeat;
extern float g_adjModelX, g_adjModelZ;
extern ViewerScene3D *g_adjViewerScene;
extern ViewerNormal3D *g_adjViewerModel;
extern ViewerVec g_adjEyePos;
void clCSSceneCourceAdj_LoadViewer(unsigned int, float);
void Draw2D_TextF0(int, float, float, const char *, ...);
void Draw2D_SpriteScaledRotAlpha(void *, float, float, float, float, float, float, int, unsigned int);
void Object_SetJObjPositionX(void *, float);
void Object_SetJObjField40(void *, float);
void HSD_CObjSetEyePosition(void *, const ViewerVec *);
extern const float lbl_806D85E8;
extern const float lbl_806D85EC;
extern const float lbl_806D85F0;
extern const float lbl_806D85F4;
extern const float lbl_806D85F8;
extern const float lbl_806D85FC;
extern const float lbl_806D8600;
extern const float lbl_806D8604;
extern const float lbl_806D860C;
extern const float lbl_806D8610;
extern const float lbl_806D8618;
extern const float lbl_806D8620;
extern const float lbl_806D8628;
extern const float lbl_806D862C;
extern const float lbl_806D8630;
extern const float lbl_806D8634;
extern const float lbl_806D8638;
extern const char lbl_806D8608[4];
extern const char lbl_806D8614[4];
extern const char lbl_806D861C[4];
extern const char lbl_806D8624[4];
}
// The viewer owns this shared filename, model and adjustment-step pool.
static const char lbl_80367F68[] = "MR_highway_short_A.dat";
static const char lbl_80367F80[] = "MR_highway_long_A.dat";
static const char lbl_80367F98[] = "DK_jungle_short_a.dat";
static const char lbl_80367FB0[] = "DK_jungle_long_a.dat";
static const char lbl_80367FC8[] = "WC_dcity_short_A.dat";
static const char lbl_80367FE0[] = "WC_dcity_long_A.dat";
static const char lbl_80367FF4[] = "PC_land_short_a.dat";
static const char lbl_80368008[] = "PC_land_long_a.dat";
static const char lbl_8036801C[] = "KP_castle_ground_A.dat";
static const char lbl_80368034[] = "KP_castle_ground_B.dat";
static const char lbl_8036804C[] = "RB_road_short_a.dat";
static const char lbl_80368060[] = "RB_road_long_a.dat";
extern "C" const ModelEntry g_adjCourseModels[14] = {
    {lbl_80367F68, 10000.0f, 57, 1.0f, -25.0f, -2.0f, 0.032f, 0.034f, 0.0f},
    {lbl_80367F80, 13000.0f, 56, 0.75f, -33.0f, 25.0f, 0.025f, 0.025f, 0.0f},
    {lbl_80367F98, 7000.0f, 59, 0.8f, -15.0f, 3.0f, 0.033f, 0.033f, 0.0f},
    {lbl_80367FB0, 13000.0f, 58, 0.75f, 18.0f, 38.0f, 0.024f, 0.024f, 40.0f},
    {lbl_80367FC8, 17000.0f, 61, 0.7f, -18.0f, 43.0f, 0.024f, 0.024f, 0.0f},
    {lbl_80367FE0, 20000.0f, 60, 0.7f, -63.0f, 37.0f, 0.023f, 0.023f, 0.0f},
    {lbl_80367FF4, 22000.0f, 64, 0.7f, 11.0f, 74.0f, 0.021f, 0.021f, 0.0f},
    {lbl_80368008, 22000.0f, 62, 0.7f, 57.0f, 53.0f, 0.022f, 0.022f, 0.0f},
    {lbl_80368008, 22000.0f, 63, 0.7f, -178.0f, 73.0f, 0.019f, 0.019f, 0.0f},
    {lbl_8036801C, 10000.0f, 66, 1.0f, -20.0f, -7.0f, 0.024f, 0.024f, 0.0f},
    {lbl_80368034, 15000.0f, 65, 0.75f, -18.0f, 16.0f, 0.023f, 0.022f, 0.0f},
    {lbl_8036804C, 15000.0f, 67, 0.7f, -79.0f, 1.0f, 0.019f, 0.019f, 0.0f},
    {lbl_8036804C, 18000.0f, 69, 0.7f, 49.0f, -38.0f, 0.019f, 0.019f, 0.0f},
    {lbl_80368060, 18000.0f, 68, 0.7f, 110.0f, -38.0f, 0.025f, 0.025f, 0.0f},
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
        clCSSceneCourceAdj_LoadViewer((unsigned int)g_adjCourseModels[0].res, g_adjCourseModels[0].scale);
        g_adjModelZ = g_adjModelX = 0.0f;
    }
};
extern "C" clCSSceneCourceAdj *clCSSceneCourceAdj_Create() { return new clCSSceneCourceAdj; }
void clCSSceneCourceAdj::Destroy() { delete this; }
extern "C" {

extern float Scene_8015BCC4_bss_806D1590;
extern const float lbl_806D8648;
void GXDrawDone();
void Object_DtorWithGXSync(void *, int);
void HSD_CObjSetEyePosition(void *, const ViewerVec *);
void HSD_CObjSetInterest(void *, const ViewerVec *);
void HSD_CObjSetRoll(void *, float);
float HSD_CObjGetFov(void *);
}

extern "C" void clCSSceneCourceAdj_LoadViewer(unsigned int resId, float scale) {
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
        g_adjViewerScene = new ViewerScene3D(resId);
        g_adjViewerModel = new ViewerNormal3D(resId, 0);

        if (!g_adjViewerScene || !g_adjViewerModel) return;
        g_adjEyePos.x = lbl_806D85EC;
        g_adjEyePos.y = scale;
        g_adjEyePos.z = lbl_806D85EC;
        void *camera = g_adjViewerScene->camera;
        if (camera) {
            ViewerVec interest;
            interest.x = lbl_806D85EC;
            interest.y = lbl_806D85EC;
            interest.z = lbl_806D85EC;
            HSD_CObjSetEyePosition(camera, &g_adjEyePos);
            HSD_CObjSetInterest(camera, &interest);
            HSD_CObjSetRoll(camera, lbl_806D8648);
            Scene_8015BCC4_bss_806D1590 = HSD_CObjGetFov(camera);
        }
    }
}

clCSSceneCourceAdj::~clCSSceneCourceAdj() {
    GXDrawDone();
    if (g_adjViewerScene) { delete g_adjViewerScene; g_adjViewerScene = 0; }
    if (g_adjViewerModel) { Object_DtorWithGXSync(g_adjViewerModel, 1); g_adjViewerModel = 0; }
    SpriteHandle_ResetAll();
}

static inline float ViewerMul(float a, float b) { return a * b; }
void clCSSceneCourceAdj::Update() {
    if (InputMgr_GetPlayer(GetInputManager(),0)->right() > lbl_806D85E8) {
        if (g_adjCourseRepeat < 0) g_adjCourseRepeat = 0;
        else if (++g_adjCourseRepeat > 20) g_adjCourseRepeat = 18;
    } else if (InputMgr_GetPlayer(GetInputManager(),0)->left() > lbl_806D85E8) {
        if (g_adjCourseRepeat > 0) g_adjCourseRepeat = 0;
        else if (--g_adjCourseRepeat < -20) g_adjCourseRepeat = -18;
    } else g_adjCourseRepeat = 0;
    int selected = g_adjCourse;
    if (g_adjCourseRepeat == 1) { if (++selected >= 14) selected = 0; }
    if (g_adjCourseRepeat == -1) { if (--selected < 0) selected = 13; }
    if (g_adjCourse != selected) {
        g_adjCourse = selected;
        const ModelEntry *models = g_adjCourseModels;
        clCSSceneCourceAdj_LoadViewer((unsigned int)models[selected].res, models[selected].scale);
        g_adjModelX = lbl_806D85EC;
        g_adjModelZ = lbl_806D85EC;
        return;
    }
    if (InputMgr_GetPlayer(GetInputManager(),0)->pressed(0x400)) {
        if (++g_adjAxis >= 3) g_adjAxis = 0;
    } else {
        float axis = InputMgr_GetPlayer(GetInputManager(),0)->axis();
        if (axis > lbl_806D85F0) {
            if (g_adjValueRepeat < 0) g_adjValueRepeat = 0;
            else if (++g_adjValueRepeat > 20) g_adjValueRepeat = 18;
        } else if (axis < lbl_806D85F4) {
            if (g_adjValueRepeat > 0) g_adjValueRepeat = 0;
            else if (--g_adjValueRepeat < -20) g_adjValueRepeat = -18;
        } else g_adjValueRepeat = 0;
    }
    float step = lbl_806D85EC;
    if (g_adjValueRepeat == 1 || g_adjValueRepeat == 20) { const float *steps = viewerSteps; step = steps[g_adjAxis]; }
    if (g_adjValueRepeat == -1 || g_adjValueRepeat == -20) { const float *steps = viewerSteps; step = -steps[g_adjAxis]; }
    if (InputMgr_GetPlayer(GetInputManager(),0)->held(0x2000)) step = ViewerMul(step, lbl_806D85F8);
    if (lbl_806D85EC != step) {
        switch (g_adjAxis) {
        case 0: g_adjModelX += step; break;
        case 1: g_adjModelZ += step; break;
        case 2: g_adjEyePos.y += step; break;
        }
    }
    Draw2D_TextF0(1, lbl_806D85FC, lbl_806D8604 * (g_adjAxis + 1) + lbl_806D8600, lbl_806D8608);
    Draw2D_TextF0(1, lbl_806D85FC, lbl_806D8600, "COURCE %03d", g_adjCourse);
    Draw2D_TextF0(1, lbl_806D860C, lbl_806D8610, lbl_806D8614);
    Draw2D_TextF0(1, lbl_806D860C, lbl_806D8618, lbl_806D861C);
    Draw2D_TextF0(1, lbl_806D860C, lbl_806D8620, lbl_806D8624);
    if (!g_adjViewerScene || !g_adjViewerModel) return;
    {
        Object_SetJObjPositionX(g_adjViewerModel, g_adjModelX);
        Object_SetJObjField40(g_adjViewerModel, g_adjModelZ);
        /* fakematch (hand): natural code is `entry = &g_adjCourseModels[g_adjCourse]`.
           The target keeps the scaled index in the entry register and adds the
           table base to it, so the offset has to be a named value first. */
        int off = g_adjCourse * 36;
        off += (int)g_adjCourseModels;
        const ModelEntry *entry = (const ModelEntry *)off;
        float size = lbl_806D8628 * entry->iconScale;
        Draw2D_SpriteScaledRotAlpha(0, lbl_806D862C, lbl_806D8630, size, size, lbl_806D8634 * -entry->iconY, lbl_806D8638, entry->icon, 0);
        void *camera = g_adjViewerScene->camera;
        if (camera) HSD_CObjSetEyePosition(camera, &g_adjEyePos);
    }
}

void clCSSceneCourceAdj::Draw() {
    if (g_adjViewerScene != 0 && g_adjViewerModel != 0) {
        if (g_adjViewerScene->IsReady() == 1) {
            CObj_DebugVizPathFlush(g_adjViewerScene);
            Object_RenderJObjTree(g_adjViewerModel, 7);
            g_adjViewerScene->Draw();
        }
    }
    SpriteHandle_DrawAllLayersThunk2();
    HSD_StateInvalidate(-1);
}
