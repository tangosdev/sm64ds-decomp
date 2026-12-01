void fn_02382C58(unsigned int dmaNo) {
    while (*(volatile unsigned int *)(0x040000B0 + ((dmaNo * 3 + 2) << 2)) & 0x80000000) {
    }
}
