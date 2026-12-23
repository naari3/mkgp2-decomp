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
extern RankLog *g_rankLog;
unsigned char get_title_result(RankLog *, int *, int *, int *);
}
static inline RankLog *GetSnapshotRankLog() {
    return SINGLETON_INSTANCE(g_rankLog);
}
unsigned char PlayerData::FromLegacyCard(LegacyCardData *card) {
    if (card == 0) return 0;
    this->name[0] = card->name[0];
    this->name[1] = card->name[1];
    this->name[2] = card->name[2];
    this->name[3] = card->name[3];
    this->name[4] = card->name[4];
    this->name[5] = card->name[5];
    this->variant = card->chara;
    for (int i = 0; i < 60; i++) {
        int item = Items_ResolveOwnedAlias(card, i);
        if (Items_PlayerOwnsAnyAlias(card, item, 1) == 1) {
            PlayerData_GrantItem(this, ItemAlias_DestToSource(item, 0), 0);
        }
    }
    int course;
    this->extraFlags[0x31] = this->unlockFlags[0x3C] = course = 0;
    if (card->ura >= 1) {
        for (int i = 0; i < 6; i++) {
            this->cupRank[0][i] = 5;
            this->cupRank[1][i] = 5;
        }
        if (card->ura >= 3) {
            for (int i = 0; i < 6; i++) this->cupRank[2][i] = 5;
        } else if (card->ura >= 2) {
            for (; course < 6; course++) {
                int progress;
                for (progress = 0; progress < 4; progress++) {
                    if (card->gpResult[course][progress] == 0) break;
                }
                this->cupRank[2][course] = progress;
            }
        }
    } else {
        for (; course < 6; course++) {
            int progress;
            for (progress = 0; progress < 4; progress++) {
                if (card->gpResult[course][progress] == 0) break;
            }
            if (card->gpRule[course][0]) progress = 5;
            this->cupRank[1][course] = progress;
            this->cupRank[0][course] = progress;
        }
    }
    this->cupRank[0][5] = 0;
    this->cupRank[1][5] = 0;
    this->cupRank[2][5] = 0;
    this->wins = 0;
    this->losses = 0;
    int a = 0;
    int b = 0;
    int c = 0;
    get_title_result(GetSnapshotRankLog(), &a, &b, &c);
    this->title = 0x71;
    this->titleName = c;
    this->playsLeft = card->remain;
    this->update = card->update;
    return 1;
}
