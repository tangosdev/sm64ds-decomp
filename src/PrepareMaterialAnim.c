#include "types.h"
#include "BMD_File.h"
#include "private/BMA_File.h"

int FindMaterialIndex(const void *model, const char *name);

/* dExtAnmMaterial_c::Prepare's body (see dExtAnmMaterial_c.h): give each
   of the material-animation file's material records the index of the
   BMD material its name names (FindMaterialIndex). */
void PrepareMaterialAnim(struct BMD_File *model, BMA_File *file) {
    int i = 0;
    BMAMaterialRecord *rec = file->materialRecords;
    while (i < file->numMaterialRecords) {
        rec->materialId = FindMaterialIndex(model, rec->name);
        i++;
        rec++;
    }
}
