#ifndef MAPOBJECT17B_DEBUG_PRIVATE_H
#define MAPOBJECT17B_DEBUG_PRIVATE_H

#include "game/mapobject/mapobject.h"
#include "game/FlowScene.h"

/* Virtual input view: axis slots 0x10/0x14 return floats here. */
#include "game/types/clInputInterface.h"

struct MapDebugCamera : VObject {
    virtual ~MapDebugCamera();
    void *cobj;
    virtual unsigned char Begin();
    virtual void End();
};

/* One node of the map debug path editor (0x38 bytes): four control points,
 * the selected one, and the next node. */
struct clPathNode {
    Vec3f points[4];
    int index;
    clPathNode *next;

    clPathNode() {
        next = 0;
        points[0].x = 0.0f;
        points[0].y = 0.0f;
        points[0].z = 0.0f;
        points[1].x = 0.0f;
        points[1].y = 0.0f;
        points[1].z = 0.0f;
        points[2].x = 0.0f;
        points[2].y = 0.0f;
        points[2].z = 0.0f;
        points[3].x = 0.0f;
        points[3].y = 0.0f;
        points[3].z = 0.0f;
        index = 0;
    }
    ~clPathNode() {}
    void Append(clPathNode *n); /* clPathNode_Append */
};

extern "C" {
extern MapDebugCamera *g_miyazakiViewerCamera;
extern clNormal3D *g_miyazakiViewerModel;
extern unsigned int g_miyazakiViewerMode;
extern int g_miyazakiViewerTool, g_miyazakiViewerPopupKind, g_miyazakiViewerFilter;
extern int g_miyazakiAccelHeldFrames, g_miyazakiBrakeHeldFrames;
extern clPathNode *g_miyazakiPathHead, *g_miyazakiPathCurrent;
extern Vec3f g_miyazakiViewerEye, g_miyazakiViewerDir;
extern const char lbl_80376220[];
extern bool g_miyazakiViewerDrawNormals;
extern unsigned char lbl_806CFB85, g_dbgMenuActive;
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
unsigned char MiyazakiConsole_AddPathNode();
void HSD_CObjSetEyePosition(void *, const Vec3f *);
void HSD_CObjSetInterest(void *, const Vec3f *);
extern const float lbl_806D9188, lbl_806D918C, lbl_806D9190;
extern const float lbl_806D91A8, lbl_806D91AC;
extern const char lbl_806D9194[5], lbl_806D919C[6], lbl_806D91A4[4];
}

static inline void MapDebugRemoveNode(clPathNode *node) {
    if (node == 0) return;
    clPathNode *prev = g_miyazakiPathHead;
    if (node == prev) {
        g_miyazakiPathHead = node->next;
        delete node;
        g_miyazakiPathCurrent = g_miyazakiPathHead;
        return;
    }
    while (prev->next) {
        clPathNode *p = prev->next;
        if (p == node) {
            clPathNode *next = p->next;
            delete p;
            prev->next = next;
            g_miyazakiPathCurrent = prev;
            return;
        }
        prev = p;
    }
}

static inline void MapDebugSelectStart() {
    clPathNode *node = g_miyazakiPathCurrent;
    if (node) {
        node->index = 0;
        g_miyazakiViewerEye.x = node->points[0].x;
        g_miyazakiViewerEye.z = node->points[0].z;
    }
}

static inline void MapDebugMoveCamera(clInputInterface *input) {
    float axis = input->GetSteering();
    if (axis > lbl_806D9188 || axis < lbl_806D918C) {
        if (g_miyazakiViewerMode == 1) g_miyazakiViewerEye.x += lbl_806D9190 * axis;
        else g_miyazakiViewerEye.x += lbl_806D9190 * axis;
    }
    axis = input->GetDefaultFloat();
    if (axis > lbl_806D9188 || axis < lbl_806D918C) {
        if (g_miyazakiViewerMode == 1) g_miyazakiViewerEye.z -= lbl_806D9190 * axis;
        else g_miyazakiViewerEye.y += lbl_806D9190 * axis;
    }
}

#endif
