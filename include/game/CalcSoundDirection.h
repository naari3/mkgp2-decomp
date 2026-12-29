#ifndef GAME_CALCSOUNDDIRECTION_H
#define GAME_CALCSOUNDDIRECTION_H

struct KartDriver;
struct PathManager;

extern "C" {

float AutoDrive_CalcInput(struct KartDriver *kart, struct PathManager *path, float *outAccel, int index); /* returns the steering */
void AutoDrivePath_Free(void);
void AutoDrivePath_Load(void);
void AutoDrive_DebugDraw(void);

}

#endif /* GAME_CALCSOUNDDIRECTION_H */
