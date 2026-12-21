//cpp
/* Model4 -- VRAM upload for a BMD model, 0x020458e0..0x020468a0.
 *
 * Not part of src/engine/model/d_ext_model.cpp: Matrix3x3_NormalizeRows sits between that TU
 * and this run. dExtAnmTexPat_c::UpdateFileOffsets begins at 0x020468a0.
 * The name is the tree's dExtSimpleModel_c class plus the numeric suffix already used
 * for a second translation unit (Juan 2026-10-11).
 *
 * mwccarm's default deferred codegen emits .text in reverse source order, so
 * the definitions are highest address first. Do not reorder.
 */

#include "dExtSimpleModel_c.h"
#include "Dst.h"
#include "nitro/gx/g3x.h"
#include "nitro/gx/gx_vramcnt.h"
#include "nitro/gx/gx_load.h"
#include "msl/string.h"
#include "GX.h"
#include "nitro/os/tcm.h"
#include "nitro/os/system.h"

/* The texture and palette VRAM allocators. Each value is a VRAM offset.
   InitialiseVramGlobals resets them, and the getters below hand them to
   other allocators. Texture VRAM has two free spans:
   - [sVramTex4x4TexelDataStart, sVramTex4x4TexelDataEnd) starts as slot 0
     (0..0x20000). 4x4-compressed texels grow up from the bottom, and plain
     textures may be taken down from the top (GetVramOffset).
   - [sVramTex4x4IndexDataStart, sVramTexEnd) starts at slot 1
     (0x20000..GX_GetSizeOfTex()). The 4x4 index data grows up from the
     bottom at half the texel rate, and plain textures are taken down from
     the top.
   sVramTexSize counts the texture bytes loaded. Palettes grow up from
   sVramPalStart and are taken down from sVramPalEnd.
   Most names are the community map's (VRAM_Tex4x4_TexelData_Start and so
   on). sVramTex4x4TexelDataEnd is coined: the community map calls it
   VRAM_Tex4x4_MaxSize, but it is an offset that GetVramOffset lowers, not
   a size. */
extern "C" {
extern u32 sVramTex4x4TexelDataStart;
extern u32 sVramPalStart;
extern u32 sVramPalEnd;
extern u32 sVramTexEnd;
extern u32 sVramTex4x4IndexDataStart;
extern u32 sVramTexSize;
extern u32 sVramTex4x4TexelDataEnd;
}

#define REBASE(p) ((char *)(p) + base)
void dExtSimpleModel_c::UpdateFileOffsets(BMD_File &file) {
    u32 i;
    int k;
    int base = (int)&file;

    if (file.bones) file.bones = (BMD_Bone *)REBASE(file.bones);
    for (i = 0; i < file.numBones; i++) {
        BMD_Bone *b = file.bones + i;
        if (b->name) b->name = REBASE(b->name);
        if (b->materialIds) b->materialIds = (u8 *)REBASE(b->materialIds);
        if (b->displayListIds)
            b->displayListIds = (u8 *)REBASE(b->displayListIds);
    }

    if (file.displayListGroups)
        file.displayListGroups = (BMD_DisplayListGroup *)REBASE(file.displayListGroups);
    for (i = 0; i < file.numDisplayListGroups; i++) {
        BMD_DisplayListGroup *g = file.displayListGroups + i;
        if (g->lists) g->lists = (BMD_DisplayList *)((int)g->lists + base);
        for (k = 0; k < (int)g->numLists; k++) {
            BMD_DisplayList *d = g->lists + k;
            if (d->transformIds) d->transformIds = (void *)((int)d->transformIds + base);
            if (d->data) d->data = (void *)((int)d->data + base);
        }
    }

    if (file.textures) file.textures = (BMD_Texture *)REBASE(file.textures);
    for (i = 0; i < file.numTextures; i++) {
        BMD_Texture *e = file.textures + i;
        if (e->name) e->name = REBASE(e->name);
        if (e->data) e->data = REBASE(e->data);
    }

    if (file.palettes) file.palettes = (BMD_Palette *)REBASE(file.palettes);
    for (i = 0; i < file.numPalettes; i++) {
        BMD_Palette *e = file.palettes + i;
        if (e->name) e->name = REBASE(e->name);
        if (e->data) e->data = REBASE(e->data);
    }

    if (file.materials) file.materials = (BMD_Material *)REBASE(file.materials);
    for (i = 0; i < file.numMaterials; i++) {
        BMD_Material *e = file.materials + i;
        if (e->name) e->name = REBASE(e->name);
    }

    if (file.transformBoneMap)
        file.transformBoneMap = (u16 *)REBASE(file.transformBoneMap);
    if (file.numWeightedMatrices == 0)
        return;
    if (file.skin)
        file.skin = REBASE(file.skin);
    {
        void **e = (void **)file.skin;
        if (e[0]) e[0] = REBASE(e[0]);
        if (e[1]) e[1] = REBASE(e[1]);
        if (e[2]) e[2] = REBASE(e[2]);
        if (e[3]) e[3] = REBASE(e[3]);
    }
}
#undef REBASE

