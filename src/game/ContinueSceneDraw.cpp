#include "game/types/clRsContinueTask.h"
extern "C" {
void SpritePairOwner_Draw(SpritePairOwner *);
void ChoicePanel_Draw(ChoicePanel *);
}
void clRsContinueTask::Draw() {
    list.p->Draw();
    SpritePairOwner_Draw(prompt.p);
    if (detail) ChoicePanel_Draw(detail);
    if (counter) FlowPanel_Draw(counter->window);
}
