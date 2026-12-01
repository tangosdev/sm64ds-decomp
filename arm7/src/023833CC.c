#pragma exceptions off

/* storage 0x023833CC runtime 0x037FB264 size 0x40 wram ARM.
 * Pool: =0x4000304. Calls fn_02383420, fn_02383410 (asm veneer),
 * OS_SpinWait, PMi_ResetControl. */

extern int fn_02383420(void);
extern void fn_02383410(int);
extern void OS_SpinWait(int);
extern int PMi_ResetControl(int);

int fn_023833CC(void) {
    unsigned short *p;
    int result;
    fn_02383420();
    fn_02383410(0x80);
    OS_SpinWait(0x40000);
    PMi_ResetControl(1);
    p = (unsigned short *)0x4000304;
    result = *p & ~1;
    *p = result;
    return result;
}
