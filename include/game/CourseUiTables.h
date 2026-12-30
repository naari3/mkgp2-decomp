#ifndef GAME_COURSEUITABLES_H
#define GAME_COURSEUITABLES_H

short Course_GetBgImage(int cup, int round, int half);
float Course_GetRecordCursorX(int cup, int longRound);
short Cup_GetNameSprite(int cup);
short Round_GetLabelAnimId(int round);
/* The course's number, 0 to 15: two for each cup, the short and the long one.
 * Tables of one entry per course use it, and the course name voice clips are
 * in this order (VoiceIntro_PushRaceStart, whose sum has the other order:
 * calling this there is 12 lines off). */
static inline int CourseIndex(int cup, int longRound) { return (cup - 1) * 2 + longRound; }
/* round % 2 picks which of the cup's two courses. */
short Course_GetNameSprite(int cup, int round);

#endif /* GAME_COURSEUITABLES_H */
