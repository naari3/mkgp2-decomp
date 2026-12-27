#ifndef FLOW_DISPATCHER_PRIVATE_H
#define FLOW_DISPATCHER_PRIVATE_H
#include "game/types/FlowDispatcher.h"
extern "C" {
extern const char g_emptyLabel[4];
void DebugPrintf(const char *, ...);
void SpriteHandlePool_GC();
void SpriteHandle_ResetAll();
int SceneFlow_DefaultGetZero(int unused);
void SceneFlow_InitCleanupList();
void SceneFlow_SetCleanupTag(int);
#include "game/BootDispatcher.h"
}
#endif
