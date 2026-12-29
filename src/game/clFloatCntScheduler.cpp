/*
 * clFloatCntScheduler.cpp, 0x8020A454..0x8020AA98: clFloatCntScheduler
 * (game/types/clFloatCntScheduler.h; Done is its key function, so the table
 * and record are here), clFloatCntSchedule::Append, the float/int tween
 * helpers and the decimal digit helpers. The definitions run in reverse
 * address order (deferred code generation reverses them).
 *
 * Not part of clYokome.cpp: its .rodata
 * starts on an 8-byte boundary right after clYokome's format strings (4
 * bytes of padding), and clYokome's class names sit in front of those
 * strings, which a single unit cannot produce.
 * ASSUMED: the file name; only the unit boundary is visible.
 */

#include "game/clFloatCntScheduler.h"
#include "game/types/clFloatCntScheduler.h"
#include "game/types/clCounters.h"

/* ---- decimal digit helpers ---- */

extern "C" {
const unsigned int kYokomeDigitLimits[7] = {
    0x36EE80, 0x927C0, 0xEA60, 0x2710, 0x3E8, 0x64, 0xA
};
const unsigned int kYokomeDigitUnits[7] = {
    0x927C0, 0xEA60, 0x2710, 0x3E8, 0x64, 0xA, 0x1
};
}

/* Digit pos of time (seconds) shown as mm:ss.mmm, from the tens of minutes
 * (0) to the thousandths (6). An hour or more shows 59:59.999. */
extern "C" unsigned int RecTime_GetDigit(int pos, float time) {
    unsigned int r = 0;
    unsigned int v;

    if ((pos | (6 - pos)) >= 0) {
        v = 1000.0f * time;
        if (v >= kYokomeDigitLimits[0]) {
            if (pos & ~2) {
                r = 9;
            } else {
                r = 5;
            }
        } else {
            for (int i = 0; i <= pos; i++) {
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

/* Decimal digit pos of value (0 the ones, up to 3), 0 for any other pos;
 * written with shifts and subtraction instead of multiply and divide. */
extern "C" int Fraction_GetDigit(int value, int pos) {
    unsigned int digit = 0;
    if ((pos & ~3) == 0) {
        unsigned int p = 10;
        for (int i = 0; i < pos; i++) {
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
    clFloatCntSchedule *n = next.get();
    while (n != 0) {
        tail = n;
        n = n->next.get();
    }
    float from = tail->to;
    tail->next.reset(new clFloatCntSchedule(dur, from, to));
}

void clIntCounter::Set(int f, int t, short d) {
    range.from = f;
    range.to = t;
    duration = d;
    frame = 0;
    range.rate = ((t - f) << 16) / d;
}

/* from at frame 0 and before, to from duration on, linear in between (the
 * rate is 16.16 fixed point). */
int clIntCounter::Value() {
    short n = duration;
    short t = frame;
    int result;

    if (t <= 0) {
        result = range.from;
    } else if (t >= n) {
        result = range.to;
    } else {
        int value = range.rate * t;
        int step = value >> 16;
        value = step + range.from;
        result = value;
    }
    return result;
}

void clFloatCounter::Set(float f, float t, short d) {
    range.from = f;
    range.to = t;
    duration = d;
    frame = 0;
    range.rate = (8.0f * (t - f)) / d;
}

/* As clIntCounter::Value; the rate is kept times 8. */
float clFloatCounter::Value() const {
    int t = frame;
    int n = duration;
    float value;
    if ((short)t <= 0) {
        value = range.from;
    } else if (t >= n) {
        value = range.to;
    } else {
        float step = range.rate * t;
        step = range.from + 0.125f * step;
        value = step;
    }
    return value;
}

clFloatCntScheduler::clFloatCntScheduler(clFloatCntSchedule *h, bool l)
    : clCntSchedulerInterface(l), head(h), cur(head), tween(new clFloatCounter) {
    Load();
}

bool clFloatCntScheduler::Done() {
    if (!loop) {
        return tween->Done() && cur == 0;
    }
    return false;
}

/* Steps the tween; when it ends, loads the next step, or the first again
 * when looping. */
void clFloatCntScheduler::Update() {
    tween->Step();
    if (tween->Done()) {
        if (cur != 0) {
            Load();
        } else if (loop) {
            cur = head;
            Load();
        }
    }
}
