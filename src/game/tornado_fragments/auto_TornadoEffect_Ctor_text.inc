#include "game/types/c_region.h"
C_REGION_BEGIN
/* TornadoEffect_Ctor @ 0x80056EC0 (size 0x5C): C++ ctor. The three Vec3
 * members have an empty dtor (dtor_80036E40), which gives the extab its
 * destroy-member actions. */

extern const float lbl_806D28E0;

C_REGION_END
#pragma cplusplus on
#pragma exceptions on
TornadoEffect::TornadoEffect(unsigned char a, KartDriver *b, float x, float y, int c, unsigned char d, float z)
{
    mode = a;
    characterId = c;
    tireEffectsEnabled = d;
    driver = b;
    effect = 0;
    x14 = 0;
    wheelHeight = lbl_806D28E0;
    model = 0;
    TornadoEffect_InitDetails(this, b, x, y, z);
}
#pragma exceptions reset
#pragma cplusplus reset
