#ifndef GAME_TYPES_CLENEMYITEMDEGU_H
#define GAME_TYPES_CLENEMYITEMDEGU_H
#include "game/types/clEnemyItemInterface.h"
struct KartDriver; struct TornadoEffect;
class clEnemyItemDegu : public clEnemyItemInterface {
public:
    virtual ~clEnemyItemDegu();
    virtual void Update();
    virtual void SetTarget(unsigned int);
    virtual void ResetTarget();
    virtual bool CanUse();
    virtual int IsEnabled();
    clEnemyItemDegu(KartDriver *, TornadoEffect *, int, int);
    int GetItemType();
    bool HasItem();
    unsigned int GetEffectCategory();
    void Cancel();
    void SetItem(int, unsigned char);
    unsigned char IsIdle();
    void Tick();
    /* slot: the link slot of this kart */
    inline void Equip(struct RaceContextSlot *slot, int item);
};
#endif
