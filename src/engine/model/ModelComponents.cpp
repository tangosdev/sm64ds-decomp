//cpp
/* ModelComponents -- the bone/skeleton half of a loaded model (transforms at
 * +0x0c rebuilt from the BMD bone list), arm9 0x020443c8..0x0204547c,
 * 14 functions: Render, RenderBillboardGroup, RenderDisplayListGroup, BindMaterial,
 * UpdateVertsUsingBones, UpdateBones, UpdateBoneTree + 7 helpers.
 * The file takes the class name already used in the tree (include/dExtModel_c.h),
 * per Juan 2026-10-11.
 *
 * SCOPE: func_02044334 above Render stays out (a different object, PURE-C).
 * UpdateBoneTree is the bone-tree walk UpdateBones forwards to. Next above is
 * SampleBoneTrack.cpp, a dExtSimpleModel_c leftover, and it stays out.
 *
 * mwccarm emits .text in reverse source order here, so definitions run from
 * the highest address (UpdateBoneTree) down to the lowest (Render).
 * Descending order defines every in-span callee before its callers, so only
 * out-of-span callees need extern declarations.
 *
 * UpdateBoneTransforms and UpdateBoneTree read the file bone as BMD_Bone; only
 * CalcBindMatrices still takes the local Node view of it. The
 * CalcInverseBindMatrices Matrix4x3 typedef is dropped for include/dExtModel_c.h's; both
 * bodies use it opaquely through pointers. Five helpers are ModelComponents
 * members: under melonDS, r0 at RenderBillboardGroup, RenderDisplayListGroup and
 * BindMaterial is always the `this` of the Render that called them, and r0
 * at UpdateBoneTransforms and UpdateBoneTree is the `this` of UpdateVertsUsingBones,
 * UpdateBones or dExtSimpleModel_c::Virtual10's embedded components (or the
 * walk's own, recursing). The rest stay free functions:
 * Matrix4x3_FromRotationTranslation writes a stack matrix, and the others were
 * not observed. BlendBoneTransforms's UpdateVertsUsingBones call is spelled as
 * the member it is (dExtModel_c.h); the mangled extern the shard used would be
 * a new local redeclaration of a header member.
 */
/* leftovers:
 * - Render is the member dExtModel_c.h declares; it walks modelFile->bones as
 *   BMD_Bone and materials as BMD_Material (BMD_File.h).
 * - MeshPart/MeshEntry are RenderBillboardGroup's Part/Entry renamed: RenderDisplayListGroup's
 *   same-named records differ. The default scale is a VecFx32 copy-init of
 *   data_02099f88, the ROM's ldm/stm copy; an assignment scalarizes.
 * - RenderBillboardGroup builds its matrices row by row through Matrix4x3's row[]
 *   view, a VecFx32 per row, so VEC_Normalize takes a row as it is. The
 *   transforms, its local copies and the scratch 3x3 are all the SDK's
 *   MtxFx43/MtxFx33 under the game's names (issue #5894). Its
 *   VecFx32 argument is Render's scale (data_02099f88, {1.0, 1.0, 1.0}, when
 *   null); callers hand it a Vector3 or a POD snapshot alike.
 * - CalcBindMatrices takes `struct Node *`, BMD_Bone under another name (same
 *   fields, same 0x40 stride). Its mangled symbol carries the tag, so
 *   retiring Node renames the symbol.
 * - UpdateBoneTree passes SampleBoneTrack the bone's BCA_File track record; the
 *   int casts at that call fit the local extern's spelling, which is a banked
 *   declaration disagreement with the Ctx/Src definition.
 * - BindMaterial's halfSizes[] is block-copied from data_02099f94 (the
 *   ROM's +0x284 load relocates against the table, so an init-list's
 *   anonymous .rodata would be a WRONG-DEST), and it reads materials through
 *   the local MaterialState: dExtModel_c.h types the pointer as the file's
 *   BMD_Material, whose layout the runtime record does not share.
 * - Render passes BindMaterial the material index it already holds in r1,
 *   so the call emits no argument move.
 * - RenderBillboardGroup's z-prefixed zero temps and the two/three constants keep the
 *   ROM's register schedule; the compact human form does not emit them.
 */
