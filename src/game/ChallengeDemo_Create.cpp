/* ChallengeDemo_Create: creates the challenge demo scene for the current challenge
 * cup (cups 9..16). */
#include "game/types/size_t.h"
#include "game/types/clCGameDemo.h"

void *operator new(size_t size);

/* The opening demos of the eight challenge cups; only their sizes and
 * constructors are needed here. */
struct clCGameDemoMR : clCGameDemo {
    unsigned char opaque[0x54];
    clCGameDemoMR();
};
struct clCGameDemoDK : clCGameDemo {
    unsigned char opaque[0x54];
    clCGameDemoDK();
};
struct clCGameDemoWC : clCGameDemo {
    unsigned char opaque[0x58];
    clCGameDemoWC();
};
struct clCGameDemoPC : clCGameDemo {
    unsigned char opaque[0x54];
    clCGameDemoPC();
};
struct clCGameDemoKP : clCGameDemo {
    unsigned char opaque[0x90];
    clCGameDemoKP();
};
struct clCGameDemoRB : clCGameDemo {
    unsigned char opaque[0x54];
    clCGameDemoRB();
};
struct clCGameDemoYI : clCGameDemo {
    unsigned char opaque[0x384];
    clCGameDemoYI();
};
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
