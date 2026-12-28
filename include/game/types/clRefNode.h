#ifndef GAME_TYPES_CLREFNODE_H
#define GAME_TYPES_CLREFNODE_H

/* A shared object with its name and the number of its users. The members are
 * defined in cLNormal3DWrap.cpp, the only file that uses the template. */
extern "C++" {
template <class K, class V>
class clRefNode {
public:
    K GetArchive();
    V GetInstance();
    void IncRefcount();
    int DecRefcountToZero();
    clRefNode(K key, V instance);
    ~clRefNode() {}
    void SetInstance(V instance);

    K m_archive;
    V m_instance;
    int m_refcount;
};
}

#endif /* GAME_TYPES_CLREFNODE_H */