#include "BCA_File.h"
#include "dExtModel_c.h"
#include "types.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_trig.h"
#include "math/MtxStack.h"
#include "nitro/gx/g3imm.h"
#include "nitro/gx/g3imm_cmd.h"

#include "nitro/os/cache.h"
#include "nitro/mi/dma.h"
#include "nitro/gx/g3_util.h"
#include "math/CalcLib.h"

/* The four-pointer block at BMD_File::skin (UpdateFileOffsets rebases all
   four). */
struct Sub {
    unsigned char *bytes;
    unsigned short *halfs;
    unsigned short *ranges; /* +8: {count, first} pairs, one per BMD_File::numWeightedMatrices
                               matrix (UpdateWeightedMatrices) */
    Matrix4x3 *blk;
};

/* The file bone (BMD_Bone) as CalcBindMatrices reads it. The three links count
   in bones from this one: parent, first child, next sibling, 0 for none. */
struct Node {
    s16 id; /* 0x00 - BMD_Bone::id, read as a halfword */
    s16 pad_02[3];
    s16 parentOffset;  /* 0x08 */
    s16 childOffset;   /* 0x0a */
    s16 siblingOffset; /* 0x0c */
    s16 pad_0e;
    int scaleX, scaleY, scaleZ; /* 0x10 */
    u16 rotX, rotY, rotZ;       /* 0x1c - << 4 is the binary angle */
    s16 pad_22;
    int transX, transY, transZ; /* 0x24 */
    u8 pad_30[0x10];
};


struct Buf8 { s16 v[8]; };
struct MeshPart {
    int count;
    unsigned char *ids;
    u32 dlSize;
    const void *dl;
};
struct MeshEntry {
    int count;
    struct MeshPart* part;
};

/* The 0x30-byte runtime material ModelComponents::materials points at.
   func_020462d0 (Model4.cpp) builds one from each file BMD_Material, so the
   layout is not BMD_Material's: dExtModel_c.h types the pointer as the file
   record, and UpdateTexPatAnim reads the same record as its MaterialState. The
   texture SRT words at 0x08..0x18 are the ones UpdateTexSRTAnim (BTA) animates. */
struct MaterialState {
    u32 textureId;     /* 0x00 - index into BMD_File::textures */
    u32 paletteId;     /* 0x04 - index into BMD_File::palettes */
    fx32 texScaleS;    /* 0x08 */
    fx32 texScaleT;    /* 0x0c */
    u16 texRotation;   /* 0x10 - 4096 to the turn */
    u16 pad_12;        /* 0x12 */
    fx32 texTransS;    /* 0x14 */
    fx32 texTransT;    /* 0x18 */
    u32 texImageParam; /* 0x1c - the file's word ORed with the texture's flags */
    u32 texPlttBase;   /* 0x20 */
    u32 polygonAttr;   /* 0x24 - bit 31 hides the material (Render) */
    u32 difAmb;        /* 0x28 */
    u32 speEmi;        /* 0x2c */
};

extern "C" {
void Matrix4x3_FromScaleRotationTranslation(Matrix4x3 *out, int sa, int sb, int sc, u16 ax, u16 ay,
                                            u16 az, int tx, int ty, int tz);
void Matrix4x3_AddScaledProduct(const Matrix4x3 *m0, const Matrix4x3 *m1, Matrix4x3 *dst, fx32 t);
void Matrix4x3_Blend(const Matrix4x3 *m0, const Matrix4x3 *m1, Matrix4x3 *dst, int t);
}

struct Ctx;
struct Src;
struct Dst;
void SampleBoneTrack(Ctx *a, Src *b, int c, Dst *elem);

