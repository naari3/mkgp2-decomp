#ifndef GAME_TYPES_CLENEMYITEMINTERFACE_H
#define GAME_TYPES_CLENEMYITEMINTERFACE_H
struct KartDriver;
class clEnemyItemInterface {
public:
    /* state: the computer kart's item */
    enum State {
        STATE_EMPTY = 0,
        STATE_HELD = 1,    /* pendingItem is held, to be used */
        STATE_USED = 2     /* used: granted once the kart can take it */
    };
    virtual ~clEnemyItemInterface() {}
    virtual void Update() = 0;
    virtual void SetTarget(unsigned int) = 0;
    virtual void ResetTarget() = 0;
    virtual bool CanUse() = 0;
    virtual int IsEnabled() = 0;
    KartDriver *kart;
    int visual, kartId, unusedFlag; /* the KartVisual pointer, the kart id, and clEnemyThink's flag (0 from every caller; never read) */
    int selfId, targetId, pendingItem, state, cooldown, grantedItem;
    inline clEnemyItemInterface(unsigned int, int, int, int);
};
#endif
