/* clHitReaction (0x800AA888..0x800AA8FC): the hit-response interface, with
 * empty defaults. Built with -inline deferred, so the methods are defined in
 * reverse address order; the vtable, RTTI record and class name come with
 * them. */
#include "game/types/clHitReaction.h"

unsigned char clHitReaction::ApplyIncomingItem(ItemObject *item, int id) {
    return 0;
}

void clHitReaction::PlayHitSE(KartDriver *victim, int kind) {}
unsigned char clHitReaction::Collide(KartDriver *other) {
    return 0;
}

int clHitReaction::Method3() {
    return 0;
}
clHitReaction::clHitReaction() {}
clHitReaction::~clHitReaction() {}