extern "C" int func_02046590(const void *tbl, const char *name) {
    const BMD_File *t = (const BMD_File *)tbl;
    u32 count = t->numMaterials;
    u32 i = 0;
    if (i < count) {
        BMD_Material *entry = t->materials;
        while (1)
        {
            if (strcmp(entry->name, name) == 0)
                return i;
            i++;
            entry++;
            if (i >= t->numMaterials)
                break;
        }
    }
    OS_Terminate();
    return -1;
}

extern "C" int func_02046564(void *p) {
    BMD_File *s = (BMD_File *)p;
    int a = s->numBones;
    int b = s->numWeightedMatrices;
    int c = s->numMaterials;
    int t = (int)&((Matrix4x3 *)0)[a + b];
    t += c * 0x30;
    t += a * 0x34;
    return t;
}

/* func_020462d0's views of the file records (BMD_File.h) and of the runtime
   records it builds from them (ModelComponents' materials and bones,
   dExtModel_c.h and ModelComponents.cpp's MaterialState). Fields no code
   here touches stay padding. */
typedef struct SrcA {        /* BMD_Material */
    int pad_00;
    int textureId;           /* 0x04 */
    int paletteId;           /* 0x08 */
    int texScaleS;           /* 0x0c */
    int texScaleT;           /* 0x10 */
    u16 texRotation;         /* 0x14 */
    u16 pad_16;
    int texTransS;           /* 0x18 */
    int texTransT;           /* 0x1c */
    int texImageParam;       /* 0x20 */
    int flags;               /* 0x24 */
    int diffuseAmbient;      /* 0x28 */
    int specularEmission;    /* 0x2c */
} SrcA;

typedef struct ElemA {       /* the runtime material, MaterialState */
    int textureId;           /* 0x00 */
    int paletteId;           /* 0x04 */
    int texScaleS;           /* 0x08 */
    int texScaleT;           /* 0x0c */
    u16 texRotation;         /* 0x10 */
    u16 pad_12;
    int texTransS;           /* 0x14 */
    int texTransT;           /* 0x18 */
    int texImageParam;       /* 0x1c */
    int texPlttBase;         /* 0x20 */
    int polygonAttr;         /* 0x24 */
    int difAmb;              /* 0x28 */
    int speEmi;              /* 0x2c */
} ElemA;

typedef struct SrcB {        /* BMD_Bone */
    int pad_00[2];
    s16 parentOffset;        /* 0x08 - in bones, 0 at the root */
    s16 pad_0a;
    int pad_0c;
    int scaleX;              /* 0x10 */
    int scaleY;              /* 0x14 */
    int scaleZ;              /* 0x18 */
    u16 rotX;                /* 0x1c */
    u16 rotY;                /* 0x1e */
    u16 rotZ;                /* 0x20 */
    u16 pad_22;
    int transX;              /* 0x24 */
    int transY;              /* 0x28 */
    int transZ;              /* 0x2c */
    int pad_30[4];
} SrcB;

typedef struct ElemB {       /* ModelBone */
    int pad_00[3];
    int scaleX;              /* 0x0c */
    int scaleY;              /* 0x10 */
    int scaleZ;              /* 0x14 */
    u16 scaled;              /* 0x18 */
    u16 rotX;                /* 0x1a */
    u16 rotY;                /* 0x1c */
    u16 rotZ;                /* 0x1e */
    int transX;              /* 0x20 */
    int transY;              /* 0x24 */
    int transZ;              /* 0x28 */
    int anim;                /* 0x2c */
    u16 animFrame;           /* 0x30 */
    u16 pad_32;
} ElemB;

