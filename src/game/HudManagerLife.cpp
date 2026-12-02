/*
 * HUD manager: speed gauge feed and destructor @ 0x80253FD8..0x8025421C.
 */

#include "game/HudManager.h"

extern "C" {
extern const float lbl_806DC1C8;
extern const float lbl_806DC1CC;
extern const float lbl_806DC1D0;
extern const float lbl_806DC1D4;
extern const float lbl_806DC1D8;
extern char HudManagerLife_data_806D0A38[8];
extern char s_clCDispInterface[8];
void *__dynamic_cast(void *p, int offset, void *from, void *to, int rethrow);
void SetValue__9clTimDispFf(void *gauge, float v);
void TaskListBase_KillAll(FlowSceneList *list);
void SpriteHandle_ResetAll(void);
}

void HudManager::SetSpeed(float v) {
    if (parts[6]) {
        SetValue__9clTimDispFf(__dynamic_cast(parts[6], 0, HudManagerLife_data_806D0A38, s_clCDispInterface, 0), v);
    }
    timeLeft = v;
    if (timeLeft <= lbl_806DC1C8 && timeLeft > lbl_806DC1CC && warnSecond < 0) {
        warnSecond = 1;
    }
    if (timeLeft <= lbl_806DC1D0 && timeLeft > lbl_806DC1C8 && warnSecond < 1) {
        warnSecond = 2;
    }
    if (timeLeft <= lbl_806DC1D4 && timeLeft > lbl_806DC1D0 && warnSecond < 2) {
        warnSecond = 3;
    }
    if (timeLeft <= lbl_806DC1D8 && timeLeft > lbl_806DC1D4 && warnSecond < 3) {
        warnSecond = 4;
    }
    if (timeLeft > lbl_806DC1D8 && warnSecond < 4) {
        warnSecond = 5;
    }
}

HudManager::~HudManager() {
    if (list.p->entries.count > 0) {
        TaskListBase_KillAll(list.p);
    }
    for (int i = 22; i >= 0; i--) {
        if (parts[i]) {
            delete parts[i];
            parts[i] = 0;
        }
    }
    SpriteHandle_ResetAll();
}
