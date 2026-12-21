//cpp
/* cLib's tree, cTreeNd_c and cTreeMg_c (include/cTreeNd_c.h), arm9
 * 0x0203b358..0x0203b4dc: NSMBW-decomp's c_tree.cpp, in its definition
 * order. mwccarm emits .text in reverse source order, so the constructor
 * lands last in the ROM and getTreeNextNotChild first.
 *
 * Every fBase_c's connect node (fTrNdBa_c, include/fTrNdBa_c.h) is one of
 * these, and fManager_c::m_connectManage is the tree. Below the run,
 * func_0203b2ec and its neighbours are cLib's two-word list, a different
 * node shape. forcedClear clears the four links and leaves fTrNdBa_c's owner
 * at +0x10 alone; fTrNdBa_c's constructor writes that one.
 *
 * leftovers:
 * - The file keeps its old stem; NSMBW's is c_tree.cpp.
 */
#include "cTreeNd_c.h"

cTreeNd_c::cTreeNd_c()
{
    forcedClear();
}

void cTreeNd_c::forcedClear()
{
    mpParent = 0;
    mpChild = 0;
    mpPrev = 0;
    mpNext = 0;
}

/* Hang node under parent, after its last child; with no parent, make it the
   root, unless the tree has one. */
bool cTreeMg_c::addTreeNode(cTreeNd_c *node, cTreeNd_c *parent)
{
    cTreeNd_c *last;
    cTreeNd_c *next;
    if (node != 0) {
        if (parent != 0) {
            node->mpParent = parent;
            last = parent->mpChild;
            if (last == 0) {
                parent->mpChild = node;
            } else {
                next = last->mpNext;
                while (next != 0) {
                    last = next;
                    next = next->mpNext;
                }
                last->mpNext = node;
                node->mpPrev = last;
            }
        } else {
            if (mpRootNode != 0)
                return false;
            mpRootNode = node;
        }
    } else {
        /* The else arm places this return ahead of the shared return true,
           as the ROM lays it out. */
        return false;
    }
    return true;
}

/* Unlink a childless node from its siblings and parent. */
bool cTreeMg_c::removeTreeNode(cTreeNd_c *node)
{
    if (node != 0) {
        if (node->mpChild != 0)
            return false;
        if (node->mpPrev != 0) {
            node->mpPrev->mpNext = node->mpNext;
        } else {
            if (node->mpParent != 0) {
                node->mpParent->mpChild = node->mpNext;
            } else {
                mpRootNode = 0;
            }
        }
        if (node->mpNext != 0) {
            node->mpNext->mpPrev = node->mpPrev;
        }
        node->mpPrev = 0;
        node->mpNext = 0;
        node->mpParent = 0;
    } else {
        /* Same layout as addTreeNode: return false sits before return true. */
        return false;
    }
    return true;
}

/* The pre-order successor of this node: its first child, else the first node
 * after its subtree. fBase_c::checkChildProcessCreateState and the connect
 * tree's walk step with it. */
cTreeNd_c *cTreeNd_c::getTreeNext() const
{
    cTreeNd_c *child = mpChild;
    if (child == 0)
        child = getTreeNextNotChild();
    return child;
}

/* The first node after this node's subtree: its next sibling, else the next
 * sibling of the nearest ancestor that has one; 0 past the root. */
cTreeNd_c *cTreeNd_c::getTreeNextNotChild() const
{
    cTreeNd_c *parent;
    if (mpNext)
        return mpNext;
    parent = mpParent;
    while (parent) {
        if (parent->mpNext)
            return parent->mpNext;
        parent = parent->mpParent;
    }
    return 0;
}
