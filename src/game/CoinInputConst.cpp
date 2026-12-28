/* The coin challenge's input settings: the button bits and the pedal travel
 * that counts as a press. clMenuInput::ProcessInput (types/CoinInput.h,
 * compiled in clCGameKP.cpp) reads all three from memory, the two integers
 * included, so it saw only their declarations; a constant the reading file
 * defines is folded into the instruction. The twelve bytes sit behind
 * clCGameKP.cpp's last literal and in front of clCGameMR.cpp's pool, far
 * from the other constants of the function that reads them.
 * ASSUMED: a file of its own that holds nothing else; no code is linked
 * between the two units. */
#include "game/CoinInputConst.h"
extern const unsigned int g_kpHeldButtonBit = 1;
extern const unsigned int g_kpAccelButtonBit = 2;
extern const float g_kpPedalThreshold = 0.7f;