/* Unit scale Render copies, and the half-extent steps BindMaterial copies. */
#pragma cplusplus off
VecFx32 data_02099f88 = {0x1000, 0x1000, 0x1000};
struct Buf8 data_02099f94 = {{4, 8, 16, 32, 64, 128, 256, 512}};
#pragma cplusplus on
extern int data_020a4bd4;
/* Identity, used when Render is given no matrix. */
extern const Matrix4x3 data_02082190 = {0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0};
/* The matrix Render was given, or the identity when it was given none. */
extern const Matrix4x3 *data_020a4bd0;
extern u8 data_020a4bbc;
extern s16 data_020a4bc0;
extern s16 data_020a4bc4;

/* Bone-tree walk at 0x020453c0. UpdateBones forwards here. Samples each
 * bone's pose with SampleBoneTrack (which stays out) from the model's
 * animation, or from the bone's own override once one is met, ORs in the
 * parent's scaled flag, and recurses on the node's child and sibling slots. */
void ModelComponents::UpdateBoneTree(BMD_Bone *fileBone, BCA_File *file, int frame) {
    int idx = fileBone->id;
    ModelBone *bone = &bones[idx];
    BCA_File *anim = file;
    if (bone->anim != 0) {
        anim = bone->anim;
        frame = bone->animFrame;
    }
    SampleBoneTrack((Ctx *)anim, (Src *)&anim->boneTracks[idx], frame, (Dst *)bone);
    bone->scaled |= bone[fileBone->parentOffset].scaled;
    if (fileBone->childOffset != 0)
        UpdateBoneTree(fileBone + fileBone->childOffset, anim, frame);
    if (fileBone->siblingOffset != 0)
        UpdateBoneTree(fileBone + fileBone->siblingOffset, anim, frame);
}

/* ModelComponents::UpdateBones(BCA_File*, int) at 0x02045394 -- apply a bone
 * animation frame. Forwards to UpdateBoneTree with this, the BMD bone table
 * (modelFile->bones), the BCA file, and the frame index. */
void ModelComponents::UpdateBones(BCA_File *file, int frame)
{
    UpdateBoneTree(modelFile->bones, file, frame);
}

void ModelComponents::BlendBoneTransforms(int arg) {
    unsigned int i;
    Matrix4x3 *save = transforms;
    Matrix4x3 *blend = blendTransforms;

    transforms = blend;
    UpdateVertsUsingBones();
    transforms = save;

    for (i = 0; i < modelFile->numBones; i++)
        Matrix4x3_Blend(&transforms[i], &blend[i], &transforms[i], arg);
}

void Matrix4x3_FromRotationTranslation(Matrix4x3 *out, int ax, int ay, int az, int tx, int ty,
                                       int tz) {
    int a0 = FX_SinIdx(ax >> 4);
    int a1 = FX_CosIdx(ax >> 4);
    int b0 = FX_SinIdx(ay >> 4);
    int b1 = FX_CosIdx(ay >> 4);
    int c0 = FX_SinIdx(az >> 4);
    int c1 = FX_CosIdx(az >> 4);
    int p00 = (int)(((s64)a0 * c0) >> 12);
    int p11 = (int)(((s64)a1 * c1) >> 12);
    int p01 = (int)(((s64)a0 * c1) >> 12);
    int p10 = (int)(((s64)a1 * c0) >> 12);

    out->r.m[0][0] = (int)(((s64)b1 * c1) >> 12);
    out->r.m[0][1] = (int)(((s64)b1 * c0) >> 12);
    out->r.m[0][2] = -b0;
    out->r.m[1][0] = FX_MUL(b0, p01) - p10;
    out->r.m[1][1] = p11 + FX_MUL(b0, p00);
    out->r.m[1][2] = (int)(((s64)b1 * a0) >> 12);
    out->r.m[2][0] = p00 + FX_MUL(b0, p11);
    out->r.m[2][1] = FX_MUL(b0, p10) - p01;
    out->r.m[2][2] = (int)(((s64)b1 * a1) >> 12);
    out->t.x = tx;
    out->t.y = ty;
    out->t.z = tz;
}

