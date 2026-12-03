#ifndef FLOW_DISPATCHER_PRIVATE_H
#define FLOW_DISPATCHER_PRIVATE_H
#include "game/types/FlowDispatcher.h"
extern "C" {
extern char lbl_802E89A0[];
extern const char lbl_806D2264[4];
void DebugPrintf(const char *, ...);
void SpriteHandlePool_GC();
void SpriteHandle_ResetAll();
void SceneFlow_DefaultGetZero(int);
void SceneFlow_InitCleanupList();
void SceneFlow_SetCleanupTag(int);
int HeapStats_DumpForTag(const char *, int);
}
#endif
