#ifndef GAME_TYPES_DUSTCURVE_H
#define GAME_TYPES_DUSTCURVE_H

/* A puff's size and alpha over time: two segments between three times. */
struct DustCurve {
    float times[3];
    float sizes[3];
    float alphas[3];
};

#endif /* GAME_TYPES_DUSTCURVE_H */
