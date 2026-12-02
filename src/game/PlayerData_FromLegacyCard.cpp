#include "game/singleton.h"
/* Convert a version 0/1 card record into PlayerData. */
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
struct RankLog;
extern "C" {
int Items_ResolveOwnedAlias(LegacyCardData *, int);
unsigned char Items_PlayerOwnsAnyAlias(LegacyCardData *, int, unsigned char);
int ItemAlias_DestToSource(int, unsigned char *);
void PlayerData_GrantItem(PlayerData *, int, int);
extern RankLog *lbl_806D10A0;
unsigned char get_title_result(RankLog *, int *, int *, int *);
}
static inline RankLog *GetSnapshotRankLog() {
    return SINGLETON_INSTANCE(lbl_806D10A0);
}
extern "C" int PlayerData_FromLegacyCard(PlayerData *self, LegacyCardData *card) {
    if (card == 0) return 0;
    self->name[0] = card->name[0];
    self->name[1] = card->name[1];
    self->name[2] = card->name[2];
    self->name[3] = card->name[3];
    self->name[4] = card->name[4];
    self->name[5] = card->name[5];
    self->variant = card->chara;
    for (int i = 0; i < 60; i++) {
        int item = Items_ResolveOwnedAlias(card, i);
        if (Items_PlayerOwnsAnyAlias(card, item, 1) == 1) {
            PlayerData_GrantItem(self, ItemAlias_DestToSource(item, 0), 0);
        }
    }
    int course;
    self->extraFlags[0x31] = self->unlockFlags[0x3C] = course = 0;
    if (card->ura >= 1) {
        for (int i = 0; i < 6; i++) {
            self->cupRank[0][i] = 5;
            self->cupRank[1][i] = 5;
        }
        if (card->ura >= 3) {
            for (int i = 0; i < 6; i++) self->cupRank[2][i] = 5;
        } else if (card->ura >= 2) {
            for (; course < 6; course++) {
                int progress;
                for (progress = 0; progress < 4; progress++) {
                    if (card->gpResult[course][progress] == 0) break;
                }
                self->cupRank[2][course] = progress;
            }
        }
    } else {
        for (; course < 6; course++) {
            int progress;
            for (progress = 0; progress < 4; progress++) {
                if (card->gpResult[course][progress] == 0) break;
            }
            if (card->gpRule[course][0]) progress = 5;
            self->cupRank[1][course] = progress;
            self->cupRank[0][course] = progress;
        }
    }
    self->cupRank[0][5] = 0;
    self->cupRank[1][5] = 0;
    self->cupRank[2][5] = 0;
    self->wins = 0;
    self->losses = 0;
    int a = 0;
    int b = 0;
    int c = 0;
    get_title_result(GetSnapshotRankLog(), &a, &b, &c);
    self->title = 0x71;
    self->titleName = c;
    self->playsLeft = card->remain;
    self->update = card->update;
    return 1;
}
