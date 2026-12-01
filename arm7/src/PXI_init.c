/* storage 0x02382EF8 runtime 0x037FAD90 size 0xC wram ARM.
 * Trampoline tail-call into PXI_Init. One ABS32 pool word. */

extern int PXI_Init(void);

int fn_02382EF8(int a1) {
    (void)a1;
    return PXI_Init();
}
