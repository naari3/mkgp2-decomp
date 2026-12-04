/* ---- PlayerProgress_MarkCourseVisited.c ---- */
#include "game/PlayerDataProgressPrivate.h"
void PlayerProgress_MarkCourseVisited(PlayerProgress *self) {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= 0 || cc > 2) return;
    self = (PlayerProgress *)((unsigned char *)self + (cc - 1) * 32);
    self = (PlayerProgress *)((unsigned char *)self + index);
    if (self->visited[0][0] == 0) {
        self->visited[0][0] = 1;
    }
}

/* ---- PlayerProgress_MarkCourseCompleted.c ---- */
#include "game/PlayerDataProgressPrivate.h"
void PlayerProgress_MarkCourseCompleted(PlayerProgress *self) {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= 0 || cc > 2) return;
    self = (PlayerProgress *)((unsigned char *)self + (cc - 1) * 32);
    self = (PlayerProgress *)((unsigned char *)self + index);
    if (self->completed[0][0] == 0) {
        RoundResult *result = RoundResult_GetInstance();
        result->firstClear = 1;
        self->completed[0][0] = 1;
    }
}
