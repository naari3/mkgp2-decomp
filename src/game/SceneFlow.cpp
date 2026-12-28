/*
 * SceneFlow cleanup state helpers @ 0x8003B2D8 - 0x8003B314.
 *
 * The cleanup list consists of the two sentinel nodes in BSS.
 */

typedef struct SceneCleanupNode {
    struct SceneCleanupNode *next;
    struct SceneCleanupNode *prev;
    char _pad8[0xC];
} SceneCleanupNode;

SceneCleanupNode g_sceneCleanupHead;
SceneCleanupNode g_sceneCleanupTail;
int g_sceneFlowCleanupTag;
#include "game/PathManager.h"
#include "game/SceneFlow.h"

extern "C" int SceneFlow_DefaultGetZero(int unused) {
    return 0;
}

void SceneFlow_SetCleanupTag(int tag) {
    g_sceneFlowCleanupTag = tag;
}

void SceneFlow_InitCleanupList(void) {
    SceneCleanupNode *first = &g_sceneCleanupHead;
    SceneCleanupNode *last = &g_sceneCleanupTail;

    first->next = 0;
    first->prev = last;
    last->next = first;
    last->prev = 0;
}

/* Set while clCSScenePlayDemo runs its attract race. PathManager then keeps
 * re-ranking karts that have already reached the goal. */
extern "C" void SceneFlow_SetPlayDemoActive(unsigned char flag) {
    g_playDemoActive = flag;
}
