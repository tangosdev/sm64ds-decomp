/* TX-end and TX-beacon interrupt tasks.
 * Implementation split only: the original WlIntrTask.c evidence covers one six-function TU. */
#pragma exceptions off
#pragma dont_inline on

int WlIntrTxBeaconTask(void);
void WlIntrTxEndTask(void);
extern void fn_0239F108(void);
extern int fn_0239B3A4(void);
extern int *dat_0380FFF4;


/* 0x0239A230 */
int WlIntrTxBeaconTask(void)
{
    unsigned short *q;
    unsigned int result;

    q = (unsigned short *)((int)dat_0380FFF4 + 0x300);
    if (q[0x50] != 0)
        fn_0239F108();
    q = (unsigned short *)((int)dat_0380FFF4 + 0x200);
    result = ((unsigned int)q[0x7F] << 25) >> 31;
    if (result)
        return fn_0239B3A4();
    return result;
}

/* 0x0239A00C */
typedef struct {
    unsigned short status;
    unsigned short clientBits;
    unsigned short retry;
    unsigned short reqRate;
    unsigned short rate;
    unsigned short length;
    unsigned short frameCtrl;
    unsigned short duration;
} WlTxFrame;

typedef struct {
    unsigned short deAuthAction;
    unsigned short station;
    unsigned short time;
    unsigned short bodyLength;
    WlTxFrame frame;
} WlTxHeapFrame;

typedef struct {
    unsigned short active;
    unsigned short pendingCount;
    unsigned short count;
    unsigned short unk_06;
    unsigned char *frame;
    WlTxHeapFrame *heapFrame;
    void (*callback)(void *frame, unsigned int result);
} WlTxDesc;

void WlIntrTxEndTask(void) {
    char *txqbase = *(char **)0x0380FFF4 + 0x3E4;
    int i;
    WlTxDesc *desc;
    unsigned int diff;

    for (i = 2; i >= 0; i--) {
        desc = &((WlTxDesc *)(*(char **)0x0380FFF4 + 0x3E4))[i];
        if (*(volatile unsigned short *)(0x048080A0 + i * 4) & 0x8000)
            continue;
        if (!desc->active)
            continue;
        if (desc->heapFrame) {
            desc->heapFrame->frame.status = ((WlTxFrame *)desc->frame)->status;
            desc->heapFrame->frame.frameCtrl = ((WlTxFrame *)desc->frame)->frameCtrl;
            if (((WlTxFrame *)desc->frame)->frameCtrl & 0x4000) {
                WlTxFrame *frame = (WlTxFrame *)desc->frame;
                if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 8) {
                    unsigned short *icv = (unsigned short *)(((unsigned int)&frame->frameCtrl + frame->length - 7) & ~1u);
                    if (icv[0] == 0 && icv[1] == 0) {
                        diff = (unsigned short)(*(unsigned int *)(*(char **)0x0380FFF4 + 0x3A4) - desc->heapFrame->time);
                        *(volatile unsigned short *)0x04808032 = 0;
                        *(volatile unsigned short *)0x04808032 = 0x8000;
                        *(unsigned short *)(*(char **)0x0380FFF4 + 0x3B6) += 1;
                        if (diff > *(unsigned short *)(*(char **)0x0380FFF4 + 0x388)) {
                            desc->heapFrame->frame.status = 2;
                            desc->count++;
                            *(unsigned short *)(txqbase + 0xB0) += 1;
                            desc->callback(desc->heapFrame, 1);
                            continue;
                        }
                        desc->heapFrame->frame.retry = 0;
                        *(volatile unsigned short *)(0x048080A0 + i * 4) |= 0x8000;
                        continue;
                    }
                }
                desc->heapFrame->frame.retry += (unsigned short)(frame->retry & 255);
            } else {
                desc->heapFrame->frame.retry = ((WlTxFrame *)desc->frame)->retry & 255;
            }
            desc->count++;
            desc->callback(desc->heapFrame, 2);
        } else {
            desc->count++;
            desc->callback(desc->frame, 3);
        }
    }
}


#pragma dont_inline reset