typedef struct T14 {         /* BMD_Texture */
    int pad_00[4];
    int flags;               /* 0x10 */
} T14;

typedef struct T16 {         /* BMD_Palette */
    int pad_00[3];
    int vramOffset;          /* 0x0c */
} T16;

typedef struct Desc {        /* BMD_File */
    int pad_00;
    u32 numBones;            /* 0x04 */
    SrcB *bones;             /* 0x08 */
    int pad_0c[3];
    T14 *textures;           /* 0x18 */
    int pad_1c;
    T16 *palettes;           /* 0x20 */
    u32 numMaterials;        /* 0x24 */
    SrcA *materials;         /* 0x28 */
    int pad_2c;
    int numWeightedMatrices; /* 0x30 */
} Desc;

void RuntimeModel::func_020462d0(Desc *h, ElemA *arr) {
    u32 i;
    ElemA *p;
    SrcB *s2;
    ElemB *e2;

    p = arr;
    this->modelFile = h;
    this->blendTransforms = 0;
    this->transforms = p;
    p += h->numBones + h->numWeightedMatrices;
    this->materials = p;
    p += h->numMaterials;
    for (i = 0; i < h->numMaterials; i++) {
        SrcA *s;
        ElemA *e;
        u32 shift;
        int idx2;
        int c1;
        s = &h->materials[i];
        e = &this->materials[i];
        e->textureId = s->textureId;
        e->paletteId = s->paletteId;
        c1 = h->materials[i].textureId;
        e->texImageParam = s->texImageParam;
        if (c1 != -1) {
            u32 v = h->textures[c1].flags;
            shift = (v >> 26) & 7;
            e->texImageParam |= v;
        }
        idx2 = h->materials[i].paletteId;
        if (idx2 != -1) {
            u32 v2;
            if (h->palettes == 0)
                OS_Terminate();
            v2 = h->palettes[idx2].vramOffset;
            if (shift == 2)
                e->texPlttBase = v2 >> 3;
            else
                e->texPlttBase = v2 >> 4;
        }
        e->polygonAttr = s->flags;
        e->difAmb = s->diffuseAmbient;
        e->speEmi = s->specularEmission;
        e->texScaleS = s->texScaleS;
        e->texScaleT = s->texScaleT;
        e->texRotation = s->texRotation;
        e->texTransS = s->texTransS;
        e->texTransT = s->texTransT;
    }
    this->bones = (ElemB *)p;
    for (i = 0; i < h->numBones; i++) {
        s2 = &h->bones[i];
        e2 = &this->bones[i];
        e2->scaled = 0;
        if (s2->scaleX != 0x1000)
            e2->scaled |= 1;
        if (s2->scaleY != 0x1000)
            e2->scaled |= 1;
        if (s2->scaleZ != 0x1000)
            e2->scaled |= 1;
        e2->scaled |= e2[s2->parentOffset].scaled;
        e2->scaleX = s2->scaleX;
        e2->scaleY = s2->scaleY;
        e2->scaleZ = s2->scaleZ;
        e2->rotX = s2->rotX << 4;
        e2->rotY = s2->rotY << 4;
        e2->rotZ = s2->rotZ << 4;
        e2->transX = s2->transX;
        e2->transY = s2->transY;
        e2->transZ = s2->transZ;
        e2->anim = 0;
        e2->animFrame = 0;
    }
}

extern "C" int func_020462bc(void *p) {
    BMD_File *s = (BMD_File *)p;
    return (int)&((Matrix4x3 *)0)[s->numBones];
}

void func_020462b4(int *p, int v) {
    p[4] = v;
}

void ModelComponents::SetMaterialPolygonMode(int mode, int index) {
    BMD_Material *e = &materials[index];
    e->flags &= ~0x30;
    e->flags |= mode << 4;
}

void ModelComponents::SetPolygonMode(int mode) {
    int i;
    int count = modelFile->numMaterials;
    for (i = 0; i < count; i++)
        SetMaterialPolygonMode(mode, i);
}

void ModelComponents::func_02046208(unsigned int value, int index) {
    BMD_Material *e = &materials[index];
    e->flags &= ~0x1f0000;
    e->flags |= value << 16;
}

void ModelComponents::SetAlpha(unsigned int alpha) {
    int i;
    int count = modelFile->numMaterials;
    for (i = 0; i < count; i++)
        func_02046208(alpha, i);
}

