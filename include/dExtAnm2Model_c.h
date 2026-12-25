#ifndef DEXTANM2MODEL_C_H
#define DEXTANM2MODEL_C_H

#include "types.h"
#include "dExtAnmModel_c.h"
#include "dExtFrameCtrl_c.h"

/* dExtAnmModel_c child that carries a SECOND dExtFrameCtrl_c as a data member (not a
 * base): its C1 builds otherAnim with dExtFrameCtrl_c::C1 after chaining
 * dExtAnmModel_c::C2. Vtable _ZTV15dExtAnm2Model_c at 0x0208e9b4 overrides only the
 * destructor pair; every other slot still points at the dExtAnmModel_c or
 * dExtSimpleModel_c implementation.
 *
 * THE DESTRUCTOR IS DECLARED FIRST. It is defined out of line in
 * src/engine/model/d_ext_model.cpp, which makes that file the key function
 * and emits the MI vtable group with its RTTI; the retail table stays
 * externalized. See include/dExtAnmModel_c.h for why the declaration stays first.
 *
 * Func_020162C4 keeps its placeholder name, but its body is SetAnim for
 * the second animation, fast path and all. It is a real member: speed is
 * the scalar fx32, so the symbol is _ZN15dExtAnm2Model_c13Func_020162C4EP8BCA_Fileiit,
 * as dExtAnmModel_c::SetAnim's is.
 */

#ifdef __cplusplus

struct dExtAnm2Model_c : dExtAnmModel_c {
    BCA_File *otherFile;             /* 0x64 - the second animation's BCA */
    dExtFrameCtrl_c otherAnim;       /* 0x68 - a member, built with dExtFrameCtrl_c::C1 */

    /* --- vtable order. Do not reorder. --- */
    virtual ~dExtAnm2Model_c(); /* slots 0 (D1), 1 (D0) */

    /* DECLARED, defined out of line in src/engine/model/d_ext_model.cpp as real
     * C++ -- complete-object context, hence C1. Init list `: otherFile(0)`
     * puts the scalar store BEFORE otherAnim's implicit construction, which
     * is the ROM's schedule; a body statement would come one call too late
     * (mem-initialisers run in declaration order, ahead of nothing here --
     * both stores are initialisation, not body). */
    dExtAnm2Model_c();

    /* --- non-virtual --- */
    void Copy(const dExtAnm2Model_c &src, char *newFile, BCA_File *newOtherFile);
    void Func_020162C4(BCA_File *animFile, int flags, fx32 speed, u16 startFrame);
    void OverrideBoneWithOtherAnim(int);
    void ClearBoneOverride(int);
};

typedef char dExtAnm2Model_c_size_must_be_0x78[sizeof(dExtAnm2Model_c) == 0x78 ? 1 : -1];

#endif /* __cplusplus */

#endif /* DEXTANM2MODEL_C_H */
