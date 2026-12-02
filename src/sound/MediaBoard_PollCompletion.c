#include "game/types/KartAudioChannel.h"

extern float Saturate_Double(float v, float lo, float hi);
extern const float lbl_806D2940;
extern const float lbl_806D2954;

#pragma exceptions on
void MediaBoard_PollCompletion(KartAudioChannel *self, float value) {
    self->targetVol =
        Saturate_Double(value, lbl_806D2940, lbl_806D2954);
}
#pragma exceptions reset
