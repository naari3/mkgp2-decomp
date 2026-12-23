#ifndef GAME_ITEMOBJECTACCESS_H
#define GAME_ITEMOBJECTACCESS_H

struct ItemObject;
struct KartDriver;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif
unsigned char ItemObject_GetWorkByte(struct ItemObject *item, int index);
void ItemObject_SetWorkByte(struct ItemObject *item, int index, unsigned char value);
void ItemObject_SetHomingTarget(struct ItemObject *item, struct KartDriver *target);
void ItemObject_SetOwner(struct ItemObject *item, int ownerSlot, struct KartDriver *owner);
void ItemObject_SetLaunch(struct ItemObject *item, int value);
void ItemObject_WritePositionTo(struct ItemObject *item, const struct Vec *position);
void ItemObject_WriteVec3At0x190To(struct ItemObject *item, const struct Vec *direction);
float *ItemObject_GetPositionPtr(struct ItemObject *item);
#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMOBJECTACCESS_H */
