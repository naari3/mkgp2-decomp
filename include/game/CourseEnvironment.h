#ifndef GAME_COURSEENVIRONMENT_H
#define GAME_COURSEENVIRONMENT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CourseEnvironment_Ctor(void *p);
void CourseEnvironment_Dtor(void *p, int flag);
void CourseEnvironment_RenderObjects_Timed(void *env);
void CourseEnvironment_UpdateAndCullZones_Timed(void *env);
void CourseEnvironment_RenderSubsystemPass2_Timed(void *env);
void CourseEnvironment_RenderSubsystemPass4_Timed(void *env);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COURSEENVIRONMENT_H */
