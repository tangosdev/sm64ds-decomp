#include "types.h"
#include "BMD_File.h"
#include "private/BTP_File.h"

int FindTextureIndex(const struct BMD_File *model, const char *name);
int FindPaletteIndex(const struct BMD_File *model, const char *name);
int FindMaterialIndex(const void *model, const char *name);

/* dExtAnmTexPat_c::Prepare's body (see dExtAnmTexPat_c.h): resolve the
   texture-pattern file's three name tables against the BMD, the first
   to texture indices (FindTextureIndex), the second to palette indices
   (FindPaletteIndex) and the third to material indices (FindMaterialIndex). */
void PrepareTexPatAnim(struct BMD_File *model, BTP_File *file) {
    int i;
    BTPNameRecord *rec;

    rec = file->texRecords;
    for (i = 0; i < file->numTexRecords; i++, rec++) {
        rec->resourceId = FindTextureIndex(model, rec->name);
    }
    rec = file->palRecords;
    for (i = 0; i < file->numPalRecords; i++, rec++) {
        rec->resourceId = FindPaletteIndex(model, rec->name);
    }
    for (i = 0; i < file->numSeqRecords; i++) {
        file->seqRecords[i].materialId = FindMaterialIndex(model, file->seqRecords[i].name);
    }
}
