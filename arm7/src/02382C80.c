void fn_02382C80(unsigned short data, void *dest, int size) {
    int i = 0;
    for (;;) {
        if (i >= size)
            break;
        *(unsigned short *)((char *)dest + i) = data;
        i += 2;
    }
}
