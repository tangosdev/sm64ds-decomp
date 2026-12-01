/* OS system: CPSR interrupt primitives and spin wait (ARM7). */

/* 0x02382AB0 */
asm int OS_EnableInterrupts(void) {
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

/* 0x02382AC4 */
asm int OS_DisableInterrupts(void) {
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

/* 0x02382AD8 */
asm int OS_RestoreInterrupts(int a1) {
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}

/* 0x02382AF0 */
asm int OS_DisableInterrupts_IrqAndFiq(void) {
    mrs r0, cpsr
    orr r1, r0, #0xC0
    msr cpsr_c, r1
    and r0, r0, #0xC0
    bx lr
}

/* 0x02382B04 */
asm int OS_RestoreInterrupts_IrqAndFiq(int a1) {
    mrs r1, cpsr
    bic r2, r1, #0xC0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xC0
    bx lr
}

/* 0x02382B1C */
asm int OS_GetProcessorMode(void) {
    mrs r0, cpsr
    and r0, r0, #0x1F
    bx lr
}

extern int thumb_37FFFCD;

/* 0x02382B28 */
void OS_SpinWait(unsigned int a1) {
    ((void (*)(unsigned int))&thumb_37FFFCD)(a1 >> 2);
}