/* The two passes dExtShadowModel_c::RenderAll draws each shadow volume with.
   The mask pass draws back faces as shadow polygons with polygon ID 0, which
   marks the stencil; the draw pass draws front faces as shadow polygons
   with polygonID, which shades what the mask marked. */
void ModelComponents::SetShadowMask(int alpha) {
    int i;
    int n = modelFile->numMaterials;
    for (i = 0; i < n; i++) {
        BMD_Material *e = &materials[i];
        e->flags &= 0xc0ffff0f;
        e->flags |= 0x40;
        e->flags |= 0x30;
        e->flags &= ~0x1f0000;
        e->flags |= alpha << 16;
    }
}

void ModelComponents::SetShadowDraw(int alpha, int polygonID) {
    int i;
    int n = modelFile->numMaterials;
    for (i = 0; i < n; i++) {
        BMD_Material *e = &materials[i];
        e->flags &= 0xc0ffff0f;
        e->flags |= polygonID << 24;
        e->flags |= 0x80;
        e->flags |= 0x30;
        e->flags &= ~0x1f0000;
        e->flags |= alpha << 16;
    }
}

void ModelComponents::SetMaterialPolygonID(int id, int index) {
    BMD_Material *e = &materials[index];
    e->flags &= ~0x3f000000;
    e->flags |= id << 24;
}

void ModelComponents::SetPolygonID(int id) {
    int i;
    int count = modelFile->numMaterials;
    for (i = 0; i < count; i++)
        SetMaterialPolygonID(id, i);
}

void ModelComponents::SetMaterialDiffuse(unsigned int color, int index) {
    BMD_Material *e = &materials[index];
    e->diffuseAmbient &= 0xffff8000;
    e->diffuseAmbient |= color;
}

void ModelComponents::SetDiffuse(unsigned int color) {
    int i;
    int count = modelFile->numMaterials;
    for (i = 0; i < count; i++)
        SetMaterialDiffuse(color, i);
}

void ModelComponents::SetMaterialAmbient(unsigned int color, int index) {
    BMD_Material *e = &materials[index];
    e->diffuseAmbient &= 0xffff;
    e->diffuseAmbient |= color << 16;
}

void ModelComponents::SetAmbient(unsigned int color) {
    int i;
    int count = modelFile->numMaterials;
    for (i = 0; i < count; i++)
        SetMaterialAmbient(color, i);
}

void ModelComponents::SetMaterialEmission(unsigned int color, int index) {
    BMD_Material *e = &materials[index];
    e->specularEmission &= 0xffff;
    e->specularEmission |= color << 16;
}

void ModelComponents::SetEmission(unsigned int color) {
    int i;
    int count = modelFile->numMaterials;
    for (i = 0; i < count; i++)
        SetMaterialEmission(color, i);
}

void ModelComponents::func_02045e44(unsigned int value, int index) {
    struct Element { char pad[0x1c]; unsigned int flags; char pad2[0x30 - 0x1c - 4]; };
    struct Obj { void *pad0; struct Element *arr; };
    struct Obj *obj = (struct Obj *)this;
    struct Element *e = &obj->arr[index];
    unsigned int *flags = &e->flags;
    *flags &= ~0xc0000000;
    *flags |= value << 30;
}

extern "C" void func_02045e2c(int obj, int i, BCA_File *a, short b) {
    ModelBone *e = &((ModelComponents *)obj)->bones[i];
    e->anim = a;
    e->animFrame = b;
}

void func_02045d9c(void) {
    OS_EnableDTCM();
    G3X_AlphaTest(true, 0);
    G3X_AlphaBlend(true);
    G3X_SetClearColor(0, 0, 0x7fff, 0, false);
    if (GX_GetBankForTex() == 0) {
        OS_Terminate();
    }
    if (GX_GetBankForTexPltt() != 0) {
        return;
    }
    OS_Terminate();
}

extern "C" void InitialiseVramGlobals(void) {
    int r = GX_GetSizeOfTex();
    sVramTexSize = 0;
    sVramTex4x4TexelDataStart = 0;
    sVramTex4x4IndexDataStart = 0x20000;
    sVramTex4x4TexelDataEnd = 0x20000;
    sVramTexEnd = r;
    sVramPalEnd = GX_GetSizeOfTexPltt();
    sVramPalStart = 0;
}

