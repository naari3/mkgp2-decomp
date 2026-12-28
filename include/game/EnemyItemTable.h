#ifndef GAME_ENEMYITEMTABLE_H
#define GAME_ENEMYITEMTABLE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


/* The computer karts' item reaction table. The object itself is empty
 * (EnemyItemTable::Get allocates one byte); the readers index
 * g_enemyItemTable by item id. */
class EnemyItemTable {
public:
    int GetEffectKind(int item);
    int HasPushBack(int item);
    int GetDriveType(int item);
    int GetReaction(int item);
    float GetDriveParam(int item);
    int GetCooldown(int item);
    int GetPosture(int item);
    int GetDuration(int item);
    static void Release(void);
    static EnemyItemTable *Get(void);
};

/* EnemyItemTable::GetPosture: the hit posture an item puts a computer kart
 * in, the index of HitPostureMgr::actions (clEnemyHitPosture.cpp creates
 * clEnemyHitNormal .. clEnemyHitJump in this order). */
enum EnemyPosture {
    POSTURE_NORMAL = 0,
    POSTURE_SMALL = 1,
    POSTURE_MEDIUM = 2,
    POSTURE_LARGE = 3,
    POSTURE_FUTTOBI = 4,
    POSTURE_GARAGA = 5,
    POSTURE_PRESS = 6,
    POSTURE_AIR = 7,
    POSTURE_SLIP = 8,
    POSTURE_TORNADO = 9,
    POSTURE_JUMP = 10,
    POSTURE_COUNT = 11
};

/* EnemyItemTable::GetEffectKind: the effect clEnemyThink starts when the
 * computer kart gets the item from its item slot (UpdateItemEffects). */
enum EnemyEffectKind {
    EFFECT_NONE = 0,
    EFFECT_DASH = 1,           /* dash mushroom: SetItemBoost */
    EFFECT_HIGH_BEAM = 14,
    EFFECT_NURUNURU = 15,
    EFFECT_HANSYA_SHIELD = 16,
    EFFECT_HEAVY = 17,
    EFFECT_TOUMEI = 18,
    EFFECT_KYUUSYUU = 19,
    EFFECT_SHIELD = 20,
    EFFECT_RAKUGAKI = 21,
    EFFECT_HANAKUSO = 22,
    EFFECT_KYODAIKA = 23,      /* giant mushroom: kartScale 2 */
    EFFECT_SPECIAL_COIN = 24,  /* shown as the special coin: garlic, melon, drinks, fairy, ... */
    EFFECT_SUPER_STAR = 25,
    EFFECT_MAGNET = 26,
    EFFECT_UNIBO = 27,
    EFFECT_BANANA_TRAIN = 28,
    EFFECT_PUMP = 29
};

/* EnemyItemTable::GetReaction: what clEnemyThink does before the posture
 * (clEnemyThink::ApplyIncomingItem). */
enum EnemyHitReaction {
    HITREACT_NONE = 0,
    HITREACT_BOOST = 1,      /* the mushroom cannon: a boost, no posture */
    HITREACT_LOSE_ITEM = 2   /* heart, magic hand, pakkun, bagubaguti: the held item is cancelled */
};

/* EnemyItemTable::GetDriveType: what DriveBehavior does while a hit by the
 * item plays (clEnemyHitPosture.cpp). The weaves swing the yaw bias between
 * +-g_enemyWeaveLimit; the veers hold it at 20 or 40 degrees. */
enum EnemyDriveType {
    DRIVE_NONE = 0,
    DRIVE_WEAVE = 3,
    DRIVE_WEAVE_B = 4,      /* the same as DRIVE_WEAVE */
    DRIVE_VEER_20 = 5,
    DRIVE_VEER_40 = 6,
    DRIVE_WEAVE_KEEP = 7,   /* a weave that keeps the current direction */
    DRIVE_ITEM_LOCK = 8,    /* DriveBehavior::IsItemLocked */
    DRIVE_NO_SPIN = 9,      /* DriveBehavior::IsNoSpin */
    DRIVE_SHRINK = 10,      /* the posture matrix scaled to 0.75 */
    DRIVE_SQUASH = 11,      /* the posture matrix squashed and stretched in turn */
    DRIVE_SPIN = 12         /* DriveBehavior::ShouldSpin */
};

#endif /* GAME_ENEMYITEMTABLE_H */
