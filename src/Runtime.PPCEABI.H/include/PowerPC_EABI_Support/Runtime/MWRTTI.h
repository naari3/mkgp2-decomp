#ifndef _MWRTTI_H
#define _MWRTTI_H

/* The RTTI classes as MWRTTI.cpp and MWRTTI_bad_cast.cpp see them. Not
 * exception.h's std::exception: that one defines what() inline, which
 * would emit its own copy and string here. */
namespace std {
class exception {
public:
	exception() { }
	virtual ~exception() { }
	virtual const char* what() const;
};

class type_info {
public:
	const char* tname;
	const void* tbase;
};

class bad_cast : public exception {
public:
	bad_cast() { }
	// These virtual methods are defined in MWRTTI_bad_cast.cpp.
	virtual ~bad_cast();
	virtual const char* what() const;
};
} // namespace std

#endif
