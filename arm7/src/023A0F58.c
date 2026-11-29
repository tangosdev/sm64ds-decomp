/* storage 0x023A0F58 runtime 0x027D2ED0 size 0x280 + pool 0x288 main ARM.
 * Defragmentation, first fragment of a frame: finds the reassembly slot
 * for the frame's key (or a free one), appends the fragments the slot is
 * missing or copies the fragment into a freshly allocated heap buffer. */
extern void fn_02382C58(int);
extern void fn_02382C98(const void *, void *, int);
extern int fn_0238D594(int, int);
extern unsigned int fn_0238D7A0(unsigned int, unsigned int);
extern void *fn_02394E7C(void *, int);
extern void fn_02394FC4(int);

typedef struct {
    unsigned short fragNo : 4;
    unsigned short seqNo : 12;
} WlSeqCtrlBits;

typedef struct {
    unsigned short addr1[3];
    unsigned short addr2[3];
    WlSeqCtrlBits seqCtrl;
    unsigned short padding;
} WlDefragKey;

typedef struct {
    unsigned short timer;
    unsigned short fragLength;
    WlDefragKey key;
    void *buf;
} WlDefrag;

#define WLWORK (*(char **)0x0380FFF4)

void fn_023A0F58(unsigned short *a1, WlDefragKey *a2) {
    WlDefrag *defrag;
    WlDefrag *slot;
    unsigned short *frame;
    unsigned short *buf;
    unsigned int i;
    unsigned int fragCount;
    int free;
    int fragDiff;
    int length;
    unsigned int buflen;

    defrag = (WlDefrag *)(WLWORK + 0x4A0);
    free = -1;
    for (i = 0; i < 3; i++) {
        slot = &defrag[i];
        if (defrag[i].timer != 0) {
            if (a2->addr1[2] != slot->key.addr1[2]) continue;
            if (a2->addr1[1] != slot->key.addr1[1]) continue;
            if (a2->addr1[0] != slot->key.addr1[0]) continue;
            if (a2->addr2[2] != slot->key.addr2[2]) continue;
            if (a2->addr2[1] != slot->key.addr2[1]) continue;
            if (a2->addr2[0] != slot->key.addr2[0]) continue;
            if (a2->seqCtrl.seqNo != slot->key.seqCtrl.seqNo) continue;
            fragCount = fn_0238D594(*a1 & 0xF0, 16);
            fragDiff = fragCount - slot->key.seqCtrl.fragNo;
            if (fragDiff == 0 || (fragDiff & 0x80000000))
                goto done;
            buf = (unsigned short *)defrag[i].buf;
            frame = buf + 8;
            buflen = frame[8];
            length = (int)a1[4] - (int)buflen - 24;
            if (length == 0 || (length & 0x80000000))
                goto done;
            fn_02382C98((char *)a1 + 0x24 + buflen, (char *)frame + 0x2C + buflen, length);
            frame[8] += length;
            slot->key.seqCtrl.fragNo = (unsigned short)fragCount;
            *(int *)(WLWORK + 0x518) += fragCount;
            goto done;
        } else {
            free = i;
        }
    }
    if (free == -1)
        goto done;
    buf = (unsigned short *)fn_02394E7C((WLWORK + 0x14C), 0x622);
    if (buf) {
        slot = &defrag[free];
        fn_02382C98(a2, &slot->key, sizeof(WlDefragKey));
        defrag[free].timer = 5;
        defrag[free].buf = buf;
        frame = buf + 8;
        fn_02382C98(a1, frame + 4, a1[4] + 0xC);
        fn_02382C58(*(int *)(WLWORK + 0x2D0));
        fragCount = fn_0238D594(frame[4] & 0xF0, 16);
        slot->key.seqCtrl.fragNo = (unsigned short)fragCount;
        *(int *)(WLWORK + 0x518) += fragCount;
        frame[8] = a1[4] - 24;
        defrag[free].fragLength = (unsigned short)fn_0238D7A0(frame[8], fragCount);
    } else {
        fn_02394FC4(4);
    }
done:;
}
