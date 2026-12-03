#pragma cplusplus on

/* ChallengeGoalCamera::~ChallengeGoalCamera (0x80124C84): deletes the goal
 * camera's clACamera. */
#define CLACAMERA_EXTERN_DTOR
#include "game/types/clACamera.h"
#include "game/types/ChallengeGoalCamera.h"

void operator delete(void *p);

ChallengeGoalCamera::~ChallengeGoalCamera()
{
    if (scene != 0) {
        delete scene;
    }
}
