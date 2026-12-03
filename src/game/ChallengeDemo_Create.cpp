/* ChallengeDemo_Create: creates the challenge demo scene for the current challenge
 * cup (cups 9..16). */
#include "game/types/size_t.h"
#include "game/types/clCGameDemo.h"

void *operator new(size_t size);

/* The opening demos of the eight challenge cups; only their sizes and
 * constructors are needed here. */
#include "game/types/clCGameDemoMR.h"
#include "game/types/clCGameDemoDK.h"
#include "game/types/clCGameDemoWC.h"
#include "game/types/clCGameDemoPC.h"
#include "game/types/clCGameDemoKP.h"
#include "game/types/clCGameDemoRB.h"
#include "game/types/clCGameDemoYI.h"
struct clCGameDemoDN : clCGameDemo {
    unsigned char opaque[0x68];
    clCGameDemoDN();
};

extern "C" {
extern int g_cupId;
void PlayStats_OnMissionSceneInit_Stub(void);
}

extern "C" clCGameDemo *ChallengeDemo_Create(void)
{
    PlayStats_OnMissionSceneInit_Stub();
    switch (g_cupId) {
    case 9:
        return new clCGameDemoMR;
    case 10:
        return new clCGameDemoDK;
    case 11:
        return new clCGameDemoWC;
    case 12:
        return new clCGameDemoPC;
    case 13:
        return new clCGameDemoKP;
    case 14:
        return new clCGameDemoRB;
    case 15:
        return new clCGameDemoYI;
    case 16:
        return new clCGameDemoDN;
    }
    return 0;
}
