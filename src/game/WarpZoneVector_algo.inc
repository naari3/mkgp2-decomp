/* Included by WarpZoneVector_Insert.cpp (-sym on). Inline helpers, generated
 * out of line right after WarpZoneVector_Insert that needs them; their .text
 * follows the main file's. */
extern "C" inline WarpZone *WarpZoneArray_CopyBackwardImpl(WarpZone *first, WarpZone *last, WarpZone *out) {
    while (last > first) { --out; --last; WarpZone_OperatorAssign_LinkerStub(out, last); }
    return out;
}
extern "C" inline WarpZone *WarpZoneArray_CopyBackward(WarpZone *first, WarpZone *last, WarpZone *out) {
    return WarpZoneArray_CopyBackwardImpl(first, last, out);
}
extern "C" inline void WarpZoneArray_UninitFillN(WarpZone *p, unsigned long n, const WarpZone *value) {
    for (; n != 0; ++p, --n) WarpZone_OperatorAssign_LinkerStub(p, value);
}
