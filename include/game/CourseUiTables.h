#ifndef GAME_COURSEUITABLES_H
#define GAME_COURSEUITABLES_H

extern "C" {

short Course_GetBgImage(int cup, int round, int half);
float Course_GetRecordCursorX(int cup, int longRound);
short Cup_GetNameSprite(int cup);
short Round_GetLabelAnimId(int round);
/* round % 2 picks which of the cup's two courses. */
short Course_GetNameSprite(int cup, int round);

}

#endif /* GAME_COURSEUITABLES_H */
