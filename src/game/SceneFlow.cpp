/*
 * SceneFlow cleanup state helpers @ 0x8003B2D8 - 0x8003B314.
 *
 * The cleanup list consists of the two sentinel nodes in BSS.
 */

struct SceneCleanupNode {
    SceneCleanupNode *next;
    SceneCleanupNode *prev;
    char _pad8[0xC]; /* the rest of a 0x14-byte node; nothing here uses it */
};

SceneCleanupNode g_sceneCleanupHead;
SceneCleanupNode g_sceneCleanupTail;
int g_sceneFlowCleanupTag;
#include "game/PathManager.h"
#include "game/SceneFlow.h"

/* Set while clCSScenePlayDemo runs its attract race. PathManager then keeps
 * re-ranking karts that have already reached the goal. */
extern "C" void SceneFlow_SetPlayDemoActive(unsigned char flag) {
    g_playDemoActive = flag;
}

/* Links the two sentinels to each other: an empty list. Only these
 * helpers touch the list; nothing adds a node between them. */
void SceneFlow_InitCleanupList() {
    SceneCleanupNode *first = &g_sceneCleanupHead;
    SceneCleanupNode *last = &g_sceneCleanupTail;

    first->next = 0;
    first->prev = last;
    last->next = first;
    last->prev = 0;
}

void SceneFlow_SetCleanupTag(int tag) {
    g_sceneFlowCleanupTag = tag;
}

extern "C" int SceneFlow_DefaultGetZero(int unused) {
    return 0;
}
