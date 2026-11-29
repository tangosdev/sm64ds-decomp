/* SND bank instruments (ARM7). mwccarm emits the functions in reverse source order. */

extern int fn_02384628(int, int, int, int);
extern int fn_023845D4(int, unsigned short, int);
extern int fn_02384588(int, int);
extern void fn_02384564(int, int);
extern void fn_02384548(int, int);
extern void fn_02384540(int, int);
extern void fn_02384524(int, int);

static int fn_023864E0(int a1, int a2, unsigned int a3);

#pragma opt_propagation off
int fn_02386618(int a1, int a2, int a3, unsigned char *a4) {
    unsigned int v5;
    int *t;
    unsigned char *v10;
    unsigned short *s;
    unsigned short *d;
    unsigned int n;
    int i;
    int v11;
    int v12;
    if (a2 < 0)
        return 0;
    if ((unsigned int)a2 >= *(unsigned int *)(a1 + 0x38))
        return 0;
    t = (int *)a1 + a2;
    v5 = t[0xF];
    *a4 = v5;
    switch (*a4) {
    case 1:
    case 2:
    case 3:
    case 4:
        s = (unsigned short *)((unsigned char *)a1 + (v5 >> 8));
        d = (unsigned short *)(a4 + 2);
        n = 5;
        do {
            *d++ = *s++;
        } while (--n);
        break;
    case 0x10:
        v10 = (unsigned char *)a1 + (v5 >> 8);
        v12 = v10[1];
        v11 = ((unsigned char *)a1)[v5 >> 8];
        if (a3 < v11)
            return 0;
        if (a3 > v12)
            return 0;
        s = (unsigned short *)(v10 + (a3 - v11) * 12 + 2);
        d = (unsigned short *)a4;
        n = 6;
        do {
            *d++ = *s++;
        } while (--n);
        break;
    case 0x11:
        i = 0;
        v10 = (unsigned char *)a1 + (v5 >> 8);
        while (a3 > v10[i]) {
            ++i;
            if (i >= 8)
                return 0;
        }
        s = (unsigned short *)(v10 + i * 12 + 8);
        d = (unsigned short *)a4;
        n = 6;
        do {
            *d++ = *s++;
        } while (--n);
        break;
    default:
        return 0;
    }
    return 1;
}

int fn_02386510(unsigned char *a1, unsigned char a2, unsigned char a3, int a4, int a5, unsigned char *a6) {
    int v10;
    int v11;
    switch (*a6) {
    case 1:
    case 4:
        if (*a6 == 1)
            v10 = fn_023864E0(a5, *(unsigned short *)(a6 + 4), *(unsigned short *)(a6 + 2));
        else
            v10 = (*(volatile unsigned short *)(a6 + 4) << 16) | *(volatile unsigned short *)(a6 + 2);
        if (v10 != 0)
            v11 = fn_02384628((int)a1, v10, v10 + 0xC, a4);
        else
            v11 = 0;
        break;
    case 2:
        v11 = fn_023845D4((int)a1, *(unsigned short *)(a6 + 2), a4);
        break;
    case 3:
        v11 = fn_02384588((int)a1, a4);
        break;
    default:
        v11 = 0;
        break;
    }
    if (v11 == 0)
        return 0;
    a1[8] = a2;
    a1[5] = a6[6];
    a1[9] = a3;
    fn_02384564((int)a1, a6[7]);
    fn_02384548((int)a1, a6[8]);
    fn_02384540((int)a1, a6[9]);
    fn_02384524((int)a1, a6[10]);
    a1[10] = a6[11] - 0x40;
    return 1;
}

static int fn_023864E0(int a1, int a2, unsigned int a3) {
    int entry = *(int *)(a1 + 8 * a2 + 24);
    if (entry == 0)
        return 0;
    if (a3 >= *(unsigned int *)(entry + 56))
        return 0;
    return entry + *(int *)(entry + 4 * a3 + 60);
}
