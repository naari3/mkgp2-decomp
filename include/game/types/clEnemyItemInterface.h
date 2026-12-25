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
    int tornado, kartId, characterId; /* the TornadoEffect pointer, kart id and character id clEnemyThink passes */
    int selfId, targetId, pendingItem, state, cooldown, grantedItem;
    inline clEnemyItemInterface(unsigned int, int, int, int);
};
#endif
