/* WL random/CRC translation-unit prototype. */
typedef struct {
    char pad[0x500];
    struct {
        char pad2[0xA8];
        unsigned short a, b, c;
    } sub;
} S;

extern S *unk_380FFF4;
extern unsigned short tbl_27D6554[];

/* 0x023952FC: RND_Init */
void fn_023952FC(unsigned int first, unsigned int second) {
    unsigned int mul;
    unsigned int add;
    char *base;

    mul = (first & 0xFFF8) + 5;
    base = *(char **)0x0380FFF4 + 0x500;
    *(unsigned short *)(base + 0xA8) = (unsigned short)mul;
    add = second | 1;
    base = *(char **)0x0380FFF4 + 0x500;
    *(unsigned short *)(base + 0xAA) = (unsigned short)add;
}

/* 0x023952E4: RND_seed */
unsigned short fn_023952E4(unsigned short value) {
    char *base;

    base = *(char **)0x0380FFF4;
    base = base + 0x500;
    *(unsigned short *)(base + 0xAC) = value;
    return value;
}

/* 0x023952B0: RND_rand */
#pragma scheduling off
#pragma opt_propagation off
int fn_023952B0(void) {
    S **pp = &unk_380FFF4;
    S *s = *pp;
    s->sub.c = s->sub.b + s->sub.c * s->sub.a;
    return (*pp)->sub.c;
}

/* 0x02395238: calc_NextCRC */
#pragma scheduling off
unsigned short fn_02395238(int a, int b) {
    unsigned short t0;
    unsigned short mixed;
    unsigned short part;

    t0 = tbl_27D6554[b & 0xF];
    part = (unsigned short)(0xFFF & (b >> 4));
    mixed = (unsigned short)(t0 ^ part ^ tbl_27D6554[a & 0xF]);
    return (unsigned short)(tbl_27D6554[mixed & 0xF] ^
                            (unsigned short)(0xFFF & ((int)mixed >> 4)) ^
                            tbl_27D6554[(a >> 4) & 0xF]);
}
#pragma scheduling reset
