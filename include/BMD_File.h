#ifndef BMD_FILE_H
#define BMD_FILE_H

#include "types.h"

/* The BMD0 model file, as the game reads it in place.
 *
 * LAYOUT is read out of the matched code, not out of format docs:
 *
 *   * dExtSimpleModel_c::Virtual10 pins numBones at 0x04 and bones at 0x08, and
 *     dExtSimpleModel_c::HideMaterial indexes bones with a << 6, which pins the bone
 *     record at 0x40 bytes with the per-bone material-ID list at +0x34.
 *   * dExtSimpleModel_c::LoadTexAndPal walks textures (0x14-byte records) through
 *     0x14/0x18 and palettes (0x10-byte records) through 0x1c/0x20, reading
 *     the data pointer at +0x04, the byte size at +0x08, and writing the
 *     VRAM offset it obtains back into the record.
 *   * dExtSimpleModel_c::HideMaterial reaches materials through ModelComponents and
 *     ORs bit 31 into the word at +0x24 of a 0x30-byte record; the header's
 *     own 0x30-stride array at 0x24/0x28 is the same record type.
 *   * dExtSimpleModel_c::UpdateFileOffsets relocates every pointer above, which
 *     is where the "is a pointer" evidence for each slot comes from. It is
 *     also what shapes the display-list chain at 0x0c/0x10: a count, a table
 *     of {count, pointer} groups, and 0x10-byte records whose +0x04 and +0x0c
 *     are both file-relative.
 *   * ModelComponents::RenderDisplayListGroup walks a display list's transformIds
 *     through transformBoneMap, one matrix-stack slot each.
 *   * Three names here -- BMD_Material::name / textureId / paletteId, and the
 *     matching BMD_Texture::name and BMD_Palette::name -- are Mario's four
 *     materials mat_bm_body / _eye / _head / _head_c and textures mario_body /
 *     _eye_1 / _head. That is empirical rather than read out of matched ARM,
 *     and it is flagged as such in notes/system-provenance.md.
 *   * BMD_Bone::id and ::name are empirical the same way: in every BMD on the
 *     cartridge each bone's word at +0x00 is its own index and +0x04 points
 *     at its name (mario_all_root, skl_root, leg_l1, ...).
 *
 * Field NAMES are inferred from that behaviour and cannot change codegen.
 * Offsets and strides are pinned by the bytes. Records keep explicit
 * padding for the parts no matched function touches yet.
 */

struct BMD_Bone {
    /* 0x00 - the bone's own index in BMD_File::bones. A halfword: the
       bone-tree walks in ModelComponents.cpp read it with ldrsh */
    s16 id;
    u8 pad_02[0x2];
    void *name; /* 0x04 - file-relative, fixed up on load */
    /* 0x08 - the tree links, counted in bones from this one: the parent,
       the first child and the next sibling, 0 for none. The walks recurse
       through the last two; func_020462d0 ORs in the parent's scaled flag */
    s16 parentOffset;
    s16 childOffset;
    s16 siblingOffset;
    u8 pad_0e[0x2];
    /* 0x10 - rest-pose scale, 0x1000 is 1.0: func_020462d0 copies it into
       the ModelBone and marks it scaled when an axis is not 1.0 */
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    /* 0x1c - rest-pose rotation; << 4 is the binary angle ModelBone holds */
    u16 rotX;
    u16 rotY;
    u16 rotZ;
    u8 pad_22[0x2];
    /* 0x24 - rest-pose translation: func_020462d0 copies it into the runtime
       ModelBone (dExtModel_c.h), and RestoreBoneTranslations and
       daPly_c::UpdateBones copy it again to put animated bones back at rest */
    s32 transX;
    s32 transY;
    s32 transZ;
    /* 0x30 - length of materialIds: bounds the material walks in
       dScStage_c::RenderModel and RenderModelTransparent */
    u16 numMaterials;
    u8 pad_32[0x2];
    u8 *materialIds;       /* 0x34 - per-bone material index list */
    /* 0x38 - file-relative, fixed up on load. Parallel to materialIds:
       ModelComponents::Render draws displayListGroups[displayListIds[j]]
       with materials[materialIds[j]] */
    u8 *displayListIds;
    /* 0x3c - bit 0 sends the bone through RenderBillboardGroup instead of
       RenderDisplayListGroup (ModelComponents::Render; read with ldrh) */
    u16 flags;
    u8 pad_3e[0x2];
};

/* One 0x10-byte display-list record. dExtSimpleModel_c::UpdateFileOffsets rebases the
   words at +0x04 and +0x0c, which is the evidence that both are file-relative
   offsets. size is the byte length of the command stream at data. */
