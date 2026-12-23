#include "game/ChoicePanel.h"
#include "game/types/clRsContinueTask.h"
extern "C" {
#include "game/SpritePairOwner.h"
}
void clRsContinueTask::Draw() {
    list.p->Draw();
    SpritePairOwner_Draw(prompt.p);
    if (detail) ChoicePanel_Draw(detail);
    if (counter) FlowPanel_Draw(counter->window);
}
