#ifndef GAME_CLFLOWCOURSEBANNER_H
#define GAME_CLFLOWCOURSEBANNER_H
static inline int FadeAlpha(int timer) {
    return (int)(255.0f * ((float)timer / 5.0f));
}

static inline int FadeOutAlpha(int timer) {
    return (int)(255.0f * (1.0f - (float)timer / 5.0f));
}

/* CourseBanner::Update, the banner's per-frame fade, defined in a header in the
 * original, included right before clFlowCourse::Update: with -inline deferred
 * it is generated right after that function, and -sym on places it after
 * the unit's own functions. */
void CourseBanner::Update() {
    if (state == STATE_HIDDEN) return;
    switch (state) {
    case STATE_FADE_IN: {
        unsigned int color = 0xFFFFFF00;
        unsigned int alpha = FadeAlpha(timer);
        main.SetColor((alpha >> 1) & 0x7F);
        color = color & 0xFFFFFF00 | (unsigned char)alpha;
        for (int i = 0; i < 2; i++) labels[i].SetColor(color);
        if (timer >= 5) { timer = 0; state = STATE_SHOWN; }
        break;
    }
    case STATE_FADE_OUT: {
        unsigned int color = 0xFFFFFF00;
        unsigned int alpha = FadeOutAlpha(timer);
        main.SetColor((alpha >> 1) & 0x7F);
        color = color & 0xFFFFFF00 | (unsigned char)alpha;
        for (int i = 0; i < 2; i++) labels[i].SetColor(color);
        if (timer >= 5) { timer = 0; state = STATE_HIDDEN; }
        break;
    }
    case STATE_SHOWN: break;
    }
    timer++;
}

#endif
