#ifndef GAME_COURSEUITABLES_H
#define GAME_COURSEUITABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

short Course_GetPreviewAnimId(int cup, int round, int second);
float Course_GetRecordCursorX(int cup, int longRound);
short Cup_GetPanelSpriteId(int cup);
short Round_GetLabelAnimId(int round);
/* round % 2 picks which of the cup's two courses. */
short GetCourseShortIdByCupAndMirror(int cup, int round);

}

#endif /* GAME_COURSEUITABLES_H */
