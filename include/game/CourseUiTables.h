#ifndef GAME_COURSEUITABLES_H
#define GAME_COURSEUITABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

short Course_GetPreviewAnimId(int cup, int round, int second);
float Course_GetRecordCursorX(int cup, int longRound);
short Cup_GetPanelSpriteId(int);
short Round_GetLabelAnimId(int round);
short GetCourseShortIdByCupAndMirror(int, int);

}

#endif /* GAME_COURSEUITABLES_H */
