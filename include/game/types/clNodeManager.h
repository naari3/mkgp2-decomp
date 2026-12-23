#ifndef GAME_TYPES_CLNODEMANAGER_H
#define GAME_TYPES_CLNODEMANAGER_H
/* clNodeManager<K, V>: a name -> object map (std::map at +4) with a virtual
 * destructor. Its inline destructor is this header's .text under -sym on,
 * so it lands after the .cpp's functions (cLNormal3DWrap
 * __dt__31clNodeManager<Pc,P10clNormal3D>Fv), followed by the tree's
 * functions from the MSL headers. Nothing in the game inserts into the map:
 * only its constructor and destructor are in the image. */
extern "C++" {
#include <map>
}

template <class K, class V>
class clNodeManager {
public:
    virtual ~clNodeManager() {}

    std::map<K, V> m_map;
};

#endif
