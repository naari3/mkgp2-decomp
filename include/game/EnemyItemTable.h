#ifndef GAME_ENEMYITEMTABLE_H
#define GAME_ENEMYITEMTABLE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


/* The computer karts' item reaction table. The object itself is empty
 * (EnemyItemTable_Get allocates one byte); the readers index
 * g_enemyItemTable by item id. */
typedef struct EnemyItemTable EnemyItemTable;

/* EnemyItemTable_GetPosture: the hit posture an item puts a computer kart
 * in, the index of SteerMgr::actions (clEnemyHitPosture.cpp creates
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

/* EnemyItemTable_GetDriveType: what DriveBehavior does while a hit by the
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

#ifdef __cplusplus
extern "C" {
#endif

EnemyItemTable *EnemyItemTable_Get(void);
int EnemyItemTable_GetEffectKind(EnemyItemTable *self, int item);
int EnemyItemTable_HasPushBack(EnemyItemTable *self, int item);
int EnemyItemTable_GetDriveType(EnemyItemTable *self, int item);
int EnemyItemTable_GetReaction(EnemyItemTable *self, int item);
float EnemyItemTable_GetDriveParam(EnemyItemTable *self, int item);
int EnemyItemTable_GetCooldown(EnemyItemTable *self, int item);
int EnemyItemTable_GetPosture(EnemyItemTable *self, int item);
int EnemyItemTable_GetDuration(EnemyItemTable *self, int item);
void EnemyItemTable_Release(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENEMYITEMTABLE_H */
