/* WL MAC-memory access translation-unit prototype. */
#pragma force_active on
#pragma dont_inline on

extern void fn_0238219C(int, int);
void fn_02395414(int dst, int src, unsigned int count);

/* 0x023954C4: ClearTimeOut */
void fn_023954C4(void) {
    int base;

    base = *(int *)0x0380FFF4;
    fn_0238219C(base + 0x5EC, base);
}

/* 0x02395434: DMA_Read */
void fn_02395434(unsigned short *dst, unsigned short *src, int count) {
    unsigned int total;
    unsigned int first;
    unsigned int rest;
    unsigned int i;
    unsigned short *wrapped;
    unsigned int end;

    total = (unsigned int)(count + 1) >> 1;
    end = (unsigned int)src + (total << 1);
    if (end > 0x04805F60) {
        first = (0x04805F60 - (unsigned int)src) >> 1;
        rest = total - first;
    } else {
        first = total;
        rest = 0;
    }
    i = 0;
    while (i < first) {
        *dst++ = *src++;
        i = i + 1;
    }
    wrapped = (unsigned short *)((char *)src - *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x96));
    i = 0;
    while (i < rest) {
        *dst++ = *wrapped++;
        i = i + 1;
    }
}

/* 0x02395414: out-of-line 16-bit copy helper */
void fn_02395414(int dst, int src, unsigned int count) {
    unsigned short *d = (unsigned short *)dst;
    unsigned short *s = (unsigned short *)src;
    unsigned int i;

    i = 0;
    while (i < count) {
        *d++ = *s++;
        i = i + 1;
    }
}

/* 0x02395400: DMA_Write */
void fn_02395400(int dst, int src, int count) {
    fn_02395414(dst, src, (unsigned int)(count + 1) >> 1);
}

/* 0x023953C4: DMA_WriteHeaderData */
void fn_023953C4(int dst, int src, int src2, int count) {
    fn_02395414(dst, src, 0x12);
    if (count != 0)
        fn_02395414(dst + 0x24, src2, (unsigned int)(count + 1) >> 1);
}

/* 0x02395388: DMA_WepWriteHeaderData */
void fn_02395388(int dst, int src, int src2, int count) {
    fn_02395414(dst, src, 0x12);
    if (count != 0)
        fn_02395414(dst + 0x28, src2, (unsigned int)(count + 1) >> 1);
}

/* 0x02395354: WL_WriteByte */
void fn_02395354(unsigned int addr, unsigned int val) {
    if (addr & 1) {
        unsigned short *p = (unsigned short *)(addr - 1);
        *p = (*p & 0xFF) | (val << 8);
        return;
    }
    *(unsigned short *)addr = (*(unsigned short *)addr & 0xFF00) | (val & 0xFF);
}

/* 0x02395334: WL_ReadByte */
unsigned int fn_02395334(unsigned int addr) {
    unsigned int value;

    if ((addr & 1) != 0)
        value = ((int)*(unsigned short *)(addr - 1) >> 8) & 0xFF;
    else
        value = *(unsigned short *)addr & 0xFF;
    return value & 0xFF;
}
