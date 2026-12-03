/* Spark spray: keeps up to eight sparks alive, one new one every few frames. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern void Effect_StarBurst_Update(DrawEffect *self);
extern void Effect_SparkPlain_Update(DrawEffect *self);

static inline void ReleaseSprayChildren(DrawEffect *effect, DrawEffectLinks *group) {
    int index;
    for (index = 0; index < 8; ++index) {
        DrawEffect_Free(group->children[index]);
        group->children[index] = 0;
    }
    DrawEffect_Free(effect);
}

void Effect_SparkSprayCompound_Update(DrawEffect *effect) {
    int freeIndex;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0:
        group->timers[0] = 0;
        ++effect->state;
        break;
    case 1: break;
    }
    { int i; for (i = 0; i < 8; ++i) {
        if (group->children[i] && group->children[i]->finished) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
        }
    } }
    if (group->timers[0] == 0) {
        for (freeIndex = 0; freeIndex < 8; ++freeIndex) {
            if (group->children[freeIndex] == 0) {
                switch (effect->variant) {
                case 0: group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_StarBurst_Update); break;
                case 1: group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_SparkPlain_Update); break;
                }
                if (group->children[freeIndex]) {
                    Vec3_Copy(&group->children[freeIndex]->pos, &effect->pos);
                    group->children[freeIndex]->flags[0] = group->flags[0];
                }
                switch (effect->variant) {
                case 0: group->timers[0] = 15; break;
                case 1: group->timers[0] = 10; break;
                }
                break;
            }
        }
    }
    if (effect->finished) {
        ReleaseSprayChildren(effect, group);
    } else {
        if (group->timers[0]) --group->timers[0];
        if (group->timers[1]) --group->timers[1];
        if (group->timers[2]) --group->timers[2];
        if (group->timers[3]) --group->timers[3];
    }
}