void ModelComponents::UpdateBoneTransforms(BMD_Bone *fileBone) {
    Matrix4x3 m;
    int a = fileBone->id;
    ModelBone *bone = &bones[a];
    if (bone->scaled == 0) {
        Matrix4x3_FromRotationTranslation(&m, bone->rotX, bone->rotY, bone->rotZ, bone->transX,
                                          bone->transY, bone->transZ);
    } else {
        Matrix4x3_FromScaleRotationTranslation(&m, bone->scaleX, bone->scaleY, bone->scaleZ,
                                               bone->rotX, bone->rotY, bone->rotZ, bone->transX,
                                               bone->transY, bone->transZ);
    }
    MTX_Concat43(&m, &transforms[a + fileBone->parentOffset], &transforms[a]);
    if (fileBone->childOffset != 0)
        UpdateBoneTransforms(fileBone + fileBone->childOffset);
    if (fileBone->siblingOffset != 0)
        UpdateBoneTransforms(fileBone + fileBone->siblingOffset);
}

/* ModelComponents::UpdateVertsUsingBones() at 0x0204504c -- reset the per-bone
 * transform array to identity, then rebuild vertex positions from the BMD
 * bone list via UpdateBoneTransforms. The bones pointer passed to the helper is
 * modelFile->bones (BMD_File @0x08), not the ModelComponents::bones field. */
void ModelComponents::UpdateVertsUsingBones()
{
    MTX_Identity43_(transforms);
    UpdateBoneTransforms(modelFile->bones);
}

void CalcBindMatrices(void *g, struct Node *n) {
    Matrix4x3 m;
    s16 a = n->id;
    Matrix4x3_FromScaleRotationTranslation(
        &m, n->scaleX, n->scaleY, n->scaleZ, (u16)((unsigned)n->rotX << 4),
        (u16)((unsigned)n->rotY << 4), (u16)((unsigned)n->rotZ << 4), n->transX, n->transY,
        n->transZ);
    {
        Matrix4x3 *t = ((struct Sub *)((BMD_File *)g)->skin)->blk;
        MTX_Concat43(&m, &t[a + n->parentOffset], &t[a]);
    }
    if (n->childOffset != 0)
        CalcBindMatrices(g, n + n->childOffset);
    if (n->siblingOffset != 0)
        CalcBindMatrices(g, n + n->siblingOffset);
}

void BMD_File::CalcInverseBindMatrices() {
    if (!numWeightedMatrices)
        return;
    Matrix4x3 *matrices = ((struct Sub *)skin)->blk;
    MTX_Identity43_(matrices);
    CalcBindMatrices(this, (struct Node *)bones);
    for (u32 i = 0; i < numBones; i++) {
        Matrix4x3 *mat = &((struct Sub *)skin)->blk[i];
        MTX_Inverse43(mat, mat);
    }
    DC_StoreAll();
}

void BlendWeightedMatrix(ModelComponents *self, int count, int base, Matrix4x3 *out) {
    int i;
    BMD_File *in = self->modelFile;
    out->r.m[0][0] = 0;
    out->r.m[0][1] = 0;
    out->r.m[0][2] = 0;
    out->r.m[1][0] = 0;
    out->r.m[1][1] = 0;
    out->r.m[1][2] = 0;
    out->r.m[2][0] = 0;
    out->r.m[2][1] = 0;
    out->r.m[2][2] = 0;
    out->t.x = 0;
    out->t.y = 0;
    out->t.z = 0;
    for (i = 0; i < count; i++) {
        struct Sub *sub = (struct Sub *)in->skin;
        int idx = base + i;
        unsigned short lh = sub->halfs[idx];
        unsigned char b = sub->bytes[idx];
        Matrix4x3_AddScaledProduct(&self->transforms[lh], &sub->blk[lh], out, b << 4);
    }
}

