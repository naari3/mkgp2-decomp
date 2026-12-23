#ifndef GAME_FLOWGPPLEASEITEMINFO_H
#define GAME_FLOWGPPLEASEITEMINFO_H
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
namespace nsFlowGpPlease {
class clItemInfoNode : public nsMenuUtil::clMenuNode {
public:
    clItemInfoNode(int id, int x) : nsMenuUtil::clMenuNode(0, 20), holder(new KartInfoPanel(0)) {
        holder->SetPos((float)x, lbl_806D9E40);
        ItemInfoPanel_SetItem(holder.get(), id, 1);
    }
    virtual ~clItemInfoNode() {}
    virtual void Draw();
    std::auto_ptr<KartInfoPanel> holder;
};
}

#endif
