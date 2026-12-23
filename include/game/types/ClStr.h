#ifndef GAME_TYPES_CLSTR_H
#define GAME_TYPES_CLSTR_H

/* MSL's reference-counted string pointer, the message of std::logic_error
 * (std::_RefCountedPtr<char, std::_Array<char> >; its destructor's symbol
 * names the template). Other units still spell it with their own names:
 * RefCountedCString (STLContainer.cpp), WarpErrorString. */
namespace std {
template <class T> struct _Array {};
template <class T, class D> struct _RefCountedPtr {
    T *ptr;
    unsigned long *refs;
    _RefCountedPtr(T *p);
    ~_RefCountedPtr();
};
}
typedef std::_RefCountedPtr<char, std::_Array<char> > ClStr;

#endif /* GAME_TYPES_CLSTR_H */
