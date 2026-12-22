#ifndef DEXTMODEL_C_H
#define DEXTMODEL_C_H

#include "types.h"
#include "BMD_File.h"
#include "math/Matrix.h"

/* The root of the model hierarchy, vtable at 0x0208e87c (_ZTV11dExtModel_c).
 *
 * The chain is dExtModel_c -> dExtSimpleModel_c -> (the dExtAnmModel_c family), with dExtCommonModel_c
 * and dExtShadowModel_c as further dExtModel_c-derived siblings. dExtSimpleModel_c derives from
 * dExtModel_c DIRECTLY: dExtSimpleModel_c::C2 calls dExtModel_c::C2 and then stores its own
 * vptr, one intermediate store, no more.
 *
 * VTABLE is read out of the ROM at 0x0208e87c:
 *
 *   slot 0  0x02017120  ~dExtModel_c (D1)
 *   slot 1  0x020170e8  ~dExtModel_c (D0)
 *   slot 2  0x00000000  DoSetFile -- null, so it is pure virtual here
 *
 * Slot 2 being real is pinned by dExtModel_c::SetFile (0x02016fd4), which
 * dispatches vtable+0x8 on a dExtModel_c*; every derived vtable (dExtCommonModel_c,
 * dExtSimpleModel_c) carries its DoSetFile override in that slot.
 *
 * THE KEY-FUNCTION RULE, AND WHY IT NO LONGER FORBIDS A REAL D1. The
 * destructor is declared first, which makes it the key function, and CW 1.2
 * emits the class vtable into whichever TU defines the key function --
 * colliding with the copy the module's gap object already supplies from ROM
 * data. That is why the D0/D1/D2 bodies in this family were all C translation
 * units that never saw the class: no TU defined the key function, so no vtable
 * was ever emitted. Same arrangement as fBase_c::InitResources, see
 * include/fBase_c.h and PR #974.
 *
 * tools/objisolate.py retired that constraint. It keeps the declared
 * function's .text, drops the vtable and typeinfo the TU emitted alongside it,
 * and rebinds the reference to the ROM's own carved-out _ZTV symbol, so a
 * key-function TU is eligible after all. The rule was real and not imagined:
 * run `python tools/eligible.py --no-isolate` and every D1 in this family that
 * has since become a real method drops straight back out of the eligible set.
 *
 * So every destructor variant may now be retained from a real `~Class()`
 * definition wherever the layout is known. D2 and D0 are compiler-generated,
 * not separately writable methods; the one-function intake format repeats the
 * real definition and objisolate keeps the enrolled ABI variant. dExtModel_c's
 * own D2/D0/D1 are now retained this way too: one destructor body owns the
 * model-file release, while the compiler supplies the vptr and delete paths.
 *
 * What has NOT changed is the declaration order. The destructor stays first,
 * because for a root class vtable slot order IS declaration order.
 *
 * LAYOUT evidence: dExtModel_c::C2 stores the vptr at +0x0 and zeroes +0x4;
 * the destructors Deallocate +0x4 when set; dExtSimpleModel_c::LoadAndSetFile stores the
 * loaded file at +0x4. The base ENDS at 0x8. Each derived class puts its
 * view of the components at +0x8 -- dExtSimpleModel_c EMBEDS a ModelComponents there,
 * while dExtCommonModel_c and dExtShadowModel_c store a ModelComponents POINTER (their
 * constructors then place their own fields from +0xc, inside what an
 * embedded struct would occupy, which is what rules the embed out of the
 * base). ApplyOpacity still addresses +0x8 blindly; see the note in its
 * source file.
 */

struct BCA_File;

/* One 0x34-byte runtime bone, the pose record ModelComponents::bones points
   at (one per BMD_Bone; BMD_File.h's 0x40-byte file record is a different
   type). func_020462d0 builds each from its file bone, the BCA sampler
   SampleBoneTrack overwrites the pose every frame, and UpdateBoneTransforms turns it
   into the bone's matrix. Visible to the C section below as well. */
struct ModelBone {
    u8 pad_00[0xc];
    /* 0x0c - 0x1000 is 1.0; the file bone's scale, or the BCA's */
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    /* 0x18 - nonzero when this bone or an ancestor carries a scale.
       func_020462d0 sets it from the file scale (any axis not 0x1000) and
       SampleBoneTrack from the BCA's scale tracks; each pass then ORs in the
       parent's (func_020462d0 itself, UpdateBoneTree after sampling).
       UpdateBoneTransforms builds the matrix without scale when it is 0, and
       RenderDisplayListGroup passes a scaled bone's matrix through Matrix3x3_NormalizeRows
       before drawing */
    u16 scaled;
    /* 0x1a - binary angles, the file bone's << 4; read with ldrh */
    u16 rotX;
    u16 rotY;
    u16 rotZ;
    s32 transX; /* 0x20 */
    s32 transY; /* 0x24 */
    s32 transZ; /* 0x28 */
    /* 0x2c/0x30 - an animation override, set by SetBoneAnim: when anim is
       non-null, UpdateBoneTree samples it at animFrame instead of the
       model's own animation, and hands it on down the rest of its walk */
    struct BCA_File *anim;
    u16 animFrame;
    u8 pad_32[0x2];
};

typedef char ModelBone_size_must_be_0x34[sizeof(struct ModelBone) == 0x34 ? 1 : -1];

#ifdef __cplusplus

