#ifndef GAME_ITEMEFFECTBUS_H
#define GAME_ITEMEFFECTBUS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct ItemEffectBus;

#ifdef __cplusplus
extern "C" {
#endif

void ItemEffectBus_ApplyItemConfirm(struct ItemEffectBus *bus, int);
void ItemEffectBus_ApplyItemEventClear(struct ItemEffectBus *bus, unsigned int event);
void ItemEffectBus_ApplyItemEventSet(struct ItemEffectBus *bus, unsigned int event, int mode);
int ItemEffectBus_ArmTornadoAndQuery(struct ItemEffectBus *bus, int id);
void ItemEffectBus_ClearByTable8(struct ItemEffectBus *bus, unsigned int flags);
void ItemEffectBus_ClearMask(struct ItemEffectBus *bus, unsigned long long mask);
void ItemEffectBus_OrMask(struct ItemEffectBus *bus, unsigned long long mask);
void ItemEffectBus_RegisterBonkPosition(struct ItemEffectBus *bus, float x, float y, float z);
void ItemEffectBus_SnapshotAndClearSpawnFlags(struct ItemEffectBus *bus);
void ItemEffectBus_SnapshotAndFullReset(struct ItemEffectBus *bus);
void ItemEffectBus_TickTornadoCooldown(struct ItemEffectBus *bus);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMEFFECTBUS_H */
