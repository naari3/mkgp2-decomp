#ifndef GAME_CLFLOWCOURSEBANNER_H
#define GAME_CLFLOWCOURSEBANNER_H
/* CourseBanner_Update, the banner's per-frame fade, defined in a header in the
 * original, included right before clFlowCourse::Update: with -inline deferred
 * it is generated right after that function, and -sym on places it after
 * the unit's own functions. */
#pragma push
#pragma dont_inline on
extern "C" void CourseBanner_Update(CourseBanner *self) {
    if (self->state == CourseBanner::STATE_HIDDEN) return;
    switch (self->state) {
    case CourseBanner::STATE_FADE_IN: {
        unsigned int color = 0xFFFFFF00;
        unsigned int alpha = FadeAlpha(self->timer);
        self->main.SetColor((alpha >> 1) & 0x7F);
        color = ((color) & 0xFFFFFF00 | (unsigned char)(alpha));
        self->labels[0].SetColor(color);
        self->labels[1].SetColor(color);
        if (self->timer >= 5) { self->timer = 0; self->state = CourseBanner::STATE_SHOWN; }
        break;
    }
    case CourseBanner::STATE_FADE_OUT: {
        unsigned int color = 0xFFFFFF00;
        unsigned int alpha = FadeOutAlpha(self->timer);
        self->main.SetColor((alpha >> 1) & 0x7F);
        color = ((color) & 0xFFFFFF00 | (unsigned char)(alpha));
        self->labels[0].SetColor(color);
        self->labels[1].SetColor(color);
        if (self->timer >= 5) { self->timer = 0; self->state = CourseBanner::STATE_HIDDEN; }
        break;
    }
    case CourseBanner::STATE_SHOWN: goto tick;
    }
tick:
    self->timer++;
}

#pragma pop
#endif