/* 0x14 bytes, at +0x8 of a dExtSimpleModel_c (embedded) or behind +0x8 of a dExtCommonModel_c
   or dExtShadowModel_c (pointer to a pool entry from GetCommonModelComponents). The runtime
   view of a loaded model: built from the BMD file by func_020462d0,
   rendered by 0x020443c8. */
struct ModelComponents {
    BMD_File *modelFile;        /* 0x00 */
    BMD_Material *materials;    /* 0x04 - 0x30-byte records, flags at +0x24 */
    ModelBone *bones;           /* 0x08 - one per BMD_File bone */
    Matrix4x3 *transforms;      /* 0x0c - one per bone */
    Matrix4x3 *blendTransforms; /* 0x10 - mBlendBuffer, BlendBoneTransforms's blend target */

    void UpdateVertsUsingBones();               /* 0x02044dcc */
    void UpdateBones(BCA_File *file, int frame);
    void Render(Matrix4x3 *mat, const VecFx32 *scale); /* 0x020443c8 */

    /* Render's material bind and its two display-list submitters, and the
       two bone-tree walks. Under melonDS each one's r0 is the ModelComponents
       its caller runs on: Render's, UpdateVertsUsingBones', UpdateBones'
       (or the walk's own, recursing). */
    void RenderBillboardGroup(int, Matrix4x3 *, const VecFx32 *);
    void RenderDisplayListGroup(int, const VecFx32 *);
    void BindMaterial(int);
    void UpdateBoneTransforms(BMD_Bone *);
    void UpdateBoneTree(BMD_Bone *, BCA_File *, int);

    /* Material setters (src/engine/model/Model4.cpp). Set*(value) sets every
       material; SetMaterial*(value, index) sets one. BMD_Material::flags is
       its POLYGON_ATTR word: polygon mode in bits 4..5, back/front display in
       6..7, alpha in 16..20, polygon ID in 24..29. The colours are the low
       (diffuse, specular) or high (ambient, emission) half of
       diffuseAmbient / specularEmission. */
    void SetMaterialPolygonMode(int, int);
    void SetPolygonMode(int);
    void SetAlpha(unsigned int);
    void SetShadowMask(int);
    void SetShadowDraw(int, int);
    void SetMaterialPolygonID(int, int);
    void SetPolygonID(int);
    void SetMaterialDiffuse(unsigned int, int);
    void SetDiffuse(unsigned int);
    void SetMaterialAmbient(unsigned int, int);
    void SetAmbient(unsigned int);
    void SetMaterialEmission(unsigned int, int);
    void SetEmission(unsigned int);
    void SetMaterialAlpha(unsigned int, int);
    void SetMaterialTexGen(unsigned int, int);
    void BlendBoneTransforms(int);
};

struct dExtModel_c {
    /* 0x00 is the vptr, placed implicitly by the first virtual declaration. */
    BMD_File *modelFile;    /* 0x04 - owned; the destructors Deallocate it */

    /* DECLARED, NEVER DEFINED HERE, and that is the point -- same key-function
       reasoning as dExtSimpleModel_c (include/dExtSimpleModel_c.h). Left undeclared, the compiler
       synthesises this constructor and INLINES it into every derived
       constructor, emitting the vptr store + zero of modelFile straight into
       the caller. The ROM calls _ZN11dExtModel_cC2Ev (0x02017150) out of line
       instead, so the declaration is what makes a derived constructor
       reproduce. */
    dExtModel_c();

    /* --- vtable, in ROM order at 0x0208e87c. Do not reorder. --- */
    virtual ~dExtModel_c(); /* slots 0 (D1), 1 (D0) */
    virtual int DoSetFile(char *file, int a, int b) = 0;  /* slot 2, null here */

    /* --- non-virtual --- */
    /* RETURNS int, not void. The definition at 0x02016fd4 is eight
       instructions: load the vtable, `blx` slot 2 (DoSetFile, which returns
       int), then the epilogue -- r0 is never touched after the call, so it
       flows straight out. Callers corroborate: daShl_c::InitResources tests
       the result and bails on 0. */
    int SetFile(BMD_File *file, int a, int b);       /* dispatches DoSetFile */
    /* SetFile's loading twin (0x02016ff4; coined name): rebases the file's
       offsets, runs DoSetFile, and on success shrinks the file to its
       reported size. */
    int SetLoadedFile(BMD_File *, int, int);
    /* Retail callers pass two scalar words. The second is unused here;
       its unsigned type/name are reconstructed, not recovered source spelling.
       See notes/experiments/applyopacity-api-0920.md. */
    void ApplyOpacity(u32 opacity, u32);
};

typedef char ModelComponents_size_must_be_0x14[sizeof(ModelComponents) == 0x14 ? 1 : -1];
typedef char dExtModel_c_size_must_be_0x8[sizeof(dExtModel_c) == 0x8 ? 1 : -1];

#else

/* The same objects for C translation units, vptr written out explicitly. */
struct ModelComponents {
    struct BMD_File *modelFile;        /* 0x00 */
    struct BMD_Material *materials;    /* 0x04 */
    struct ModelBone *bones;           /* 0x08 */
    union Matrix4x3 *transforms;       /* 0x0c */
    union Matrix4x3 *blendTransforms;  /* 0x10 */
};

struct dExtModel_c {
    void **vtable;                     /* 0x00 */
    struct BMD_File *modelFile;        /* 0x04 */
};

#endif /* __cplusplus */

#endif /* DEXTMODEL_C_H */
