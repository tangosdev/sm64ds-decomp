/* Wireless TX-buffer consistency check and recovery (wl_tx_check.c). */

#define WCheckTxBufIdBeforeFrame fn_023951A4
#define WaitMacStop fn_02395160
#define RestoreTxFrame fn_02395114
#define WCheckTxBuf fn_02395008
#define CopyTxFrmToMacBuf fn_023A05A4
#define MakeBeaconFrame fn_0239F228
#define MakePsPollFrame fn_0239E8C8

extern char *unk_380FFF4;
extern unsigned short half_4808004;
extern void CopyTxFrmToMacBuf(int frame, int source);
extern void MakeBeaconFrame(void);
extern void MakePsPollFrame(unsigned short aid);

int WCheckTxBufIdBeforeFrame(int *block) {
    unsigned short *head;
    unsigned short *body;
    unsigned short *p;
    int one;

    body = *(unsigned short **)((char *)block + 8);
    head = body - 2;
    if (head[0] != 0xB6B8 || head[1] != 0x1D46) {
        one = 1;
        body[5] = (unsigned short)one;
        head[0] = 0xB6B8;
        head[1] = 0x1D46;
        p = *(unsigned short **)((char *)block + 8);
        p = (unsigned short *)((char *)p + 0xC);
        p[0] = 0xB6B8;
        p[1] = 0x1D46;
        {
            unsigned short *counter = (unsigned short *)(unk_380FFF4 + 0x3B2);
            *counter = (unsigned short)(*counter + 1);
        }
        return one;
    }
    return 0;
}

void WaitMacStop(void) {
    volatile unsigned short *flag = (volatile unsigned short *)0x04808004;
    volatile unsigned short *poll = (volatile unsigned short *)0x04808214;
    int left;
    unsigned short s;

    *flag = 0;
    left = 16;
    goto test;
body:
    s = *poll;
    if (s == 0)
        return;
    if (s == 9)
        return;
    left = left - 1;
test:
    if (left != 0)
        goto body;
}

int RestoreTxFrame(unsigned short *block) {
    int value;
    unsigned short *counter;

    value = block[0];
    if (value != 0) {
        WaitMacStop();
        CopyTxFrmToMacBuf(*(int *)((char *)block + 8), *(int *)((char *)block + 12) - 0x10);
        counter = (unsigned short *)(unk_380FFF4 + 0x3B4);
        value = *counter + 1;
        *counter = (unsigned short)value;
    }
    return value;
}

int WCheckTxBuf(void) {
    char *base;
    char *blk;
    unsigned short mode;

    base = unk_380FFF4;
    blk = base + 0x3E4;
    mode = *(unsigned short *)(base + 0x314);
    switch (mode) {
    case 1:
        if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x78)) != 0) {
            WaitMacStop();
            MakeBeaconFrame();
        }
        if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x28)) != 0)
            RestoreTxFrame((unsigned short *)(blk + 0x28));
        break;
    case 2:
        WCheckTxBufIdBeforeFrame((int *)(blk + 0x64));
        if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x28)) != 0) {
            if (*(unsigned short *)(blk + 0x28) != 0)
                WaitMacStop();
            base = unk_380FFF4;
            MakePsPollFrame(*(unsigned short *)(base + 0x366));
            base = unk_380FFF4;
            {
                unsigned short *counter = (unsigned short *)(base + 0x3B4);
                *counter = (unsigned short)(*counter + 1);
            }
        }
        break;
    case 3:
        break;
    }
    if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x14)) != 0)
        RestoreTxFrame((unsigned short *)(blk + 0x14));
    if (WCheckTxBufIdBeforeFrame((int *)blk) != 0)
        RestoreTxFrame((unsigned short *)blk);
    {
        unsigned short flag = half_4808004;
        if (flag == 0) {
            flag = 1;
            half_4808004 = flag;
        }
        return flag;
    }
}
