#include "game/ChoicePanel.h"
#include "game/types/clRsContinueTask.h"
extern "C" {
#include "game/SpritePairOwner.h"
}
void clRsContinueTask::Draw() {
    list->Draw();
    prompt.p->Draw();
    if (detail) ChoicePanel_Draw(detail);
    if (counter) counter->window->Draw();
}
