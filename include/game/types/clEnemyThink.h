#ifndef GAME_TYPES_CLENEMYTHINK_H
#define GAME_TYPES_CLENEMYTHINK_H

#include "game/types/HitPostureMgr.h"
#include "game/types/DriveBehavior.h"
#include "game/types/clItemBoxResponder.h"
#include "game/types/clHitReaction.h"
#include "game/types/ItemObject.h"

/* clEnemyThink: the controller of one computer kart (clEnemyThink.cpp).
 * The AI system (clEnemyThinkBox.cpp) owns eight of them in g_enemyThinks and
 * calls their C-named accessors. */
extern "C++" {
#include <memory>
}

extern "C++" { /* includers may wrap this header in extern "C" */
struct PathManager;
class clEnemyItemInterface;
class clEnemyRunInterface;
class HitPostureMgr;
struct KartAudioChannel;
struct CollisionObject;
struct KartVisual;
struct KartDriver;
struct ItemEffectBus;
class clEnemyThink : public clItemBoxResponder, clHitReaction {
public:
    clEnemyThink(int chara, int id, int flag, int slot);
    virtual int Respond(float *x, float *y, float *z);
    virtual ~clEnemyThink();
    virtual unsigned char ApplyIncomingItem(ItemObject *item, int id);
    virtual unsigned char Collide(KartDriver *other);
    virtual int CancelItem();
    virtual unsigned char GrantItem(int item, unsigned char force);
    void TimedUpdate();
    void Update();
    void Render(int context);
    void PickStartDash();
    int GetPathId();
    KartDriver *GetDriver();
    CollisionObject *GetBody();
    unsigned char HasItemBoxHit();
    bool HasItem();
    void *GetPosition();
    float GetYaw();
    float GetYawF();
    float GetMatrixYaw();
    void SetAvoidance(unsigned char v);
    void SetTargetSpeed(float min, float max);
    void SetItemBoxHit(unsigned char v);
    void SetPendingItem(int item);
    void SetItemTarget(KartDriver *target);
    void SetPosition(float *pos);
    void SetYaw(float v);
    void SetMatrixYaw(float v);
    unsigned char IsItemIdle();
    void UpdateItemEffects();

    std::auto_ptr<KartDriver> driver;               /* 0x10 */
    std::auto_ptr<KartVisual> visual;             /* 0x14 */
    std::auto_ptr<KartAudioChannel> audio;                 /* 0x18 */
    std::auto_ptr<CollisionObject> body;                  /* 0x1C */
    std::auto_ptr<clEnemyRunInterface> run;                     /* 0x20 */
    std::auto_ptr<clEnemyItemInterface> item;     /* 0x24 */
    std::auto_ptr<HitPostureMgr> posture;           /* 0x28 */
    std::auto_ptr<DriveBehavior> drive;            /* 0x2C */
    Vec3c position;                  /* 0x30 */
    Vec3c previous;                  /* 0x3C */
    float matrix[3][4];                   /* 0x48 */
    PathManager *path;                    /* 0x78 */
    int pathId, kartId;
    int unusedFlag; /* flag % 10: the manager's flag, 0 from all three callers; never read */
    int slot;                             /* 0x88: the kart slot again (clEnemyThinkBox passes i twice) */
    float maxSpeed, minSpeed;             /* 0x8C: target speeds (straight, sharpest corner) */
    unsigned char itemBoxHit;                 /* 0x94: set when an item box hits */
    int pendingTimer;                     /* 0x98: 120 after an item box; then pendingItem goes into the item slot */
    int pendingItem;                      /* 0x9C */
    int cooldown;                         /* 0xA0 */
    float kartScale;                      /* 0xA4: 2 while the giant mushroom (kyodaika) lasts, else 1 */
    int effectItem;                       /* 0xA8: the item whose effect runs now (ItemDegu grantedItem), -1 none */
    int highBeamTimer, nurunuruTimer, hansyaShieldTimer, heavyTimer, toumeiTimer;   /* 0xAC */
    int kyuusyuuTimer, shieldTimer, rakugakiTimer, hanakusoTimer, kyodaikaTimer; /* 0xC0 */
    int specialCoinTimer, starTimer, magnetTimer, uniboTimer, bananaTrainTimer, pumpTimer; /* 0xD4 */
    int itemTimer;                        /* 0xEC: EnemyParam_RollRandRange result; the item-use logic counts it down */
    int holdTimer;                        /* 0xF0: frames the kart keeps its item: 120 after a
                                           * failed use roll, at least AI_GetHitCooldown after the
                                           * last player kart is struck (clEnemyThinkBox) */

public:
    unsigned int GetItemType() const;
    class clEnemyItemDegu *ItemDegu() const; /* the item object, always a clEnemyItemDegu */
    unsigned int GetWaypointIndex() const;
    void ResetEffects(int effectItem);
    void StartEffectTimer(ItemEffectBus *bus, int &timer, int duration, int id);
    void StartEffectItem(ItemEffectBus *bus, int effect, int id);
    void Expire(ItemEffectBus *bus, int &timer, int id);
    void SetSpeed(float min, float max);
    void Notify();
    float LapBonus(int kart);

    KartVisual *UpdateTerrainColors(const Matrix44 &mat);

    void HalfStep(Vec &velocity);
};
}

#endif /* GAME_TYPES_CLENEMYTHINK_H */
