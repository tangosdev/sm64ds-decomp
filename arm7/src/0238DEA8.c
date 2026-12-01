/* storage 0x0238DEA8 runtime 0x03805D40 linked 0x4C wram ARM.
 * Take the lock, wait until bit 0 clears, then drop the lock. */

extern void OS_LockMutex(int arg);
extern void fn_02388CD8(int arg);
extern int OS_UnlockMutex(int arg);

int fn_0238DEA8(void) {
    OS_LockMutex(0x027D8074);
    while (*(volatile unsigned short *)0x027FFF96 & 1)
        fn_02388CD8(0x100);
    return OS_UnlockMutex(0x027D8074);
}
