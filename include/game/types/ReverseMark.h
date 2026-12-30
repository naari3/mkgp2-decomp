#ifndef GAME_TYPES_REVERSEMARK_H
#define GAME_TYPES_REVERSEMARK_H

/* The mark the course, round and time attack screens show for a reverse
 * course: a sprite that fades in over 8 frames, or fades out and turns off. */
#include "game/SpriteAnimIds.h"
#include "game/sprite/Sprite.h"

struct ReverseMark {
    enum Fade {
        FADE_IN = 0,
        FADE_OUT = 1
    };
    Sprite *sprite;
    unsigned char on;
    unsigned char fade;
    int timer;

    ReverseMark() : on(0), fade(FADE_IN), timer(0) {
        sprite = new Sprite(SPR_ANI_SP_REVERSE_ICON, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    }
    ~ReverseMark() { delete sprite; }
    void FadeIn() {
        if (on == 1 && fade == FADE_IN) {
            return;
        }
        on = 1;
        fade = FADE_IN;
        timer = 0;
    }
    void FadeOut() {
        if (on == 0 || fade == FADE_OUT) {
            return;
        }
        fade = FADE_OUT;
        timer = 0;
    }
    void Update() {
        if (on) {
            if (timer <= 8) {
                float alpha = fade == FADE_IN ? timer / 8.0f : 1.0f - timer / 8.0f;
                sprite->alpha = alpha;
                if (timer++ == 8 && fade != FADE_IN) {
                    on = 0;
                    fade = FADE_IN;
                }
            }
            sprite->AdvanceAnim(0.0165f);
        }
    }
    void Draw() {
        if (on) {
            sprite->Draw();
        }
    }
};

#endif /* GAME_TYPES_REVERSEMARK_H */
