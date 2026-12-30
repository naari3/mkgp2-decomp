#ifndef GAME_QUANTIZEINPUT_H
#define GAME_QUANTIZEINPUT_H

/* A control input cut to four decimals, as the race loops do before they
 * use it or send it to the other boards (every board then computes from
 * the same value). In its own header so that only its users carry the
 * inline. */
static inline float QuantizeInput(float input)
{
    return (float)(int)(10000.0f * input) / 10000.0f;
}

#endif /* GAME_QUANTIZEINPUT_H */
