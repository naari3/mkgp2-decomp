#ifndef GAME_TYPES_STDLENGTHERROR_H
#define GAME_TYPES_STDLENGTHERROR_H

/* std::length_error as the vector growth paths throw it: a logic_error whose
 * message is a ClStr copy of the text. Users that need the destructors as
 * out-of-line calls (the vtables live elsewhere) include this header. Needs
 * strlen, strcpy and AllocArray declared extern "C" first. */
namespace std {
struct exception {
    exception() {}
    virtual ~exception();
};
}
#include "game/types/ClStr.h"
namespace std {
struct ErrorString {
    ClStr value;
    ErrorString(const char *s) : value((char *)AllocArray(strlen(s) + 1)) {
        strcpy(value.ptr, s);
    }
    ~ErrorString();
};
struct logic_error : exception {
    ErrorString message;
    logic_error(const char *s) : message(s) {}
    virtual ~logic_error();
};
struct length_error : logic_error {
    length_error(const char *s) : logic_error(s) {}
    virtual ~length_error();
};
}

#endif /* GAME_TYPES_STDLENGTHERROR_H */
