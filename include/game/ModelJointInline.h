#ifndef GAME_MODELJOINTINLINE_H
#define GAME_MODELJOINTINLINE_H

/* A model put at a joint of another one. In its own header so that only its
 * users carry the inlines. */

#include "game/JObjInline.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"

/* Moves the model to the joint's place. */
static inline void Model_MoveToJoint(clNormal3D *&model, HSD_JObj *&joint)
{
    model->SetJObjPositionX(HSD_JObjGetTranslationX(joint));
    model->SetJObjPositionY(HSD_JObjGetTranslationY(joint));
    model->SetJObjPositionZ(HSD_JObjGetTranslationZ(joint));
}

/* And turns it like the joint. */
static inline void Model_MatchJoint(clNormal3D *&model, HSD_JObj *&joint)
{
    Model_MoveToJoint(model, joint);
    model->SetJObjRotationX(HSD_JObjGetRotationX(joint));
    model->SetJObjRotationY(HSD_JObjGetRotationY(joint));
    model->SetJObjRotationZ(HSD_JObjGetRotationZ(joint));
}

#endif /* GAME_MODELJOINTINLINE_H */
