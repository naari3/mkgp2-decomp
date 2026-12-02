#include "game/types/clRsContinueTask.h"
extern "C" {
void fn_8023CD54(CoinPrompt *);
void ChoicePanel_Draw(CoinPopupDetail *);
}
void clRsContinueTask::Draw() {
    list.p->Draw();
    fn_8023CD54(prompt.p);
    if (detail) ChoicePanel_Draw(detail);
    if (counter) FlowPanel_Draw(counter->window);
}
