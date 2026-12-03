/*
 * HUD manager: result overlay tasks @ 0x80253BE4..0x80253DF0.
 *
 * Each entry point adds one overlay task to the manager's list unless a
 * task with that id is already there, then starts hiding the race parts.
 */

#include "game/HudManager.h"

struct clCSResultChallenge {
    char body[0xA0];
    clCSResultChallenge(int layer, unsigned char active, int mode, int id);
};

struct clCSResultTA {
    char body[0x7C];
    clCSResultTA(int layer, int id);
};

struct clCSResultGP {
    char body[0x78];
    clCSResultGP(int layer, int id);
};

extern "C" {
extern int g_gameMode;
unsigned char FlowSceneList_Contains(FlowSceneList *list, int id);
void TaskList_Add(FlowSceneList *list, void *task, int mode);
void *clTimeupDisp_Create(int layer, int id);
void clStartNum_Unload(void);
void clStartGo_Unload(void);
void clRaceCountNum_Unload(void);
}
struct clTimeupDisp { static void Unload(); };

extern "C" void HudManager_ShowTimeUp(HudManager *self) {
    if (!FlowSceneList_Contains(self->list.p, 0x13)) {
        FlowSceneList *list = self->list.p;
        TaskList_Add(list, clTimeupDisp_Create(4, 0x13), 0);
    }
}

extern "C" bool HudManager_ResultOverlayDone(const HudManager *self) {
    return !FlowSceneList_Contains(self->list.p, 0x10);
}

extern "C" void HudManager_ShowChallengeResult(HudManager *self, unsigned char active, int unused, int mode) {
    if (!FlowSceneList_Contains(self->list.p, 0x10)) {
        FlowSceneList *list = self->list.p;
        TaskList_Add(list, new clCSResultChallenge(5, active, mode, 0x10), 0);
        self->style = 2;
        self->HideAll();
    }
}

extern "C" void HudManager_ShowFinish(HudManager *self) {
    if (!FlowSceneList_Contains(self->list.p, 0x10)) {
        if (g_gameMode != 2) {
            clStartNum_Unload();
            clStartGo_Unload();
            clRaceCountNum_Unload();
            clTimeupDisp::Unload();
        }
        if (g_gameMode == 1) {
            FlowSceneList *list = self->list.p;
            TaskList_Add(list, new clCSResultTA(5, 0x10), 0);
            self->style = 1;
        } else {
            FlowSceneList *list = self->list.p;
            TaskList_Add(list, new clCSResultGP(5, 0x10), 0);
            self->style = 0;
        }
        self->HideAll();
    }
}
