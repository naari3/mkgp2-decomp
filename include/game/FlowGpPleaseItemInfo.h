#ifndef GAME_FLOWGPPLEASEITEMINFO_H
#define GAME_FLOWGPPLEASEITEMINFO_H
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
#include "game/types/clMenuNode.h"
#include "game/types/ItemInfoPanel.h"
}
/* A menu row of clFlowGpPlease that shows one item's info panel at (x, 370). */
namespace nsFlowGpPlease {
class clItemInfoNode : public nsMenuUtil::clMenuNode {
public:
    clItemInfoNode(int id, int x) : nsMenuUtil::clMenuNode(0, 20), holder(new ItemInfoPanel(0)) {
        holder->SetPos((float)x, 370.0f);
        holder->SetItem(id, 1);
    }
    virtual ~clItemInfoNode() {}
    virtual void Draw();
    std::auto_ptr<ItemInfoPanel> holder;
};
}

#endif
