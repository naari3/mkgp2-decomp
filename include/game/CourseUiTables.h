#ifndef GAME_COURSEUITABLES_H
#define GAME_COURSEUITABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

#ifndef COURSEUITABLES_OWNER /* the callers' view; CourseUiTables.c defines it as `int Course_GetPreviewAnimId(int cup, int round, int second)` */
short Course_GetPreviewAnimId(int, int, int);
#endif
float Course_GetRecordCursorX(int cup, int longRound);
short Cup_GetPanelSpriteId(int);
#ifndef COURSEUITABLES_OWNER /* the callers' view; CourseUiTables.c defines it as `int GetCourseShortIdByCupAndMirror(int cup, int round)` */
short GetCourseShortIdByCupAndMirror(int, int);
#endif

#ifdef __cplusplus
}
#endif

#endif /* GAME_COURSEUITABLES_H */
