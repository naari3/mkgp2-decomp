/*
 * 0x8013A534..0x8013A5BC: timed coin system update.
 */

#include "game/types/ModelPair.h"

/* TOP-END */

extern "C" {
void CoinSystem_UpdateAll(void);
extern const float lbl_806D7404;
void CoinSystem_TimedUpdate(void);

}

#include "game/types/ScopedTimer.h"




extern "C" void CoinSystem_TimedUpdate(void)
{
    ScopedTimer t(0x25);
    CoinSystem_UpdateAll();
}

