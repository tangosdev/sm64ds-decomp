#ifndef CTREEND_C_H
#define CTREEND_C_H

#include "types.h"

/* cLib's tree: a node with parent, first-child and sibling links, and the
 * container that holds the root. The class, member and method names are
 * NSMBW-decomp's (include/game/cLib/c_tree.hpp, source/dol/cLib/c_tree.cpp).
 * Its six definitions are this ROM's run 0x0203b358..0x0203b4dc in the
 * reverse of c_tree.cpp's definition order (mwccarm emits a file's .text
 * last definition first): getTreeNextNotChild, getTreeNext, removeTreeNode,
 * addTreeNode, forcedClear, the constructor.
 *
 * Two bodies are an older revision than NSMBW's. addTreeNode with no parent
 * refuses when the tree already has a root instead of chaining the node
 * after it, and removeTreeNode clears the root instead of passing it to the
 * next sibling. The links are public: fBase_c reads them directly. */
class cTreeNd_c {
public:
    cTreeNd_c();

    cTreeNd_c *getTreeNext() const;
    cTreeNd_c *getTreeNextNotChild() const;

    void forcedClear();

    cTreeNd_c *mpParent; /* 0x00 */
    cTreeNd_c *mpChild;  /* 0x04 */
    cTreeNd_c *mpPrev;   /* 0x08 */
    cTreeNd_c *mpNext;   /* 0x0c */
};

class cTreeMg_c {
public:
    bool addTreeNode(cTreeNd_c *node, cTreeNd_c *parent);
    bool removeTreeNode(cTreeNd_c *node);

    cTreeNd_c *mpRootNode; /* 0x00 */
};

#endif
