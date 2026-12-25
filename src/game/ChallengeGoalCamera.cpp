/* clACamera and ChallengeGoalCamera are C++ classes: declare them before
 * the C part names them. */
#define CLACAMERA_EXTERN_DTOR
#include "game/types/clACamera.h"
#include "game/Scene3D.h"
#include "game/types/ChallengeGoalCamera.h"
#include "game/types/clShadow.h"
#include "game/ChallengeGoalCamera.h"
extern "C" {

/* ChallengeGoalCamera_Update (0x80124AE8): advances the challenge goal
 * camera animation and loads its projection into GX. */
#include "game/types/Vec.h"


extern void PSMTXCopy(const float src[3][4], float dst[3][4]); /* SDK; dolphin headers need MSL C */
extern void PSMTXMultVec(const float m[3][4], const Vec *src, Vec *dst); /* SDK; dolphin headers need MSL C */
#include "game/DemoKartScene.h"
#include "game/clGame.h"

void ChallengeGoalCamera_Update(struct ChallengeGoalCamera *self, clCamera *cam, const float *mtx)
{
    Vec scissor;
    Vec proj;
    float m[3][4];
    struct clACamera *a;

    if (self->scene == 0 || cam == 0 || mtx == 0) {
        return;
    }
    PSMTXCopy((const float (*)[4])mtx, m);
    Vec3_Normalize((Vec *)m[0], (Vec *)m[0]);
    Vec3_Normalize((Vec *)m[1], (Vec *)m[1]);
    Vec3_Normalize((Vec *)m[2], (Vec *)m[2]);
    a = self->scene;
    {
        float f = a->frame;
        float t = self->t;
        if (!(f < 0.0f) && !(t < 0.0f)) {
            a->restart = 1;
            a->frame = t;
        }
    }
    a = self->scene;
    if (-1.0f != a->speed) {
        if (a->restart) {
            a->restart = 0;
        } else {
            a->frame += a->speed;
        }
        HSD_CObjReqAnim(a->cobj, a->frame);
        HSD_CObjAnim(a->cobj);
    }
    CObj_GetEyePosition((struct clCamera *)self->scene, &proj);
    CObj_GetInterest((struct clCamera *)self->scene, &scissor);
    PSMTXMultVec(m, &proj, &proj);
    PSMTXMultVec(m, &scissor, &scissor);
    CObj_LoadIntoGX(cam, &proj);
    CObj_ApplyViewport(cam, &scissor);
    if (g_raceCamera != 0) {
        g_raceCamera->SetViewport(m[0][3], m[1][3], m[2][3], m[0][1], m[1][1], m[2][1]);
    }
    if ((self->t += 1.0f) > 298.0f) {
        self->t = 298.0f;
    }
}

} /* extern "C" */

/* ChallengeGoalCamera::~ChallengeGoalCamera (0x80124C84): deletes the goal
 * camera's clACamera. */


ChallengeGoalCamera::~ChallengeGoalCamera()
{
    if (scene != 0) {
        delete scene;
    }
}

/* ChallengeGoalCamera::ChallengeGoalCamera (0x80124CF4): creates the challenge goal
 * camera scene and starts its camera animation. */

extern "C" {
}

ChallengeGoalCamera::ChallengeGoalCamera()
{
    this->scene = new clACamera("cam_challenge_goal.dat", (-1.0f), 0.0f);
    clACamera *s = this->scene;
    if (s != 0) {
        s->Start(0.0f, 1.0f);
    }
    this->t = 0.0f;
}

