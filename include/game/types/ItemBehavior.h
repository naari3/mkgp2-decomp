#ifndef GAME_TYPES_ITEMBEHAVIOR_H
#define GAME_TYPES_ITEMBEHAVIOR_H

struct ItemObject;
struct KartDriver;

/* The kart's item handler (KartDriver +0x308). Only called through the
 * vtable; slots 2 and 3 are not called from decompiled code yet. */
struct ItemBehavior {
    virtual unsigned char onItemHit(ItemObject *item, int arg);
    virtual void onKartHit(KartDriver *target, int kind);
    virtual void v2();
    virtual void v3();
    virtual int GetState();
    virtual void Dispatch(int id, int arg);
};

#endif /* GAME_TYPES_ITEMBEHAVIOR_H */
