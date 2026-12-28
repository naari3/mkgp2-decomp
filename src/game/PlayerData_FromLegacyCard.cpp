/* 0x801D4118..0x801D43C4: convert a version 0/1 card record (a Mario Kart
 * Arcade GP 1 card, which OldCardRewrite offers to rewrite) into PlayerData. */
#include "game/singleton.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
class clRankLog;
extern "C" {
#include "game/CardSaveData_Parser.h"
#include "game/ItemAlias.h"
#include "game/types/teSingleton.h"
class clRankLog;
#include "game/RankLog.h"
}
static inline clRankLog *GetSnapshotRankLog() {
    return teSingleton<clRankLog>::GetInstance();
}
unsigned char PlayerData::FromLegacyCard(LegacyCardData *card) {
    if (card == 0) {
        return 0;
    }
    for (int i = 0; i < 6; i++) {
        this->name[i] = card->name[i];
    }
    this->lastCharacter = card->chara;
    for (int i = 0; i < 60; i++) {
        int item = Items_ResolveOwnedAlias(card, i);
        if (Items_PlayerOwnsAnyAlias(card, item, 1) == 1) {
            GrantItem(ItemAlias_DestToSource(item, 0), 0);
        }
    }
    int course;
    this->extraFlags[0x31] = this->unlockFlags[0x3C] = course = 0;
    if (card->ura >= 1) {
        for (int i = 0; i < 6; i++) {
            this->cupRank[0][i] = CUPRANK_CLEARED;
            this->cupRank[1][i] = CUPRANK_CLEARED;
        }
        if (card->ura >= 3) {
            for (int i = 0; i < 6; i++) {
                this->cupRank[2][i] = CUPRANK_CLEARED;
            }
        } else if (card->ura >= 2) {
            for (; course < 6; course++) {
                int progress;
                for (progress = 0; progress < 4; progress++) {
                    if (card->gpResult[course][progress] == 0) {
                        break;
                    }
                }
                this->cupRank[2][course] = progress;
            }
        }
    } else {
        for (; course < 6; course++) {
            int progress;
            for (progress = 0; progress < 4; progress++) {
                if (card->gpResult[course][progress] == 0) {
                    break;
                }
            }
            if (card->gpRule[course][0]) {
                progress = CUPRANK_CLEARED;
            }
            this->cupRank[1][course] = progress;
            this->cupRank[0][course] = progress;
        }
    }
    this->cupRank[0][5] = 0;
    this->cupRank[1][5] = 0;
    this->cupRank[2][5] = 0;
    this->wins = 0;
    this->losses = 0;
    int title = 0;
    int param = 0;
    int name = 0;
    GetSnapshotRankLog()->GetTitleResult(&title, &param, &name);
    this->title = 0x71;
    this->titleName = name;
    this->playsLeft = card->remain;
    this->update = card->update;
    return 1;
}
