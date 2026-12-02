#ifndef GAME_STRPCBBUFFERDTOR_H
#define GAME_STRPCBBUFFERDTOR_H
/* ~StrPcbBuffer (dtor_8003871C), defined in a header in the original: the
 * -sym on build of StrPcb_Lifetime_nm1.cpp generates it after
 * StrPcb_Shutdown (-inline deferred: first) and puts its text after the
 * unit's own. */
StrPcbBuffer::~StrPcbBuffer()
{
    if (p != 0) {
        delete p;
    }
}

#endif
