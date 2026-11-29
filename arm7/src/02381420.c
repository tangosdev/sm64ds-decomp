// NONMATCHING (ASM-PRIMITIVE): byte-exact hand-written asm. The leak-informed NitroSDK/pret ARM7 layout has this as asm, not C.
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
