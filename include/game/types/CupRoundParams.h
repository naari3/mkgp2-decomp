#ifndef GAME_TYPES_CUPROUNDPARAMS_H
#define GAME_TYPES_CUPROUNDPARAMS_H

/* One entry of the cup x round table (CupRoundTable::Get*): which of the
 * cup's two courses, its variant and whether it runs reversed, the values
 * clEzTop passes to SetCourseParams (longRound, variant, reverse). h is
 * never read. */
typedef struct CupRoundParams {
    short course;
    short variant;
    short reverse;
    short h;
} CupRoundParams;

#endif /* GAME_TYPES_CUPROUNDPARAMS_H */
