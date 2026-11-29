/* storage 0x023A0CE0 runtime 0x027D2C58 size 0x26C + pool 0x278 main ARM.
 * Defrag following-fragment copy: scan the three reassembly slots for the
 * frame this fragment belongs to, copy the fragment body into place and,
 * when the frame completes, hand it to the data or management task. */
extern void fn_02382C98(void *a1, void *a2, int a3) /* =0x037FAB30 */;
extern int fn_0238D594(int a1, int a2) /* =0x0380542C */;
extern int fn_02394D84(void *a1, void *a2, unsigned short *node) /* =0x027C6CFC */;
extern void fn_0239477C(int a1, int a2) /* =0x027C66F4 */;
extern int fn_02394DF8(void *list, unsigned short *node) /* =0x027C6D70 */;

typedef struct {
    unsigned short fragNo : 4;
    unsigned short seqNo : 12;
} SeqCtrl;

#pragma opt_propagation off
#pragma opt_common_subs off
void fn_023A0CE0(unsigned short *frm, unsigned short *key, int unused) {
    int scanOff;
    unsigned int i;
    char *defrag;
    unsigned short *frame;
    unsigned int total;
    int offset;
    int slotOff;
    int length;
    unsigned int curLen;
    int fragDiff;
    int fragDiff2;
    defrag = *(char **)0x0380FFF4 + 0x4A0;
    frm[4] -= 24;
    for (i = 0; i < 3; i++) {
        scanOff = i * 0x18;
        unsigned short *slot = (unsigned short *)(defrag + scanOff);
        if (*(unsigned short *)(defrag + scanOff) != 0
            && key[2] == slot[4]
            && key[1] == slot[3]
            && key[0] == slot[2]
            && key[5] == slot[7]
            && key[4] == slot[6]
            && key[3] == slot[5]) {
            if ((((unsigned int)key[6] << 16) >> 20) == (((unsigned int)slot[8] << 16) >> 20)) {
                fragDiff = (int)slot[8] - (int)key[6];
                if ((fragDiff & 0x80000000) != 0)
                    return;
                offset = fragDiff * slot[1];
                length = (int)frm[4] - offset;
                if (length == 0)
                    return;
                if ((length & 0x80000000) == 0) {
                    fragDiff2 = fragDiff;
                    break;
                }
                return;
            }
        }
    }
    if (i != 3) {
        int fragCount;
        char *slot;
        unsigned int frameType;
        slotOff = i * 0x18;
        slot = defrag + slotOff;
        frame = (unsigned short *)(*(int *)(slot + 20) + 16);
        curLen = frame[8];
        total = curLen + length;
        if (total > 0x5E4) {
            fn_02394DF8((*(char **)0x0380FFF4 + 0x14C), (frame - 8));
            *(unsigned short *)(defrag + slotOff) = 0;
        } else {
            fn_02382C98((char *)&frm[18] + offset, (void *)((char *)frame + 44 + curLen), length + 1);
            frame[8] = (unsigned short)total;
            fragCount = fn_0238D594(*frm & 0xF0, 16);
            slot = defrag + slotOff;
            ((SeqCtrl *)(slot + 16))->fragNo += fragCount - fragDiff2;
            *(int *)((char *)*(char **)0x0380FFF4 + 0x518) += fragCount;
            if ((*frm & 0x100) == 0) {
                *(unsigned short *)slot = 0;
                frame[4] = (unsigned short)((frame[4] & ~0xF0) + 0x10);
                frame[8] += 24;
                frameType = frame[4] & 0xF;
                if (frameType == 0)
                    goto do17;
                if (frameType != 8)
                    goto doC;
                fn_02394D84((*(char **)0x0380FFF4 + 0x14C), (*(char **)0x0380FFF4 + 0x188), (frame - 8));
                fn_0239477C(2, 6);
                goto done;
            do17:
                fn_02394D84((*(char **)0x0380FFF4 + 0x14C), (*(char **)0x0380FFF4 + 0x1A0), (frame - 8));
                fn_0239477C(1, 7);
                goto done;
            doC:
                fn_02394DF8((*(char **)0x0380FFF4 + 0x14C), (frame - 8));
            done:;
            }
        }
    }
}