void UpdateWeightedMatrices(ModelComponents *self) {
    unsigned int i;
    Matrix4x3 *dst;
    BMD_File *tbl;
    tbl = self->modelFile;
    dst = &self->transforms[tbl->numBones];
    for (i = 0; i < tbl->numWeightedMatrices; i++) {
        unsigned short *arr = ((struct Sub *)tbl->skin)->ranges;
        BlendWeightedMatrix(self, arr[2 * i], arr[2 * i + 1], dst);
        dst++;
    }
}

/* Material bind at 0x02044b30, called by Render before each display list:
 * sends material idx's polygon attributes, colours and texture parameters to
 * the geometry engine, keeps the texture-coordinate generation mode in
 * data_020a4bbc, and sets up that mode's texture transform. */
void ModelComponents::BindMaterial(int idx) {
    const MaterialState &mat = ((const MaterialState *)materials)[idx];

    REG_POLYGON_ATTR = mat.polygonAttr;
    REG_DIF_AMB = mat.difAmb;
    REG_SPE_EMI = mat.speEmi;
    reg_G3_TEXPLTT_BASE = mat.texPlttBase;
    u32 texImageParam = mat.texImageParam;
    reg_G3_TEXIMAGE_PARAM = texImageParam;

    data_020a4bbc = texImageParam >> 30;
    switch (data_020a4bbc) {
    case GX_TEXGEN_TEXCOORD: {
        /* Load the texture SRT as the texture matrix: the rotation is
           corrected for the texture's aspect ratio and the translation is
           scaled by its size. */
        G3_MtxMode(GX_MTXMODE_TEXTURE);

        /* The volatile read keeps textureId's load ahead of the textures
           pointer's. Read plainly -- in the subscript, through a named
           local, beside a named textures/file local, through an inline
           accessor, or at any statement position tried -- the ROM's
           `ldr r5,[r7]; ldr r4,[r4,#0x18]; mla r6,r5,r0,r4` at +0xa8 comes
           out with the two loads and their registers swapped (3 words).
           Re-measured (#821 r17): the id loaded into the dead texImageParam,
           a pointer `textures + textureId`, or the rotation index in its own
           local ahead of tex are each 3 words off; tex after sin/cos is 7. */
        /* Kept (#821 r79): a static TextureIdOf(mat) accessor in the subscript, textures +
           textureId, and a BMD_Texture pointer are each 3 words off. */
        u32 textureId = *(volatile const u32 *)&mat.textureId;
        const BMD_Texture &tex = modelFile->textures[textureId];
        s16 sin = FX_SinIdx((u16)(mat.texRotation << 4) >> 4);
        s16 cos = FX_CosIdx((u16)(mat.texRotation << 4) >> 4);
        int sSin = (int)(((s64)mat.texScaleS * sin) >> 12);
        int sCos = (int)(((s64)mat.texScaleS * cos) >> 12);
        int tSin = (int)(((s64)mat.texScaleT * sin) >> 12);
        int tCos = (int)(((s64)mat.texScaleT * cos) >> 12);
        int width = tex.width;
        int height = tex.height;

        Matrix4x3 mtx;
        mtx.row[0].x = sCos;
        mtx.row[0].y = tSin * -height / width;
        mtx.row[0].z = 0;
        mtx.row[1].x = sSin * width / height;
        mtx.row[1].y = tCos;
        mtx.row[1].z = 0;
        mtx.row[2].x = 0;
        mtx.row[2].y = 0;
        mtx.row[2].z = 0;
        mtx.row[3].x = width * (mat.texScaleS - (sSin + sCos)) * 8 -
                       width * (int)(((s64)mat.texScaleS * mat.texTransS) >> 8);
        mtx.row[3].y = height * (tSin - tCos - mat.texScaleT + 0x2000) * 8 +
                       height * (int)(((s64)mat.texScaleT * mat.texTransT) >> 8);
        mtx.row[3].z = 0;
        G3_LoadMtx43(&mtx);
        break;
    }

    case GX_TEXGEN_NORMAL: {
        /* Half the texture's S and T sizes, {4, 8, ..., 512}: block-copied
           from data_02099f94, since the ROM's load at +0x284 relocates
           against the table itself (an init-list's anonymous .rodata would
           be a WRONG-DEST). */
        struct Buf8 halfSizes;
        halfSizes = data_02099f94;
        int sizeS = (texImageParam >> 20) & 7;
        int sizeT = (texImageParam >> 23) & 7;
        data_020a4bc0 = halfSizes.v[sizeS];
        data_020a4bc4 = -halfSizes.v[sizeT];
        G3_TexCoord(mat.texTransS, mat.texTransT);
        break;
    }
    }
}

