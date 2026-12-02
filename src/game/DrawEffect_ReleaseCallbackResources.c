/* DrawEffect_ReleaseCallbackResources (0x800B542C): flags every child
 * effect held by a kart effect controller as finished (1, or 2 for the
 * chain indicator slots) and frees the controller. */
#include "game/types/DrawEffect.h"
#include "game/types/KartFxState.h"

extern void DrawEffect_Free(DrawEffect *self);

#define RELEASE(m, v)                                  \
    do {                                               \
        if (fx->m != 0) {                              \
            fx->m->finished = (v);                     \
        }                                              \
        fx->m = 0;                                     \
    } while (0)

typedef struct TrailPair {
    DrawEffect *a;
    DrawEffect *pad;
    DrawEffect *b;
} TrailPair;

/* Releases the chain indicator slots as three pairs (chain[0][i] and the
 * word two slots on). The code addresses them from a view of the state one
 * word further on (fx + 4, kept in a register), so chain[0][-1..1] of that
 * view are fx->chain[0][0], [0][1] and [1][0]. */
static inline void ReleaseTrailGroup(KartFxState *view)
{
    int i;
    for (i = -1; i < 2; i++) {
        TrailPair *t = (TrailPair *)&view->chain[0][i];
        if (t->a != 0) {
            t->a->finished = 2;
        }
        if (t->b != 0) {
            t->b->finished = 2;
        }
        t->a = 0;
        t->b = 0;
    }
}

void DrawEffect_ReleaseCallbackResources(DrawEffect *self)
{
    KartFxState *fx;

    if (self == 0) {
        return;
    }
    fx = (KartFxState *)&self->target;
    RELEASE(horn, 1);
    RELEASE(drift, 1);
    RELEASE(streak, 1);
    RELEASE(spark, 1);
    RELEASE(wheel, 1);
    RELEASE(fire, 1);
    RELEASE(status, 1);
    RELEASE(matrix, 1);
    RELEASE(trail, 1);
    RELEASE(coinJump, 1);
    RELEASE(effect88, 1);
    RELEASE(burnoutA, 1);
    RELEASE(burnoutB, 1);
    ReleaseTrailGroup((KartFxState *)((unsigned char *)fx + 4));
    RELEASE(flamePair, 1);
    RELEASE(starAura, 1);
    RELEASE(chargeTrail, 1);
    DrawEffect_Free(self);
}
