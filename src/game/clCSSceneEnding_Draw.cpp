/* 0x8015BED4..0x8015BF18: draw the running task of the ending. */
#include "game/types/clCSSceneEnding.h"

#pragma exceptions on

void clCSSceneEnding::Draw() {
    if (!done && task) {
        task->Draw();
    }
}