struct BMD_DisplayList {
    /* 0x00/0x04 - one byte per matrix-stack slot the list loads, an index
       into BMD_File::transformBoneMap (0xff: none); file-relative, fixed up
       on load. RenderDisplayListGroup stores slot j from that transform */
    u32 numTransforms;
    void *transformIds;
    u32 size;              /* 0x08 - bytes of packed DS commands at data */
    void *data;            /* 0x0c - file-relative, fixed up on load */
};

/* The display lists are grouped: an array of these, one per group. */
struct BMD_DisplayListGroup {
    u32 numLists;              /* 0x00 - bounds the loop over lists */
    struct BMD_DisplayList *lists;  /* 0x04 - file-relative, fixed up on load */
};

struct BMD_Material {
    char *name;            /* 0x00 - file-relative, fixed up on load */
    u32 textureId;         /* 0x04 - index into BMD_File::textures */
    u32 paletteId;         /* 0x08 - index into BMD_File::palettes */
    u8 pad_0c[0x14];
    u32 texImageParam;     /* 0x20 - ORed with the texture's flags by UpdateTexPatAnim */
    u32 flags;             /* 0x24 - bit 31 hides the material */
    /* 0x28/0x2c - func_020462d0 copies both into the runtime record at the
       same offsets, and BindMaterial writes them to DIF_AMB (0x040004c0)
       and SPE_EMI (0x040004c4) */
    u32 diffuseAmbient;
    u32 specularEmission;
};

struct BMD_Texture {
    char *name;            /* 0x00 - file-relative, fixed up on load */
    char *data;            /* 0x04 */
    u32 size;              /* 0x08 */
    /* 0x0c/0x0e - texels; BindMaterial builds the texture matrix's
       aspect correction from width / height */
    u16 width;
    u16 height;
    u32 flags;             /* 0x10 - format in bits 26..28; VRAM offset >> 3
                                     packed into the low 16 bits on load */
};

struct BMD_Palette {
    char *name;            /* 0x00 - file-relative, fixed up on load */
    char *data;            /* 0x04 */
    u32 size;              /* 0x08 */
    u32 vramOffset;        /* 0x0c - written by dExtSimpleModel_c::LoadTexAndPal */
};

struct BMD_File {
    u8 scaleShift; /* 0x00 - ModelComponents::Render reads it with ldrb */
    u8 pad_01[0x3];
    u32 numBones;              /* 0x04 */
    struct BMD_Bone *bones;    /* 0x08 - 0x40-byte records */
    u32 numDisplayListGroups;  /* 0x0c - bounds the loop over the table below */
    struct BMD_DisplayListGroup *displayListGroups;  /* 0x10 */
    u32 numTextures;           /* 0x14 */
    struct BMD_Texture *textures;   /* 0x18 */
    u32 numPalettes;           /* 0x1c */
    struct BMD_Palette *palettes;   /* 0x20 */
    u32 numMaterials;          /* 0x24 */
    struct BMD_Material *materials; /* 0x28 */
    /* 0x2c - fixed up on load. Maps a display list's matrix slot to a bone:
       ModelComponents::RenderDisplayListGroup and RenderBillboardGroup read it with ldrh,
       indexed by the slot byte of a display-list record, and index
       ModelComponents::transforms and bones with the result */
    u16 *transformBoneMap;
    /* 0x30 - matrices past numBones in ModelComponents::transforms:
       GetModelBufferSize sizes transforms as numBones + this, and UpdateWeightedMatrices
       blends each one from bone matrices. Also guards the block below. */
    u32 numWeightedMatrices;
    /* 0x34 - the four-pointer skinning block UpdateWeightedMatrices/BlendWeightedMatrix
       read (struct Sub in ModelComponents.cpp); all four fixed up on load */
    void *skin;
#ifdef __cplusplus
    void CalcInverseBindMatrices();
#endif
};

typedef char BMD_DisplayList_size_must_be_0x10[sizeof(struct BMD_DisplayList) == 0x10 ? 1 : -1];
typedef char BMD_DisplayListGroup_size_must_be_0x8[sizeof(struct BMD_DisplayListGroup) == 0x8 ? 1 : -1];
typedef char BMD_Bone_size_must_be_0x40[sizeof(struct BMD_Bone) == 0x40 ? 1 : -1];
typedef char BMD_Material_size_must_be_0x30[sizeof(struct BMD_Material) == 0x30 ? 1 : -1];
typedef char BMD_Texture_size_must_be_0x14[sizeof(struct BMD_Texture) == 0x14 ? 1 : -1];
typedef char BMD_Palette_size_must_be_0x10[sizeof(struct BMD_Palette) == 0x10 ? 1 : -1];

#endif /* BMD_FILE_H */
