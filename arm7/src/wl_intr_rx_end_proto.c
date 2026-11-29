/* Prototype consolidated TU; original function storage 0x02398BD4 runtime 0x027CAB4C size 0x294 + pool 0x2B4 main ARM.
 * RX end interrupt: walks the frames the MAC added to the RX ring (time
 * stamps them, drops broken ones) and queues task 15 for the rest of the
 * work. */
extern int fn_0239852C(void);
extern void fn_02394FC4(int);
extern void fn_0239477C(int, int);

#define WLREG(off) (*(volatile unsigned short *)(0x04808000 + (off)))
#define WLWORK (*(char **)0x0380FFF4)

void fn_02398BD4(void) {
    unsigned short *packet;
    unsigned short *nextp;
    unsigned short *timestampp;
    unsigned short *lengthp;
    unsigned int current, end;
    unsigned int tick1, tick2, hi1, hi2, ticks;
    unsigned int len;
    unsigned int type;

    WLREG(0x010) = 1;
    for (;;) {
        current = *(unsigned short *)(WLWORK + 0x49C);
        end = WLREG(0x054);
        if (current == end) {
            break;
        }
        tick1 = WLREG(0x0F8);
        hi1 = WLREG(0x0FA);
        tick2 = WLREG(0x0F8);
        hi2 = WLREG(0x0FA);
        if (tick1 > tick2) {
            ticks = (tick2 >> 4) | (hi2 << 12);
        } else {
            ticks = (tick1 >> 4) | (hi1 << 12);
        }
        packet = (unsigned short *)(0x04804000 + current * 2);
        nextp = packet + 1;
        if ((unsigned int)nextp >= 0x04805F60)
            nextp = (unsigned short *)((unsigned int)nextp - *(unsigned short *)(WLWORK + 0x396));
        timestampp = nextp + 1;
        if ((unsigned int)timestampp >= 0x04805F60)
            timestampp = (unsigned short *)((unsigned int)timestampp - *(unsigned short *)(WLWORK + 0x396));
        lengthp = timestampp + 2;
        if ((unsigned int)lengthp >= 0x04805F60)
            lengthp = (unsigned short *)((unsigned int)lengthp - *(unsigned short *)(WLWORK + 0x396));
        {
            unsigned int part = *nextp;
            packet[0] |= (part << 1) & 0x400;
        }
        *timestampp = (unsigned short)ticks;
        len = *lengthp;
        current = ((len + (current << 1) + 15) >> 2) * 2;
        if (current >= 0xFB0) {
            current -= (unsigned int)*(unsigned short *)(WLWORK + 0x396) >> 1;
        }
        if (len > 0x92C) {
            packet[0] = 0xFFFF;
            current = end;
            *(unsigned short *)(WLWORK + 0x3B0) += 1;
        } else if ((*(unsigned short *)(WLWORK + 0x61C) & 1) && current != end) {
            unsigned int next = 0x04804000 + current * 2;
            unsigned int rate;
            unsigned int status = *(unsigned short *)next;
            if (next < 0x04805F5A) {
                rate = (unsigned short)(*(unsigned short *)(next + 6) & 255);
            } else {
                rate = *(unsigned short *)(next - *(unsigned short *)(WLWORK + 0x396) + 6);
            }
            if ((status & 0x7C00) || (rate != 10 && rate != 20) || len > 0xFFF) {
                *(unsigned short *)(WLWORK + 0x3B0) += 1;
                packet[0] = 0xFFFF;
                *(unsigned short *)(WLWORK + 0x49C) = (unsigned short)end;
                *nextp = (unsigned short)end;
                break;
            }
        }
        type = packet[0] & 15;
        if (type == 12) {
            if (fn_0239852C() == 0) {
                *(unsigned int *)(WLWORK + 0x560) += 1;
            }
        }
        *(unsigned short *)(WLWORK + 0x49C) = (unsigned short)current;
        *nextp = (unsigned short)current;
    }
    if (*(unsigned short *)(WLWORK + 0x61C) & 1) {
        unsigned int prior = WLREG(0x054);
        unsigned int key = fn_0239852C();
        if (key && prior == WLREG(0x054)) {
            fn_02394FC4(0x20);
        }
    }
    if (WLREG(0x05A) != WLREG(0x054)) {
        fn_0239477C(0, 15);
    }
}
