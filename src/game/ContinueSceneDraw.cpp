#include "game/types/clRsContinueTask.h"
extern "C" {
void SpritePairOwner_Draw(CoinPrompt *);
void ChoicePanel_Draw(CoinPopupDetail *);
}
void clRsContinueTask::Draw() {
    list.p->Draw();
    SpritePairOwner_Draw(prompt.p);
    if (detail) ChoicePanel_Draw(detail);
    if (counter) FlowPanel_Draw(counter->window);
}
