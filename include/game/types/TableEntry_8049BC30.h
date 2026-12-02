#ifndef GAME_TYPES_TABLEENTRY_8049BC30_H
#define GAME_TYPES_TABLEENTRY_8049BC30_H

typedef struct TableEntry_8049BC30 {
    int posture;     /* clEnemyHitPosture state to play */
    int duration;    /* frames */
    int cooldown;
    float driveParam;
    int reaction;    /* 1 = confirm only, 2 = cancel held item */
    int driveType;   /* DriveBehavior waypoint type */
    int pushBack;
    int effectKind;
} TableEntry_8049BC30;

#endif /* GAME_TYPES_TABLEENTRY_8049BC30_H */
