#ifndef GAME_TYPES_PTRVEC_H
#define GAME_TYPES_PTRVEC_H

/* The game's pointer vector (std::vector<T> laid out as cap/count/data):
 * PtrVec_InsertFill is its insert(pos, n, value), PtrVec_At its at(). */
extern "C" {
void PtrVec_InsertFill(void *v, void *pos, int n, const void *val);
void **PtrVec_At(void *vec, int index);
}

template <class T> struct PtrVecData {
    int cap;
    int count;
    T *data;
    PtrVecData() : cap(0), count(0), data(0) {}
    ~PtrVecData() {
        if (data) {
            operator delete(data);
        }
    }
};

template <class T> struct PtrVecBase : PtrVecData<T> {
    PtrVecBase() {}
    ~PtrVecBase() {}
};

template <class T> struct PtrVec : PtrVecBase<T> {
    PtrVec() {}
    ~PtrVec() {}
    T *begin() { return this->data; }
    T *end() { return this->data + this->count; }
    void push_back(const T &v) { PtrVec_InsertFill(this, end(), 1, &v); }
    T &at(int i) { return *(T *)PtrVec_At(this, i); }
    void DeleteAll() {
        for (T *it = begin(); it != end(); it++) {
            delete *it;
        }
    }
};

#endif /* GAME_TYPES_PTRVEC_H */
