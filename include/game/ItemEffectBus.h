#ifndef GAME_ITEMEFFECTBUS_H
#define GAME_ITEMEFFECTBUS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void ItemEffectBus_ApplyItemConfirm(void *, int);
void ItemEffectBus_ApplyItemEventClear(void *, int);
void ItemEffectBus_ApplyItemEventSet(void *, int, int);
unsigned char ItemEffectBus_ArmTornadoAndQuery(void *bus, int id);
void ItemEffectBus_ClearMask(void *bus, unsigned long long mask);
void ItemEffectBus_OrMask(void *, unsigned long long);
void ItemEffectBus_SnapshotAndFullReset(void *bus);
void ItemEffectBus_TickTornadoCooldown(void *bus);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMEFFECTBUS_H */
