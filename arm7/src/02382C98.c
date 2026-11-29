void fn_02382C98(const void *src, void *dest, int size) {
    int i = 0;
    for (;;) {
        if (i >= size)
            break;
        *(unsigned short *)((char *)dest + i) = *(const unsigned short *)((const char *)src + i);
        i += 2;
    }
}
