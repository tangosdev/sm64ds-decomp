/* ASM IN REFERENCE: hand-written assembly in the original SDK and in the
   reference projects alike (pret/Marionea) — correct representation, not a
   decompilation gap. */
/* ARM7 reset-system entry and context restore. */

extern void fn_02383420(void);
extern void fn_02383634(int index, int arg);
extern void OSi_SendToPxi(int arg);

asm void fn_0238DC7C(void)
{
    mov r12, #0x4000000
    str r12, [r12, #0x208]
    ldr r1, =0x0380FFFC
    mov r0, #0
    str r0, [r1]
    ldr r1, =0x04000180
    mov r0, #0x100
    strh r0, [r1]
loc_238DC9C:
    ldrh r0, [r1]
    and r0, r0, #0xF
    cmp r0, #1
    bne loc_238DC9C
    ldr r1, =0x04000180
    mov r0, #0
    strh r0, [r1]
loc_238DCB8:
    ldrh r0, [r1]
    cmp r0, #1
    beq loc_238DCB8
    ldr r3, =0x027FFE00
    ldr r12, [r3, #0x34]
    mov lr, r12
    mov r11, #0x4000000
    ldmdb r11, {r0-r10}
    mov r11, #0
    bx r12
}

void OS_ResetSystem(void) {
    int i;
    fn_02383420();
    for (i = 0; i < 16; i++)
        fn_02383634(i, 1);
    *(volatile unsigned char *)0x04000508 = 0;
    *(volatile unsigned char *)0x04000509 = 0;
    OSi_SendToPxi(0x10);
    *(volatile unsigned short *)0x04000208 = 0;
    fn_0238DC7C();
}
