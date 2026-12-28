#ifndef GAME_TYPES_SPARK_H
#define GAME_TYPES_SPARK_H

/* One spark of the challenge result panel (clCSResultChallenge::sparks):
 * screen position and frames since it started, -1 when off. */
typedef struct Spark {
    float x;
    float y;
    float z;
    int life;
} Spark;

#endif /* GAME_TYPES_SPARK_H */
