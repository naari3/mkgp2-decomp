#ifndef GAME_TYPES_TRACKKEY_H
#define GAME_TYPES_TRACKKEY_H

/* One key of a joint animation track: the tracks are static data, ended by
 * a key with frame -1 (docs/notes/port_abi.md, "Word tables read as bytes"). */
typedef struct TrackKey {
    short frame;
    short reserved;
    float value;
} TrackKey;

#ifdef __cplusplus
/* The nine channel tracks of one joint (null where the channel does not
 * move), a joint name bound to its tracks, and a joint name bound to the
 * names of its child joints; the binding tables end with a null name. */
struct TrackSet { const TrackKey *channels[9]; };
struct TrackBinding { const char *name; const TrackSet *tracks; };
struct ChildBinding { const char *name; const char *const *children; };
#endif

#endif