struct Part {
    int count;
    unsigned char *cmd;
    u32 dlSize;
    const void *dl;
};
struct Entry {
    int count;
    struct Part* parts;
};

void ModelComponents::RenderDisplayListGroup(int index, const VecFx32 *scale) {
    Matrix3x3 M;
    MtxFx44 N;
    int i;
    struct Part* part;
    struct Entry* e;
    int j;
    int fp_index;
    unsigned char* cmd;
    Matrix4x3 *partMtx;
    const Matrix3x3 *lastMat;

    e = &((struct Entry *)modelFile->displayListGroups)[index];
    part = e->parts;

    for (i = 0; i < e->count; i++, part++) {
        cmd = part->cmd;
        for (j = 0; j < part->count; j++, cmd++) {
            unsigned char b = *cmd;
            int check;
            if (b == 0xff)
                continue;

            fp_index = modelFile->transformBoneMap[b];
            partMtx = &transforms[fp_index];

            G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
            G3_Identity();
            G3_MultMtx33(&data_020a4bd0->r);

            check = bones[fp_index].scaled;
            if (check) {
                Matrix3x3_NormalizeRows(&partMtx->r, &M);
                G3_MultMtx33(&M);
                lastMat = &M;
            } else {
                G3_MultMtx33(&partMtx->r);
                lastMat = &partMtx->r;
            }

            G3_MtxMode(GX_MTXMODE_POSITION);
            G3_LoadMtx43(data_020a4bd0);
            if (scale)
                G3_Scale(scale->x, scale->y, scale->z);
            G3_MultMtx43(partMtx);
            G3_Scale(data_020a4bd4, data_020a4bd4, data_020a4bd4);
            G3_StoreMtx(j);
        }

        if (data_020a4bbc == 2) {
            int sx;
            int sy;
            MTX_Concat33(lastMat, &data_020a4bd0->r, &M);
            MTX_Copy33To44_(&M, &N);
            sx = data_020a4bc0;
            N.m[0][0] = M.m[0][0] * sx;
            N.m[1][0] = M.m[1][0] * sx;
            N.m[2][0] = M.m[2][0] * sx;
            sy = data_020a4bc4;
            N.m[0][1] = M.m[0][1] * sy;
            N.m[1][1] = M.m[1][1] * sy;
            N.m[2][1] = M.m[2][1] * sy;
            G3_LoadTexMtxEnv(&N);
            G3_StoreMtx(0);
        }

        MI_SendGXCommand(3, part->dl, part->dlSize);
    }
}

