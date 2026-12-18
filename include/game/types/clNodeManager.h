#ifndef GAME_TYPES_CLNODEMANAGER_H
#define GAME_TYPES_CLNODEMANAGER_H
/* clNodeManager<K, V>: a name -> object map (std::map at +4) with a virtual
 * destructor. Its inline destructor is this header's .text under -sym on,
 * so it lands after the .cpp's functions (cLNormal3DWrap __dt__31clNodeManager<Pc,P10clNormal3D>Fv). */

extern "C" void AssocTree_FreeAll(void *tree, void *node);

struct clNodeTree {
    ~clNodeTree()
    {
        if (m_root != 0) {
            AssocTree_FreeAll(this, m_root);
        }
    }

    int m_header;
    void *m_root;
};

struct clNodeMap {
    clNodeTree m_tree;
    int m_pad[2];
};

struct clNodeKeyCmp {};
struct clNodeAlloc {};
extern "C" void AssocTree_Init(void *tree, clNodeKeyCmp *cmp, clNodeAlloc *alloc);

template <class K, class V>
class clNodeManager {
public:
    clNodeManager()
    {
        clNodeKeyCmp cmp;
        clNodeAlloc alloc;
        AssocTree_Init(m_map, &cmp, &alloc);
    }
    virtual ~clNodeManager()
    {
        ((clNodeMap *)m_map)->~clNodeMap();
    }

    /* std::map<char *, clNormal3D *>; raw storage so that the ctor (an
     * out-of-line map ctor call) registers no member cleanup. */
    unsigned char m_map[0x10];
};

#endif
