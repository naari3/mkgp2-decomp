#ifndef GAME_TYPES_TRACKKEY_H
#define GAME_TYPES_TRACKKEY_H

/* One key of a joint animation track: the tracks are static data, ended by
 * a key with frame -1 (docs/notes/port_abi.md, "Word tables read as bytes"). */
typedef struct TrackKey {
    short frame;
    short reserved;
    float value;
} TrackKey;

/* The nine channel tracks of one joint (null where the channel does not
 * move), a joint name bound to its tracks, and a joint name bound to the
 * names of its child joints; the binding tables end with a null name. */
struct TrackSet {
    const TrackKey *translateX, *translateY, *translateZ;
    const TrackKey *rotateX, *rotateY, *rotateZ;
    const TrackKey *scaleX, *scaleY, *scaleZ;
    const TrackKey *GetTranslateX() const { return translateX; }
    const TrackKey *GetTranslateY() const { return translateY; }
    const TrackKey *GetTranslateZ() const { return translateZ; }
    const TrackKey *GetRotateX() const { return rotateX; }
    const TrackKey *GetRotateY() const { return rotateY; }
    const TrackKey *GetRotateZ() const { return rotateZ; }
    const TrackKey *GetScaleX() const { return scaleX; }
    const TrackKey *GetScaleY() const { return scaleY; }
    const TrackKey *GetScaleZ() const { return scaleZ; }
};
struct TrackBinding { const char *name; const TrackSet *tracks; };
struct ChildBinding { const char *name; const char *const *children; };

#endif
