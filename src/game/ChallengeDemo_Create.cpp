/* ChallengeDemo_Create: creates the challenge demo scene for the current challenge
 * cup (cups 9..16). */
#include "game/types/size_t.h"
#include "game/GameIds.h"
#include "game/types/clCGameDemo.h"

#include "game/types/operator_new.h"

/* The opening demos of the eight challenge cups; only their sizes and
 * constructors are needed here. */
#include "game/types/clCGameDemoMR.h"
#include "game/types/clCGameDemoDK.h"
#include "game/types/clCGameDemoWC.h"
#include "game/types/clCGameDemoPC.h"
#include "game/types/clCGameDemoKP.h"
#include "game/types/clCGameDemoRB.h"
#include "game/types/clCGameDemoYI.h"
#include "game/types/clCGameDemoDN.h"
#include "game/clGame.h"

#include "game/PlayStats.h"
#include "game/ChallengeDemo_Create.h"

/* The demo scene of this challenge cup, or 0 for another cup. */
extern "C" struct clJobRunner *ChallengeDemo_Create()
{
    PlayStats_OnMissionSceneInit_Stub();
    switch (g_cupId) {
    case CUP_MR_CHALLENGE:
        return new clCGameDemoMR;
    case CUP_DK_CHALLENGE:
        return new clCGameDemoDK;
    case CUP_WC_CHALLENGE:
        return new clCGameDemoWC;
    case CUP_PC_CHALLENGE:
        return new clCGameDemoPC;
    case CUP_KP_CHALLENGE:
        return new clCGameDemoKP;
    case CUP_RB_CHALLENGE:
        return new clCGameDemoRB;
    case CUP_YI_CHALLENGE:
        return new clCGameDemoYI;
    case CUP_DN_CHALLENGE:
        return new clCGameDemoDN;
    }
    return 0;
}
