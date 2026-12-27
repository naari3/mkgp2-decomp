#ifndef GAME_SCENEFOG_H
#define GAME_SCENEFOG_H

/* game/SceneFog.cpp: the course fog. SceneFog_Create reads the fog block of
 * a course description; SceneFog_Apply sets the GX fog for the frame. */

#ifdef __cplusplus
extern "C" {
#endif

void SceneFog_Create(void *desc);
void SceneFog_Release(void);
void SceneFog_SetType(int type);
void SceneFog_SetStart(float start);
void SceneFog_SetEnd(float end);
void SceneFog_SetColor(unsigned char r, unsigned char g, unsigned char b);
void SceneFog_Disable(void);
void SceneFog_Apply(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENEFOG_H */
