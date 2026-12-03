#include "game/singleton.h"

#include "game/types/clItemBoxResponder.h"

extern "C" {
extern void *g_itemBoxManager;
void clItemBoxManager_UnregisterResponder(void *, clItemBoxResponder *);
void clItemBoxManager_RegisterResponder(void *, clItemBoxResponder *);
}
void operator delete(void *);

clItemBoxResponder::~clItemBoxResponder() {
    if (SINGLETON_INSTANCE(g_itemBoxManager) != 0) {
        clItemBoxManager_UnregisterResponder(SINGLETON_INSTANCE(g_itemBoxManager), this);
    }
}

clItemBoxResponder::clItemBoxResponder(float *pos) {
    boundPos = pos;
    cmdTimer = 0;
    if (SINGLETON_INSTANCE(g_itemBoxManager) == 0) {
        return;
    }
    clItemBoxManager_RegisterResponder(SINGLETON_INSTANCE(g_itemBoxManager), this);
}
