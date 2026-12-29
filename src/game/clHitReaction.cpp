/* clHitReaction: abstract hit-response interface, target
 * 0x800AA888..0x800AA8FC. Deferred generation preserves the original reverse
 * method-definition order. Vtable, RTTI record and class name are emitted by
 * the compiler. */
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
