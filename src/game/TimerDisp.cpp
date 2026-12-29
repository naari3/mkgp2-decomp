/*
 * 0x802321D4..0x80232884: clTimerDisp, the countdown clock (pulsing ring
 * sprites 0xA3..0xA6 plus a two-digit number) shown in the corner of the
 * card / continue screens.
 */

#include "game/SoundIds.h"
#include "game/TimerDisp.h"
#include "game/clsound/ClSound.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/Sprite.h"
#include "game/types/clTimerDisp.h"

/* The digit images (n is TIMER_DIGIT_0 + n); the digit animations name their
 * digit parameters after the image they start with. From 5 seconds down
 * (digit set 2) the second set is used. */
enum TimerDigit {
    TIMER_DIGIT_0 = 0x1842,
    TIMER_LAST_DIGIT_0 = 0x184C
};

clTimerDisp::clTimerDisp() {
    prio = 4;
    digitSet = DIGITS_LAST;
    ring = RING_LAST_LOOP;
    markSec = -1;
    sec = -1;
    prevSec = -1;
    time = -1.0f;
    visible = 1;
    x = 584.0f;
    y = 56.0f;
    rings[0] = new Sprite(0xA6, 1, 0);
    rings[1] = new Sprite(0xA5, 1, 0);
    rings[2] = new Sprite(0xA4, 1, 0);
    rings[3] = new Sprite(0xA3, 1, 0);
    digitSpr[0] = new Sprite(0xA2, 1, 0);
    digitSpr[1] = new Sprite(0xA1, 1, 0);
    digitSpr[2] = new Sprite(0xA0, 1, 0);
    rings[1]->SetLoop(1);
    rings[3]->SetLoop(1);
    for (int i = 0; i < 4; i++) {
        rings[i]->SetPos(x, y);
    }
    digitSpr[0]->SetPos(x, 8.0f + y);
    digits[0][0] = 0;
    digits[0][1] = 0;
    digitSpr[1]->SetPos(x, 8.0f + y);
    digits[1][0] = 0;
    digits[1][1] = 0;
    digitSpr[2]->SetPos(x, 8.0f + y);
    digits[2][0] = 0;
    digits[2][1] = 0;
    digits[0][0] = digitSpr[0]->FindParam(TIMER_DIGIT_0);
    digits[0][1] = digitSpr[0]->FindParam(TIMER_DIGIT_0 + 1);
    digits[1][0] = digitSpr[1]->FindParam(TIMER_DIGIT_0);
    digits[2][0] = digitSpr[2]->FindParam(TIMER_LAST_DIGIT_0);
}

clTimerDisp::~clTimerDisp() {
    int i;
    for (i = 0; i < 4; i++) {
        if (rings[i]) {
            delete rings[i];
            rings[i] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (digitSpr[i]) {
            delete digitSpr[i];
            digitSpr[i] = 0;
        }
    }
}

/* The seconds-left dial of the menus; t < 0 hides it. Digits change colour
 * below 10 and again below 6 (the "last" digits); the ring switches to its
 * hurry animation at 5 and a tick sounds for each of the last seconds. */
void clTimerDisp::SetTime(float t) {
    if (t < 0.0f) {
        time = -1.0f;
        prevSec = -1;
        sec = -1;
        digitSet = DIGITS_LAST;
        ring = RING_LAST_LOOP;
        markSec = -1;
        return;
    }
    time = t;
    prevSec = sec;
    sec = (int)time;
    if (sec >= 10) {
        digitSet = DIGITS_NORMAL;
    } else if (sec >= 6) {
        digitSet = DIGITS_HURRY;
    } else {
        digitSet = DIGITS_LAST;
    }
    if (ring <= RING_LOOP) {
        if (sec <= 5) {
            ring = RING_LAST_START;
            markSec = sec;
            rings[ring]->SetAnimTime(0.0f);
        }
    } else if (ring >= RING_LAST_START && sec > 5) {
        ring = RING_START;
        markSec = sec;
        rings[ring]->SetAnimTime(0.0f);
    }
    if (ring % 2 == 0 && markSec - sec > 0) {
        ring++;
    }
    if (sec <= 5 && prevSec > sec) {
        SoundMgr_Play(SE_TIME_WARNING);
    }
    short *p = digits[digitSet][0];
    if (p) {
        int base = TIMER_DIGIT_0;
        if (digitSet == DIGITS_LAST) {
            base = TIMER_LAST_DIGIT_0;
        }
        *p = base + sec % 10;
    }
    p = digits[digitSet][1];
    if (p) {
        *p = sec / 10 + TIMER_DIGIT_0;
    }
    rings[ring]->SetPos(x, y);
    digitSpr[digitSet]->SetPos(x, 8.0f + y);
    float f = 1.0f - (time - sec);
    rings[ring]->SetAnimTime(f);
    digitSpr[digitSet]->SetAnimTime(f);
}

void clTimerDisp::Draw() {
    if (sec >= 0) {
        rings[ring]->layer = prio;
        rings[ring]->Draw();
        digitSpr[digitSet]->layer = prio;
        digitSpr[digitSet]->Draw();
    }
}

void clTimerDisp::Reset() { SetTime(-1.0f); }
