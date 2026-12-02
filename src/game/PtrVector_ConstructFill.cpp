#include "game/PtrVector_ConstructFillPrivate.h"

static const char lbl_80369238[0x14] = "vector length error";

extern "C" void PtrVector_ConstructFill(PointerTable162 *s, unsigned long n, void *const &value) {
    if (n != 0) {
        if (n > 0x3fffffff) throw std::length_error(lbl_80369238);
        s->data = (void **)Alloc(n * sizeof(void *));
        void *v = value;
        s->count = n;
        s->capacity = n;
        void **p = s->data;
        for (unsigned long i = n; i != 0; --i) *p++ = v;
    }
}
