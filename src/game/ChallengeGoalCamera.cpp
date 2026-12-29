/* clACamera and ChallengeGoalCamera are C++ classes: declare them before
 * the C part names them. */
#include "game/types/clACamera.h"
#include "game/Scene3D.h"
#include "game/types/ChallengeGoalCamera.h"
#include "game/types/clShadow.h"
#include "game/ChallengeGoalCamera.h"
#include "game/types/Vec.h"
#include "game/types/mtx_fns.h"
#include "game/DemoKartScene.h"
#include "game/clGame.h"

/* Creates the challenge goal camera scene and starts its camera animation. */
ChallengeGoalCamera::ChallengeGoalCamera() {
    scene = new clACamera("cam_challenge_goal.dat", -1.0f, 0.0f);
    clACamera *s = scene;
    if (s != 0) {
        s->Start(0.0f, 1.0f);
    }
    this->t = 0.0f;
}

/* Deletes the goal camera's clACamera. */
ChallengeGoalCamera::~ChallengeGoalCamera() {
    if (scene != 0) {
        delete scene;
    }
}

/* One frame of the goal camera: its animation (frame t, held at 298) is
 * played in the space of `mtx` (axes normalised), and `cam` takes its eye
 * and interest; the race shadow (g_raceCamera) is aimed from mtx too. */
void ChallengeGoalCamera::Update(clCamera *cam, float (*mtx)[4]) {
    Vec interest;
    Vec eye;
    float m[3][4];

    if (scene == 0 || cam == 0 || mtx == 0) {
        return;
    }
    PSMTXCopy((const float(*)[4])mtx, m);
    PSVECNormalize((Vec *)m[0], (Vec *)m[0]);
    PSVECNormalize((Vec *)m[1], (Vec *)m[1]);
    PSVECNormalize((Vec *)m[2], (Vec *)m[2]);
    clACamera *a = scene;
    {
        float f = a->frame;
        float t = this->t;
        if (!(f < 0.0f) && !(t < 0.0f)) {
            a->restart = 1;
            a->frame = t;
        }
    }
    a = scene;
    a->Tick(-1.0f);
    scene->GetEyePosition(&eye);
    scene->GetInterest(&interest);
    PSMTXMultVec(m, &eye, &eye);
    PSMTXMultVec(m, &interest, &interest);
    cam->SetEyePosition(&eye);
    cam->SetInterest(&interest);
    if (g_raceCamera != 0) {
        g_raceCamera->SetViewport(m[0][3], m[1][3], m[2][3], m[0][1], m[1][1], m[2][1]);
    }
    if ((this->t += 1.0f) > 298.0f) {
        this->t = 298.0f;
    }
}
