/*
 * The boot text screen: a grid of character cells that BootDispatcher.cpp
 * makes and frees with the game. Nothing writes or draws text in this build,
 * and the linker kept no function of this file (ASSUMED: the file; its
 * variables lie between Scene3D.cpp's and clRom.cpp's).
 */
#include "game/BootText.h"

char *g_bootTextChars;
unsigned int g_bootTextCols;
unsigned int g_bootTextRows;
unsigned int g_bootTextCells;
BootTextBuffer *g_bootTextBuffer;
