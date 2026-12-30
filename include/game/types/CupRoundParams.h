#ifndef GAME_TYPES_CUPROUNDPARAMS_H
#define GAME_TYPES_CUPROUNDPARAMS_H

/* One entry of the cup x round table (CupRoundTable::Get*): which of the cup's
 * two courses, its variant and whether it runs reversed, the values clEzTop
 * passes to SetCourseParams (longRound, variant, reverse). unused6 is never
 * read. */
struct CupRoundParams {
    short longRound;
    short variant;
    short reverse;
    short unused6;
};

#endif /* GAME_TYPES_CUPROUNDPARAMS_H */
