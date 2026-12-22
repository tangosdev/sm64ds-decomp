//cpp
#include "BMD_File.h"

extern struct Ov007Texture *Texture_Create(int, int, int, int, int, unsigned short);

/* Builds the menu texture for entry `index` of a BMD file's texture and
 * palette tables; the palette count is its size over two bytes a colour. */
extern "C" void *Texture_CreateFromBmd(void *fileData, int index) {
    BMD_File *file = static_cast<BMD_File *>(fileData);
    BMD_Texture *texture = &file->textures[index];
    unsigned flags = texture->flags;
    BMD_Palette *palette = &file->palettes[index];
    return Texture_Create((flags << 3) >> 29, reinterpret_cast<int>(texture->data),
                          (flags << 9) >> 29, (flags << 6) >> 29,
                          reinterpret_cast<int>(palette->data),
                          static_cast<unsigned short>(static_cast<int>(palette->size) / 2));
}
