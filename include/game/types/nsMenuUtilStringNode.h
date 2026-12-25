#ifndef GAME_TYPES_NSMENUUTILSTRINGNODE_H
#define GAME_TYPES_NSMENUUTILSTRINGNODE_H
/* nsMenuUtil::clStringNode (RTTI): one line of text as a menu row. Its
 * destructor and Draw are inline in the original: game/clFlowCard.cpp, the
 * first unit that builds one, keeps the weak copies and the table (it
 * defines NSMENUUTIL_STRINGNODE_INLINE and the two functions in its
 * flowcard/ headers); later units see them out of line. The includer provides
 * TextManager and the TexMgr_* functions; the track and scale constants
 * are MENUNODE_ONE / MENUNODE_ZERO (types/nsMenuUtilNodes.h). Callers pass
 * delay 20 (clFlowBtPlease, clCSSceneAccoladeTA) or 0 (clFlowCard). */
#include "game/types/nsMenuUtilNodes.h"

namespace nsMenuUtil {

class clStringNode : public clMenuNode {
public:
    /* A line of two-byte (Shift-JIS) characters, and a plain string. */
    clStringNode(float x, float y, const unsigned short *str, int delay = 0) : clMenuNode(0, delay), text() {
        tracks[3].SetAll(x, x, MENUNODE_ONE, MENUNODE_ZERO, x);
        tracks[4].SetAll(y, y, MENUNODE_ONE, MENUNODE_ZERO, y);
        text.font = 1;
        text.SetAlign(1);
        text.SetTextureW(str);
        text.ApplyAlign();
        red = 255;
        green = 255;
        blue = 255;
        scale = MENUNODE_ONE;
        layer = 7;
    }
    clStringNode(float x, float y, const char *str, int delay = 0) : clMenuNode(0, delay), text() {
        tracks[3].SetAll(x, x, MENUNODE_ONE, MENUNODE_ZERO, x);
        tracks[4].SetAll(y, y, MENUNODE_ONE, MENUNODE_ZERO, y);
        text.font = 1;
        text.SetAlign(1);
        text.SetTexture(str);
        text.ApplyAlign();
        red = 255;
        green = 255;
        blue = 255;
        scale = MENUNODE_ONE;
        layer = 7;
    }
    void SetSpacing(int spacing) {
        text.advance = spacing;
        text.ApplyAlign();
    }
#ifdef NSMENUUTIL_STRINGNODE_INLINE
    inline virtual ~clStringNode();
    inline virtual void Draw();
#else
    virtual ~clStringNode();
    virtual void Draw();
#endif
    TextManager text;
    int layer;
    unsigned char red, green, blue;
    char pad2BF;
    float scale;
};

}

#endif /* GAME_TYPES_NSMENUUTILSTRINGNODE_H */
