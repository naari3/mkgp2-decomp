#ifndef GAME_FACEPTRVEC_H
#define GAME_FACEPTRVEC_H

/* The vector of SpecialFaceNative pointers of clPlaneHitManager
 * (clPlaneHitManager.cpp) and its insert/reserve helpers. Under -sym on
 * ~FacePtrVec and the helpers go to this header's .text. Needs
 * SpecialFaceNative, Alloc, operator delete and std::length_error
 * (game/WarpZoneInsertPrivate.h) declared first. */

struct FacePtrStorage {
    unsigned int capacity, count;
    SpecialFaceNative **data;
    FacePtrStorage() : capacity(0), count(0), data(0) {}
    ~FacePtrStorage() { if (data) operator delete(data); }
};
struct FacePtrMid : FacePtrStorage { ~FacePtrMid() {} };
struct FacePtrVec : FacePtrMid { ~FacePtrVec() {} };

static inline void FaceCopyBackward(SpecialFaceNative **first,
        SpecialFaceNative **last, SpecialFaceNative **result) {
    while (last > first) *--result = *--last;
}

static inline SpecialFaceNative **FaceCopyForward(SpecialFaceNative **first, SpecialFaceNative **last, SpecialFaceNative **result) {
    while (first < last) *result++ = *first++;
    return result;
}

#pragma dont_inline on
extern "C" void PtrVec_Reserve(void *storage, unsigned int capacity) {
    FacePtrStorage *s = (FacePtrStorage *)storage;
    if (capacity > s->capacity) {
        if (capacity > 0x3fffffff) throw std::length_error("vector::reserve length error");
        SpecialFaceNative **old = s->data;
        s->data = (SpecialFaceNative **)Alloc(capacity * 4);
        if (old) {
            SpecialFaceNative **end = old + s->count, **p = old, **out = s->data;
            while (p < end) *out++ = *p++;
            operator delete(old);
        }
        s->capacity = capacity;
    }
}

extern "C" void PtrVec_InsertFill(void *storage, SpecialFaceNative **position,
        unsigned int n, SpecialFaceNative **value) {
    FacePtrStorage *s = (FacePtrStorage *)storage;
    if (n != 0) {
        if (n > 0x3fffffff || s->count > 0x3fffffff - n) throw std::length_error("vector::insert length error");
        SpecialFaceNative **old;
        unsigned int size = s->count + n;
        if (size <= s->capacity) {
            SpecialFaceNative **source = value;
            unsigned int tail = (s->data + s->count) - position;
            SpecialFaceNative **end = s->data + s->count;
            if (end - (tail - n) <= value && value < end) source += n;
            if (tail != 0) {
                FaceCopyBackward(position, end, end + n);
            }
            SpecialFaceNative **out = position;
            for (unsigned int i = n; i; --i) *out++ = *source;
            s->count += n;
        } else {
            old = s->data;
            int offset = position - old;
            unsigned int capacity = s->capacity ? s->capacity : 1;
            while (size > capacity) {
                if (capacity < 0x1fffffff) capacity *= 2;
                else capacity = 0x3fffffff;
            }
            s->data = (SpecialFaceNative **)Alloc(capacity * 4);
            SpecialFaceNative **out = s->data + offset;
            for (unsigned int i = n; i; --i) *out++ = *value;
            if (old) {
                FaceCopyForward(old, old + offset, s->data);
                SpecialFaceNative **end = old + s->count;
                SpecialFaceNative **result = s->data + offset + n;
                FaceCopyForward(old + offset, end, result);
                operator delete(old);
            }
            s->count = size;
            s->capacity = capacity;
        }
    }
}

#pragma dont_inline reset

#endif