extern "C" int func_02045d10(void) {
    return sVramTex4x4TexelDataStart;
}

int func_02045d00(void) {
    return sVramTexEnd;
}

extern "C" int func_02045cf0(void) {
    return sVramPalStart;
}

extern "C" int func_02045ce0(void) {
    return sVramPalEnd;
}

u32 dExtSimpleModel_c::GetVramOffset(u32 size) {
    u32 *p;
    u32 b = sVramTex4x4TexelDataEnd - sVramTex4x4TexelDataStart;
    u32 a = sVramTexEnd - sVramTex4x4IndexDataStart;
    if ((a << 1) > b && a > size) {
        p = &sVramTexEnd;
    } else if (b > size) {
        p = &sVramTex4x4TexelDataEnd;
    } else {
        OS_Terminate();
    }
    *p -= size;
    return *p;
}

u32 dExtSimpleModel_c::LoadTextureToVram(char *texData, u32 size) {
    u32 vramOffset = GetVramOffset(size);
    GX_BeginLoadTex();
    GX_LoadTex(texData, vramOffset, size);
    sVramTexSize += size;
    GX_EndLoadTex();
    return vramOffset;
}

u32 dExtSimpleModel_c::LoadCompressedTextureToVram(char *src, u32 size, char *dst) {
    u32 vramOffset;

    if ((sVramTex4x4TexelDataEnd - sVramTex4x4TexelDataStart) < size)
        OS_Terminate();
    GX_BeginLoadTex();
    GX_LoadTex(src, sVramTex4x4TexelDataStart, size);
    sVramTexSize += size;
    GX_LoadTex(dst, sVramTex4x4IndexDataStart, size / 2);
    sVramTexSize += size >> 1;
    GX_EndLoadTex();
    vramOffset = sVramTex4x4TexelDataStart;
    sVramTex4x4TexelDataStart += size;
    sVramTex4x4IndexDataStart += size >> 1;
    return vramOffset;
}

// 0x02045ad8 (0x80)
u32 func_02045ad8(const void *src, u32 size) {
    u32 slot;
    u32 end;

    slot = sVramPalStart;
    end = sVramPalEnd;

    if (slot + size > end)
        OS_Terminate();

    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(src, sVramPalStart, size);
    GX_EndLoadTexPltt();

    slot = sVramPalStart;
    sVramPalStart = slot + ((size + 0xf) & 0xfff0);

    return slot;
}

// 0x02045a50 (0x88)
u32 func_02045a50(const void *src, u32 size) {
    u32 slot;
    u32 end;

    slot = sVramPalStart;
    end = sVramPalEnd;

    if (slot + size > end)
        OS_Terminate();

    sVramPalEnd -= (size + 0xf) & 0xfff0;

    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(src, sVramPalEnd, size);
    GX_EndLoadTexPltt();

    return sVramPalEnd;
}

// 0x020458e0 (0x170)
void dExtSimpleModel_c::LoadTexAndPal(BMD_File &file) {
    u32 i;
    u32 ret;
    u32 sz;
    BMD_Palette *p;
    BMD_Texture *t;

    for (i = 0; i < file.numTextures; i++) {
        t = &file.textures[i];
        sz = t->size;
        if (((t->flags >> 26) & 7) == 5) {
            ret = LoadCompressedTextureToVram(t->data, sz, t->data + sz);
        } else {
            ret = LoadTextureToVram(t->data, sz);
        }
        t->flags = (t->flags & ~0xffff) | ((ret >> 3) & 0xffff);
    }

    GX_BeginLoadTexPltt();

    for (i = 0; i < file.numPalettes; i++) {
        p = &file.palettes[i];
        sz = p->size;
        if (sVramPalStart + sz > sVramPalEnd)
            OS_Terminate();
        if (sz <= 8) {
            GX_LoadTexPltt(p->data, sVramPalStart, sz);
            p->vramOffset = sVramPalStart;
            sVramPalStart = sVramPalStart + ((sz + 7) & 0xfff8);
        } else {
            sVramPalEnd = sVramPalEnd - ((sz + 0xf) & 0xfff0);
            GX_LoadTexPltt(p->data, sVramPalEnd, sz);
            p->vramOffset = sVramPalEnd;
        }
    }

    GX_EndLoadTexPltt();
}
