/* storage 0x02382B38 runtime 0x037FA9D0 size 0x14 wram ARM. No pool, two calls. */

extern void OS_DisableInterrupts(void);
extern void fn_02380594(void);

void OS_Terminate(void) {
    for (;;) {
        OS_DisableInterrupts();
        fn_02380594();
    }
}
