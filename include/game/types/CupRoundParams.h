#ifndef GAME_TYPES_CUPROUNDPARAMS_H
#define GAME_TYPES_CUPROUNDPARAMS_H

/* One entry of the cup x round table (CupRoundTable_Get*): read by clEzTop
 * and clCSSceneNextRace as course, variant and round. */
typedef struct CupRoundParams {
    short course;
    short variant;
    short round;
    short h;
} CupRoundParams;

#endif /* GAME_TYPES_CUPROUNDPARAMS_H */
