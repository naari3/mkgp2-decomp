#include "game/types/c_region.h"
C_REGION_BEGIN
/* HUD_FrameUpdate @ 0x80253658: per-frame update of the race HUD manager.
 *
 * Updates every HUD part, adds the next start-countdown popup (digit, or the
 * "GO" flash at 0) when the global countdown phase reaches the manager's
 * own phase, runs the final-seconds time warning (digit popup + SE 3) while
 * the timer part exists, then updates the manager's scene list.
 */
C_REGION_END
#pragma cplusplus on

#include "game/HudManager.h"

#define HUD_PART_COUNT 23
#define HUD_PART_TIMER 6

extern "C" {
extern int g_countdownPhase;
extern unsigned char g_raceEnded;

void SoundMgr_PlaySE(int se);
unsigned char SoundMgr_IsActive(int se);
void SoundMgr_Stop(int se);
void TaskList_Add(FlowSceneList *list, void *task, int mode);
void *clStartGo_Create(int layer, int id);
void *clStartNum_Create(int kind, int layer, int id);
void *clRaceCountNum_Create(int kind, int layer, int id);
}

#pragma exceptions on
extern "C" void HUD_FrameUpdate(HudManager *self)
{
    FlowSceneList *list;
    int i;
    float next;

    for (i = 0; i < HUD_PART_COUNT; i++) {
        if (self->parts[i] != 0) {
            self->parts[i]->Update();
        }
    }

    if (self->phase == g_countdownPhase) {
        int id = self->phase + 50;
        if (g_countdownPhase == 0) {
            list = self->list.p;
            TaskList_Add(list, clStartGo_Create(4, id), 0);
        } else {
            list = self->list.p;
            TaskList_Add(list, clStartNum_Create(self->phase, 4, id), 0);
        }
        self->phase--;
    }

    if (self->parts[HUD_PART_TIMER] != 0) {
        next = self->warnSecond + 1;
        if (self->timeLeft <= next && next > 1.0f) {
            if (!g_raceEnded) {
                list = self->list.p;
                TaskList_Add(list, clRaceCountNum_Create(self->warnSecond, 4, self->warnSecond + 60), 0);
                self->warnSecond--;
            }
            if (SoundMgr_IsActive(3) == 1) {
                SoundMgr_Stop(3);
            }
            SoundMgr_PlaySE(3);
        }
    }

    self->list.p->Update();
}
#pragma exceptions reset
