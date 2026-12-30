#ifndef GAME_TYPES_GROWFADECURVE_H
#define GAME_TYPES_GROWFADECURVE_H

/* The three keys of a part that grows and fades: when each is reached, and
 * the scale and the alpha there. */
struct GrowFadeCurve {
    float time[3];
    float scale[3];
    float alpha[3];
};

#endif /* GAME_TYPES_GROWFADECURVE_H */
