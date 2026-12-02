/* Included by WarpZoneVector_Insert.cpp (-sym on). Inline helpers, generated
 * out of line right after WarpZoneVector_Insert that needs them; their .text
 * follows the main file's. */
extern "C" inline WarpZoneValue *WarpZoneArray_CopyBackwardImpl(WarpZoneValue *first, WarpZoneValue *last, WarpZoneValue *out) {
    while (last > first) { --out; --last; WarpZone_OperatorAssign_LinkerStub(out, last); }
    return out;
}
extern "C" inline WarpZoneValue *WarpZoneArray_CopyBackward(WarpZoneValue *first, WarpZoneValue *last, WarpZoneValue *out) {
    return WarpZoneArray_CopyBackwardImpl(first, last, out);
}
extern "C" inline void WarpZoneArray_UninitFillN(WarpZoneValue *p, unsigned long n, const WarpZoneValue *value) {
    for (; n != 0; ++p, --n) WarpZone_OperatorAssign_LinkerStub(p, value);
}
