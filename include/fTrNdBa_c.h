#ifndef FTRNDBA_C_H
#define FTRNDBA_C_H

#include "cTreeNd_c.h"

struct fBase_c;

/* The framework's tree node: a cTreeNd_c that names the process owning it.
 * Every fBase_c carries one in its manager (the connect tree
 * fManager_c::m_connectManage links them). Class and member names are
 * NSMBW-decomp's (include/game/framework/f_tree_nd.hpp); the getters are its
 * inline casts back from the base links. */
class fTrNdBa_c : public cTreeNd_c {
public:
    fTrNdBa_c(fBase_c *owner) : mpOwner(owner) {}

    fTrNdBa_c *getTreeNext() const {
        return (fTrNdBa_c *)cTreeNd_c::getTreeNext();
    }
    fTrNdBa_c *getTreeNextNotChild() const {
        return (fTrNdBa_c *)cTreeNd_c::getTreeNextNotChild();
    }
    fTrNdBa_c *getParent() const { return (fTrNdBa_c *)mpParent; }
    fTrNdBa_c *getChild() const { return (fTrNdBa_c *)mpChild; }
    fTrNdBa_c *getBrNext() const { return (fTrNdBa_c *)mpNext; }

    fBase_c *mpOwner; /* 0x10 */
};

typedef char fTrNdBa_c_size_must_be_0x14[sizeof(fTrNdBa_c) == 0x14 ? 1 : -1];

#endif
