/*
 * 0x8015B6D0..0x8015B70C: factory for the card browse scene (clCSSceneCardBrowse).
 * Real C++ new-expression for the DELETEPOINTER extab action; mangled
 * names are bridged in tools/extab_user_renames.json.
 */

struct clCSSceneCardBrowse {
    char _opaque[0x104];
    clCSSceneCardBrowse();
};

#pragma exceptions on

extern "C" clCSSceneCardBrowse *clCSSceneCardBrowse_Create(void) {
    return new clCSSceneCardBrowse;
}

#pragma exceptions reset
