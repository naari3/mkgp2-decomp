#ifndef GAME_TYPES_MENUNODEVECTOR_H
#define GAME_TYPES_MENUNODEVECTOR_H
/* The pieces of the MSL headers RankPanel_80144430.cpp uses: std::out_of_range
 * and stand-ins for std::vector<clMenuNode *> and std::auto_ptr<Cursor>.
 * Built with -sym on, their out-of-line copies (0x80145F04 ~auto_ptr,
 * 0x80145F9C ~vector, 0x80146000 at, 0x801460D0 ~out_of_range) land in this
 * header's own .text after the .cpp's, while extab keeps generation order. */
extern "C" {
void MemoryManager_TimedFree(void *p);
void *FUN_8003b120(unsigned long n);
void SharedPtr_Init(void *sp, void *p);
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
}
struct ExcStrRef {
    char *ptr;
    unsigned long *refs;
    ExcStrRef(void *p) { SharedPtr_Init(this, p); }
    ~ExcStrRef();
};
struct ExcStr {
    ExcStrRef value;
    ExcStr(const char *s) : value(FUN_8003b120(strlen(s) + 1)) {
        strcpy(value.ptr, s);
    }
};
namespace std {
struct exception {
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};
struct logic_error : exception {
    ExcStr msg;
    logic_error(const char *s) : msg(s) {}
    virtual const char *what() const;
};
struct out_of_range : logic_error {
    out_of_range(const char *s) : logic_error(s) {}
};

}
template <class T> struct PtrVector;
extern "C" void PtrVec_InsertFill(PtrVector<struct nsMenuUtil::clMenuNode *> *v, nsMenuUtil::clMenuNode **pos, int n, nsMenuUtil::clMenuNode *const *val);
template <class T> struct PtrVecStorage {
    int cap;
    int size;
    T *data;
    ~PtrVecStorage() { if (data) MemoryManager_TimedFree(data); }
};
template <class T> struct PtrVecBase : PtrVecStorage<T> {
    ~PtrVecBase() {}
};
template <class T> struct PtrVector : PtrVecBase<T> {
    PtrVector() { this->cap = 0; this->size = 0; this->data = 0; }
    ~PtrVector() {}
    T *begin() { return this->data; }
    T *end() { return this->data + this->size; }
    void push_back(const T &x) { PtrVec_InsertFill(this, end(), 1, &x); }
    T &at(unsigned long id);
};
template <class T> struct ScopedPtr {
    T *p;
    ScopedPtr(T *c) : p(c) {}
    T *operator->() { return p; }
    ~ScopedPtr() throw() { delete p; }
};
template <class T> T &PtrVector<T>::at(unsigned long id) {
    if (id >= this->size) {
        throw std::out_of_range("vector::at index out of range");
    }
    return this->data[id];
}
#endif
