/* storage 0x023990E4 runtime 0x027CB05C size 0x1B4 + pool 0x1F4 main ARM.
 * RX count-up interrupt: if no TX queue has been able to send for a while
 * the TX side is reset (workaround bit 3); repairs the RX ring pointers
 * when they leave the ring (workaround bit 0) and re-checks TX buffers. */
extern void fn_02395008(void);

#define WLREG(off) (*(volatile unsigned short *)(0x04808000 + (off)))
#define WLWORK (*(char **)0x0380FFF4)

void fn_023990E4(void) {
    unsigned int status;
    unsigned int previous;
    unsigned short *txq;
    unsigned int busy;

    WLREG(0x010) = 4;
    status = WLREG(0x1A8);
    if ((*(unsigned short *)(WLWORK + 0x61C) & 8) && (status & 0x400)) {
        txq = (unsigned short *)(WLWORK + 0x3E4);
        busy = WLREG(0x0B0);
        if (!((busy & 1) && txq[0])
            && !((busy & 4) && txq[10])
            && !((busy & 8) && txq[20])
            && !(WLREG(0x19C) & 1)) {
            WLREG(0x032) = 0;
            WLREG(0x032) = 0x8000;
            *(unsigned short *)(WLWORK + 0x49A) = 0;
        } else {
            previous = *(unsigned short *)(WLWORK + 0x49A);
            *(unsigned short *)(WLWORK + 0x49A) += 1;
            if (previous > 12) {
                *(unsigned short *)(WLWORK + 0x49A) = 0;
                WLREG(0x032) = 0;
                WLREG(0x032) = 0x8000;
                *(unsigned short *)(WLWORK + 0x3B6) += 1;
            }
        }
    }
    if ((*(unsigned short *)(WLWORK + 0x61C) & 1) && (status & 0x60)) {
        int position = WLREG(0x054);
        if (position >= (int)(WLREG(0x052) - 0x4000) / 2
            || position < (int)(WLREG(0x050) - 0x4000) / 2) {
            WLREG(0x056) = WLREG(0x05A);
            WLREG(0x030) = 0x8001;
            *(unsigned short *)(WLWORK + 0x496) += 1;
        }
        fn_02395008();
    }
}
