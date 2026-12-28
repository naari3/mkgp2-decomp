#ifndef GAME_TYPES_OPERATOR_NEW_H
#define GAME_TYPES_OPERATOR_NEW_H

/* The game's own allocation functions (MemoryManager_Alloc.cpp), which every
 * new and delete expression calls. MSL's <new> declares the plain ones too,
 * but most units do not have it on their include path. The one with a file
 * name and a line is for `new (__FILE__, __LINE__) T`. */
#include "game/types/size_t.h"

extern "C++" { /* some includers wrap this header in extern "C" */
void *operator new(size_t size);
void *operator new[](size_t size);
void *operator new(size_t size, const char *file, int line);
void operator delete(void *p) throw();
void operator delete[](void *p) throw();
}

#endif /* GAME_TYPES_OPERATOR_NEW_H */
