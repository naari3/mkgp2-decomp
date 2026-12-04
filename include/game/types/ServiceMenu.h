#ifndef GAME_TYPES_SERVICEMENU_H
#define GAME_TYPES_SERVICEMENU_H

/* The service (test) menu; -1 opens the full menu (OpenFullServiceMenu). */
class ServiceMenu {
public:
    ServiceMenu(int page);
    virtual void Tick();
    virtual void Draw();
    virtual ~ServiceMenu();
    unsigned char pad04[12];
    int pageId;
    unsigned char pad14[0x278];
};

#endif /* GAME_TYPES_SERVICEMENU_H */
