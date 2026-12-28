#ifndef GAME_CLFLOWCOURSEBANNER_H
#define GAME_CLFLOWCOURSEBANNER_H
/* CourseBanner::Update, the banner's per-frame fade, defined in a header in the
 * original, included right before clFlowCourse::Update: with -inline deferred
 * it is generated right after that function, and -sym on places it after
 * the unit's own functions. */
#pragma push
#pragma dont_inline on
void CourseBanner::Update() {
    if (state == STATE_HIDDEN) return;
    switch (state) {
    case STATE_FADE_IN: {
        unsigned int color = 0xFFFFFF00;
        unsigned int alpha = FadeAlpha(timer);
        main.SetColor((alpha >> 1) & 0x7F);
        color = ((color) & 0xFFFFFF00 | (unsigned char)(alpha));
        labels[0].SetColor(color);
        labels[1].SetColor(color);
        if (timer >= 5) { timer = 0; state = STATE_SHOWN; }
        break;
    }
    case STATE_FADE_OUT: {
        unsigned int color = 0xFFFFFF00;
        unsigned int alpha = FadeOutAlpha(timer);
        main.SetColor((alpha >> 1) & 0x7F);
        color = ((color) & 0xFFFFFF00 | (unsigned char)(alpha));
        labels[0].SetColor(color);
        labels[1].SetColor(color);
        if (timer >= 5) { timer = 0; state = STATE_HIDDEN; }
        break;
    }
    case STATE_SHOWN: goto tick;
    }
tick:
    timer++;
}

#pragma pop
#endif
