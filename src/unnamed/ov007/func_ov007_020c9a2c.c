#include "Ov007BinFile.h"

void func_ov007_020c9a2c(Ov007BinFile *f, void *file) {
    Ov007BinFileHeader *base;
    int i;

    f->header = file;
    base = f->header;
    file = (char *)file + sizeof(*base);
    for (i = 0; i < base->dataBlocks; i++) {
        Ov007BinBlockHeader *q;
        f->blocks[i] = file;
        q = f->blocks[i];
        f->blockData[i] = (char *)file + sizeof(*q);
        file = (char *)file + q->size;
    }
}
