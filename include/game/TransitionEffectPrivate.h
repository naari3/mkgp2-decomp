#ifndef TRANSITION_EFFECT_PRIVATE_H
#define TRANSITION_EFFECT_PRIVATE_H

struct TransitionFade { float remaining, delay; };
struct TransitionIris {
    unsigned char closing;
    float remaining, radius, step;
    unsigned int unused, alpha;
};
struct TransitionFlash { float remaining; unsigned char active; float r, g, b, alpha; };
struct TransitionQuad { unsigned char active; float r, g, b, alpha; };

#endif
