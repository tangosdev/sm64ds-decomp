#pragma exceptions off

/* storage 0x02383374 runtime 0x037FB20C size 0x40 wram ARM.
 * Pools: =0x4000304, =0x7AB80. Calls PMi_SetControl, fn_023833BC (asm veneer),
 * OS_SpinWait, fn_02383438. */

extern int PMi_SetControl(int);
extern void fn_023833BC(int);
extern int OS_SpinWait(int);
extern int fn_02383438(int);

int fn_02383374(void) {
    *(unsigned short *)0x4000304 |= 1;
    PMi_SetControl(1);
    fn_023833BC(0x100);
    return fn_02383438(OS_SpinWait(0x7AB80));
}
