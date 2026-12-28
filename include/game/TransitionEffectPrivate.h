#ifndef TRANSITION_EFFECT_PRIVATE_H
#define TRANSITION_EFFECT_PRIVATE_H

struct TransitionFade {
    float remaining, delay;
    unsigned char Tick();
};
struct TransitionIris {
    unsigned char closing;
    float remaining, radius, step;
    unsigned int unused, alpha;
    unsigned char Tick();
};
struct TransitionFlash {
    float remaining;
    unsigned char active;
    float r, g, b, alpha;
    unsigned char Tick();
};
struct TransitionQuad { unsigned char active; float r, g, b, alpha; };

#endif
