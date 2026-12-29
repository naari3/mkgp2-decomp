#ifndef GAME_LERP_H
#define GAME_LERP_H

/* `from` at t = 0, `to` at t = 1. The ends come by reference: with floats by
 * value the calls in clCSSceneAttract.cpp and HomingMarker.cpp do not match. */
static inline float Lerp(const float &from, const float &to, float t) {
    return t * (to - from) + from;
}

/* The same as a weighted sum, which rounds differently. The ends come by value
 * (RakugakiPenItem.cpp and ItemObject_Tick.cpp do not match with references). */
static inline float Blend(float from, float to, float t) {
    return from * (1.0f - t) + to * t;
}

/* Blend with the arguments the other way round: `to` first. */
static inline float BlendTo(float to, float from, float t) {
    return to * t + from * (1.0f - t);
}

#endif /* GAME_LERP_H */
