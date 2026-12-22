/* The decompressed size in an LZ header word (bits 8-31; bits 0-7 are the
   type). The loaders call it on the word after the "LZ77" tag. */
unsigned GetLZDecompressedSize(const void *p) {
    return *(const unsigned *)p >> 8;
}
