#ifndef GAME_TYPES_ITEMBEHAVIOR_H
#define GAME_TYPES_ITEMBEHAVIOR_H

struct ItemObject;
struct KartDriver;

struct ItemBehavior {
    virtual unsigned char onItemHit(ItemObject *item, int arg);
    virtual void onKartHit(KartDriver *target, int kind);
};

#endif /* GAME_TYPES_ITEMBEHAVIOR_H */