void ModelComponents::RenderBillboardGroup(int index, Matrix4x3 *mtx, const VecFx32 *scale) {
    int i;
    struct MeshEntry* e;
    const VecFx32 *dir;
    struct MeshPart* part;
    int j;
    const Matrix4x3 *mp;
    struct MeshEntry* base;
    int cnt;

    VecFx32 dirv = data_02099f88;
    dir = &dirv;
    if (scale)
        dir = scale;
    i = 0;
    base = (struct MeshEntry *)modelFile->displayListGroups;
    cnt = base[index].count;
    e = base + index;
    if (cnt <= 0)
        return;

    do {
        part = e->part;
        j = 0;
        if (part->count > 0) {
            do {
                Matrix4x3 mw;
                Matrix4x3 m;
                Matrix3x3 out;
                int t;
                int ix;
                ix = part->ids[j];
                ix = modelFile->transformBoneMap[ix];
                mp = &transforms[ix];
                if (mtx) {
                    MTX_Scale43_(&mw, dir->x, dir->y, dir->z);
                    MTX_Concat43(&mw, mtx, &mw);
                    MTX_Concat43(mp, &mw, &mw);
                    mp = &mw;
                }
                m.row[2].y = m.row[2].x = 0;
                m.row[2].z = dir->z;
                m.row[3].x = mp->row[3].x;
                m.row[3].y = mp->row[3].y;
                m.row[3].z = mp->row[3].z;
                if (mtx) {
                    MTX_Concat43(&transforms[ix], mtx, &mw);
                    mp = &mw;
                }
                if (mp->row[1].x * mp->row[1].x + mp->row[1].y * mp->row[1].y > 0x4000) {
                    m.row[1].x = mp->row[1].x;
                    m.row[1].y = mp->row[1].y;
                    m.row[1].z = 0;
                    VEC_Normalize(&m.row[1], &m.row[1]);
                    t = FX_MUL(m.row[1].x, dir->x);
                    m.row[1].x = t;
                    {
                        int dy = dir->y;
                        int ry = m.row[1].y;
                        m.row[0].y = -t;
                        t = FX_MUL(ry, dy);
                    }
                    m.row[1].y = t;
                    m.row[0].x = t;
                    m.row[0].z = 0;
                } else {
                    m.row[0].x = mp->row[0].x;
                    m.row[0].y = mp->row[0].y;
                    m.row[0].z = 0;
                    VEC_Normalize(&m.row[0], &m.row[0]);
                    m.row[0].x = FX_MUL(m.row[0].x, dir->x);
                    t = FX_MUL(m.row[0].y, dir->y);
                    m.row[1].y = m.row[0].x;
                    m.row[1].x = -t;
                    m.row[0].y = t;
                    m.row[1].z = 0;
                }
                Matrix3x3_NormalizeRows(&m.r, &out);
                G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
                G3_Identity();
                G3_MultMtx33(&out);
                G3_MtxMode(GX_MTXMODE_POSITION);
                G3_LoadMtx43(&m);
                {
                    fx32 v = 1 << (modelFile->scaleShift + 12);
                    G3_Scale(v, v, v);
                }
                G3_StoreMtx(j);
                j++;
            } while (j < part->count);
        }
        MI_SendGXCommandAsync(3, part->dl, part->dlSize, 0, 0);
        MI_WaitDma(3);
        i = i + 1;
        cnt = e->count;
    } while (i < cnt);
}

void ModelComponents::Render(Matrix4x3 *mat, const VecFx32 *vec) {
    data_020a4bd4 = 1u << (modelFile->scaleShift + 12);
    if (!mat) {
        data_020a4bd0 = &data_02082190;
    } else {
        data_020a4bd0 = mat;
    }

    u32 i = 0;
    BMD_Bone *node = modelFile->bones;
    if (i < modelFile->numBones) {
        do {
            if (node->flags & 1) {
                for (int j = 0; j < node->numMaterials; j++) {
                    u8 idx = node->materialIds[j];
                    u32 hidden = ((materials[idx].flags >> 31)) & 1;
                    if (!hidden) {
                        BindMaterial(idx);
                        RenderBillboardGroup(node->displayListIds[j], mat, vec);
                    }
                }
            } else {
                for (int j = 0; j < node->numMaterials; j++) {
                    u8 idx = node->materialIds[j];
                    if (!(materials[idx].flags & 0x80000000)) {
                        BindMaterial(idx);
                        RenderDisplayListGroup(node->displayListIds[j], vec);
                    }
                }
            }
            i++;
            node++;
        } while (i < modelFile->numBones);
    }
}

/* The model and render globals: model components, texture sequences, material
   changers and texture allocator state. data_020a4bbc is the texture-image
   parameter mode this TU writes; the rest are interior labels. */
u8 data_020a4bb8[0x90];
