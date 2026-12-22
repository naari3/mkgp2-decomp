/*
 * clFloatCntScheduler.cpp, 0x8020A454..0x8020AA98: clFloatCntScheduler
 * (game/types/clFloatCntScheduler.h; Done is its key function, so the table
 * and record are here), clFloatCntSchedule::Append, the float/int tween
 * helpers and the decimal digit helpers. The definitions run in reverse
 * address order (deferred code generation reverses them).
 *
 * A unit of its own, split from clYokome.cpp on 2026-12-22: its .rodata
 * starts on an 8-byte boundary right after clYokome's format strings (4
 * bytes of padding), and clYokome's class names sit in front of those
 * strings, which a single unit cannot produce.
 * ASSUMED: the file name; only the unit boundary is visible.
 */

#include "game/FlowScene.h"

#include "game/types/clFloatCntScheduler.h"
#include "game/types/TweenI.h"

extern "C" const float lbl_806DABD8;
extern "C" const float lbl_806DABE8;
extern "C" const float lbl_806DABEC;

/* ---- decimal digit helpers ---- */

extern "C" const float lbl_806DABF0;

extern "C" {
const unsigned int kYokomeDigitLimits[7] = {
    0x36EE80, 0x927C0, 0xEA60, 0x2710, 0x3E8, 0x64, 0xA
};
const unsigned int kYokomeDigitUnits[7] = {
    0x927C0, 0xEA60, 0x2710, 0x3E8, 0x64, 0xA, 0x1
};
}

extern "C" unsigned int RecTime_GetDigit(int pos, float time) {
    unsigned int r = 0;
    unsigned int v;
    int i;

    if ((pos | (6 - pos)) >= 0) {
        v = lbl_806DABF0 * time;
        if (v >= kYokomeDigitLimits[0]) {
            if (pos & ~2) {
                r = 9;
            } else {
                r = 5;
            }
        } else {
            for (i = 0; i <= pos; i++) {
                unsigned int u = kYokomeDigitLimits[i];
                while (v >= u) {
                    v -= u;
                }
            }
            r = v / kYokomeDigitUnits[pos];
        }
    }
    return r;
}

extern "C" unsigned int Fraction_GetDigit(unsigned int value, int pos) {
    unsigned int digit = 0;
    if ((pos & ~3) == 0) {
        unsigned int p = 10;
        int i;
        for (i = 0; i < pos; i++) {
            p = (p << 3) + (p << 1);
        }
        while (value >= p) {
            value -= p;
        }
        digit = ((value << 3) + (value << 1)) / p;
    }
    return digit;
}

void clFloatCntSchedule::Append(int dur, float to) {
    clFloatCntSchedule *tail = this;
    clFloatCntSchedule *n = next.p;
    while (n != 0) {
        tail = n;
        n = n->next.p;
    }
    float from = tail->to;
    tail->next.Reset(new clFloatCntSchedule(dur, from, to));
}

void TweenI::Set(int f, int t, short d) {
    from = f;
    to = t;
    duration = d;
    frame = 0;
    rate = ((t - f) << 16) / d;
}

extern "C" int TweenI_GetValue(TweenI *self) {
    short n = self->duration;
    short t = self->frame;
    int result;

    if (t <= 0) {
        result = self->from;
    } else if (t >= n) {
        result = self->to;
    } else {
        int value = self->rate * t;
        int step = value >> 16;
        value = step + self->from;
        result = value;
    }
    return result;
}

void Tween::Set(float f, float t, short d) {
    from = f;
    to = t;
    duration = d;
    frame = 0;
    rate = (lbl_806DABD8 * (t - f)) / d;
}

extern "C" float Tween_GetValue(const clFloatCounter *self) {
    int t = self->frame;
    int n = self->duration;
    float value;
    if ((short)t <= 0) {
        value = self->x;
    } else if (t >= n) {
        value = self->y;
    } else {
        float step = self->z * t;
        step = self->x + lbl_806DABEC * step;
        value = step;
    }
    return value;
}

clFloatCntScheduler::clFloatCntScheduler(clFloatCntSchedule *h, bool l)
    : clCntSchedulerInterface(l), head(h), cur(head), tween(new Tween(lbl_806DABE8)) {
    Load();
}

bool clFloatCntScheduler::Done() {
    if (!loop) {
        Tween *t = tween.p;
        return t->Done() && cur == 0;
    }
    return false;
}

void clFloatCntScheduler::Update() {
    tween.p->Step();
    if (tween.p->Done()) {
        if (cur != 0) {
            Load();
        } else if (loop) {
            cur = head;
            Load();
        }
    }
}
