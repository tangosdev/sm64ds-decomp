/* ASM IN REFERENCE: hand-written assembly in the original SDK and in the
   reference projects alike (pret/Marionea) — correct representation, not a
   decompilation gap. */
/* OS context save, initialize, and restore primitives (ARM7). */

// HAND-ASM PRIMITIVE: OS_InitContext.
// @ 0x02381420 size 0x64 (runtime 0x037F92B8, wram)
/* storage 0x02381420 runtime 0x037F92B8 size 0x64 wram. */
/* NitroSDK OS_InitContext, predating the tst/subne stack-alignment fix. */

asm void fn_02381420(register void *context, register unsigned int newpc, register unsigned int newsp)
{
    add newpc, newpc, #4
    str newpc, [context, #0x40]

    str newsp, [context, #0x44]
    sub newsp, newsp, #0x40
    str newsp, [context, #0x38]

    ands r1, newpc, #1
    movne r1, #0x3f
    moveq r1, #0x1f
    str r1, [context]

    mov r1, #0
    str r1, [context, #0x4]
    str r1, [context, #0x8]
    str r1, [context, #0xc]
    str r1, [context, #0x10]
    str r1, [context, #0x14]
    str r1, [context, #0x18]
    str r1, [context, #0x1c]
    str r1, [context, #0x20]
    str r1, [context, #0x24]
    str r1, [context, #0x28]
    str r1, [context, #0x2c]
    str r1, [context, #0x30]
    str r1, [context, #0x34]
    str r1, [context, #0x3c]

    bx lr
}

// HAND-ASM PRIMITIVE: OS_SaveContext.
// @ 0x02381484 size 0x34 (runtime 0x037F931C, wram)
/* storage 0x02381484 runtime 0x037F931C size 0x34 wram. */
/* NitroSDK OS_SaveContext, verbatim. */

asm int fn_02381484(register void *context)
{
    add r1, r0, #0

    mrs r2, cpsr
    str r2, [r1], #0x4

    mov r0, #0xd3
    msr cpsr_c, r0
    str sp, [r1, #0x40]
    msr cpsr_c, r2

    mov r0, #1
    stmia r1, {r0-r14}
    add r0, pc, #8
    str r0, [r1, #0x3c]

    mov r0, #0
    bx lr
}

// HAND-ASM PRIMITIVE: OS_LoadContext.
// @ 0x023814B8 size 0x2C (runtime 0x037F9350, wram)
/* storage 0x023814B8 runtime 0x037F9350 size 0x2C wram. */
/* NitroSDK OS_LoadContext, verbatim (HW_PSR_CPU_MODE_MASK is 0x1f). */

asm void fn_023814B8(register void *context)
{
    mrs r1, cpsr
    bic r1, r1, #0x1f
    orr r1, r1, #0xd3
    msr cpsr_c, r1

    ldr r1, [r0], #0x4
    msr spsr_fsxc, r1

    ldr sp, [r0, #0x40]

    ldr lr, [r0, #0x3c]
    ldmia r0, {r0-r14}^
    nop

    subs pc, lr, #4
}
