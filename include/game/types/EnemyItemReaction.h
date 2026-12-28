#ifndef GAME_TYPES_ENEMYITEMREACTION_H
#define GAME_TYPES_ENEMYITEMREACTION_H

/* One row of g_enemyItemTable: what a hit by one item does to a computer kart. */
typedef struct EnemyItemReaction {
    int posture;     /* clEnemyHitPosture state to play */
    int duration;    /* frames */
    int cooldown;
    float driveParam;
    int reaction;    /* enum EnemyHitReaction (EnemyItemTable.h) */
    int driveType;   /* enum EnemyDriveType (EnemyItemTable.h) */
    int pushBack;
    int effectKind;
} EnemyItemReaction;

#endif /* GAME_TYPES_ENEMYITEMREACTION_H */
