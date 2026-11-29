/* RTC GPIO byte writer. This is original hand-written assembly: the
 * instruction-level timing loop, deliberate no-op bit manipulation, and
 * byte accesses through halfword loads/stores are part of the retail code. */

asm void fn_0238B08C(void) {
    mov ip, #0x4000000
    add ip, ip, #0x138
byte:
    stmfd sp!, {r0, r1}
    tst r0, #1
    ldreqh r1, [r0]
    ldrneh r1, [r0, #-1]
    movne r1, r1, lsr #8
    ldrh r0, [ip]
    bic r0, r0, #0x77
    orr r0, r0, #0x74
    mov r2, #0
bit:
    bic r0, r0, #3
    orr r0, r0, #0
    mov r3, #1
    tst r3, r1, lsr r2
    movne r3, #1
    moveq r3, #0
    orr r0, r0, r3
    strh r0, [ip]
    mov r3, #9
wait1:
    subs r3, r3, #1
    bne wait1
    bic r0, r0, #2
    orr r0, r0, #2
    strh r0, [ip]
    mov r3, #9
wait2:
    subs r3, r3, #1
    bne wait2
    add r2, r2, #1
    cmp r2, #8
    bne bit
    ldmfd sp!, {r0, r1}
    add r0, r0, #1
    subs r1, r1, #1
    bne byte
    bx lr
}
