#ifndef GAME_ITEMEFFECTBUS_H
#define GAME_ITEMEFFECTBUS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct ItemEffectBus;

#ifdef __cplusplus
extern "C" {
#endif

void ItemEffectBus_ApplyItemConfirm(struct ItemEffectBus *bus, int);
void ItemEffectBus_ApplyItemEventClear(struct ItemEffectBus *bus, int);
void ItemEffectBus_ApplyItemEventSet(struct ItemEffectBus *bus, int, int);
unsigned char ItemEffectBus_ArmTornadoAndQuery(struct ItemEffectBus *bus, int id);
void ItemEffectBus_ClearMask(struct ItemEffectBus *bus, unsigned long long mask);
void ItemEffectBus_OrMask(struct ItemEffectBus *bus, unsigned long long);
void ItemEffectBus_SnapshotAndFullReset(struct ItemEffectBus *bus);
void ItemEffectBus_TickTornadoCooldown(struct ItemEffectBus *bus);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMEFFECTBUS_H */
