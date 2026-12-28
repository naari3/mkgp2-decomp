#ifndef _MWRTTI_H
#define _MWRTTI_H

#include "PowerPC_EABI_Support/Runtime/exception.h"

/* The RTTI classes as MWRTTI.cpp sees them. */
namespace std {
class type_info {
public:
	const char* tname;
	const void* tbase;
};

class bad_cast : public exception {
public:
	bad_cast() { }
	virtual ~bad_cast() { }
	virtual const char* what() const { return "bad_cast"; }
};
} // namespace std

#endif
