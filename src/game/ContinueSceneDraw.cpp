#include "game/ChoicePanel.h"
#include "game/types/clRsContinueTask.h"
extern "C" {
#include "game/SpritePairOwner.h"
}
void clRsContinueTask::Draw() {
    list.p->Draw();
    prompt.p->Draw();
    if (detail) ChoicePanel_Draw(detail);
    if (counter) FlowPanel_Draw(counter->window);
}
