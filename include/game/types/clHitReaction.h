#ifndef GAME_TYPES_CLHITREACTION_H
#define GAME_TYPES_CLHITREACTION_H

/*
 * How a kart answers hits: the second base of clCarObject (player karts)
 * and clEnemyThink (computer karts), stored in KartDriver +0x308
 * (hitReaction). Item code calls slots 0, 1, 4 and 5 through that
 * pointer (KartDriver::CancelItem, KartDriver::GrantItemIfBounded). The
 * defaults and the class tables are in clHitReaction.cpp.
 * The bool-like results come back as 0 or 1; callers of slot 0 mask them
 * to a byte. C++ only.
 */

struct ItemObject;
struct KartDriver;

class clHitReaction {
public:
    clHitReaction();
    /* slot 0: an item hit this kart (id -1 = the item's own kind). */
    virtual unsigned char ApplyIncomingItem(ItemObject *item, int id);
    /* slot 1: this kart's item hit `victim`. */
    virtual void PlayHitSE(KartDriver *victim, int kind);
    /* slot 2: this kart ran into `other`. */
    virtual unsigned char Collide(KartDriver *other);
    /* slot 3: never overridden or called; returns 0. */
    virtual int Method3();
    /* slot 4: drop the held item; the result is the item state. */
    virtual int CancelItem() = 0;
    /* slot 5: give the kart `item` (force: even when it holds one). */
    virtual unsigned char GrantItem(int item, unsigned char force) = 0;
    virtual ~clHitReaction();
};

#endif /* GAME_TYPES_CLHITREACTION_H */
