#ifndef GAME_FLOWGPPLEASEITEMINFO_H
#define GAME_FLOWGPPLEASEITEMINFO_H
namespace nsFlowGpPlease {
class clItemInfoNode : public nsMenuUtil::clMenuNode {
public:
    clItemInfoNode(int id, int x) : nsMenuUtil::clMenuNode(0, 20), holder(new KartInfoPanel(0)) {
        KartInfoPanel_SetPos(holder.p, (float)x, lbl_806D9E40);
        ItemInfoPanel_SetItem(holder.p, id, 1);
    }
    virtual ~clItemInfoNode() {}
    virtual void Draw();
    GpPayloadHolder holder;
};
}

#endif
