/* RTC GPIO bit-banged bus primitives. Original hand-written assembly: the exact
 * bus timing is instruction-counted. Kept as a separate asm-only unit because
 * mwccarm emits file-scope asm before C, while retail stores these after the
 * RTC_internal C functions.
 * Source order is storage order: asm functions emit in source order. */


asm void fn_0238AFA8(void) {
    MOV IP, #0x4000000
    ADD IP, IP, #0x138
    LDRH R0, [IP]
    BIC R0, R0, #0x77
    ORR R0, R0, #0x72
    STRH R0, [IP]
    MOV R3, #2
d1:
    SUBS R3, R3, #1
    BNE d1
    BIC R0, R0, #4
    ORR R0, R0, #4
    STRH R0, [IP]
    MOV R3, #2
d2:
    SUBS R3, R3, #1
    BNE d2
    BX LR
}

asm void fn_0238AFE8(void) {
    MOV IP, #0x4000000
    ADD IP, IP, #0x138
    MOV R3, #2
d1:
    SUBS R3, R3, #1
    BNE d1
    LDRH R0, [IP]
    BIC R0, R0, #4
    ORR R0, R0, #0
    STRH R0, [IP]
    MOV R3, #2
d2:
    SUBS R3, R3, #1
    BNE d2
    BX LR
}

asm void fn_0238B01C(void) {
    MOV IP, #0x4000000
    ADD IP, IP, #0x138
    ORR R1, R0, R1
    LDRH R0, [IP]
    BIC R0, R0, #0x77
    ORR R0, R0, #0x74
    MOV R2, #0
bit:
    BIC R0, R0, #3
    ORR R0, R0, #0
    MOV R3, #1
    TST R3, R1, LSR R2
    MOVNE R3, #1
    MOVEQ R3, #0
    ORR R0, R0, R3
    STRH R0, [IP]
    MOV R3, #9
d1:
    SUBS R3, R3, #1
    BNE d1
    BIC R0, R0, #2
    ORR R0, R0, #2
    STRH R0, [IP]
    MOV R3, #9
d2:
    SUBS R3, R3, #1
    BNE d2
    ADD R2, R2, #1
    CMP R2, #8
    BNE bit
    BX LR
}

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

asm void fn_0238B11C(void) {
    mov ip, #0x4000000
    add ip, ip, #0x138
L_03802FBC:
    stmdb sp!, {r0, r1}
    ldrh r0, [ip]
    bic r0, r0, #0x77
    orr r0, r0, #0x64
    mov r2, #0
    mov r1, #0
L_03802FD4:
    bic r0, r0, #3
    orr r0, r0, #0
    strh r0, [ip]
    mov r3, #9
L_03802FE4:
    subs r3, r3, #1
    bne L_03802FE4
    ldrh r0, [ip]
    and r3, r0, #1
    cmp r3, #1
    moveq r3, #0x80
    movne r3, #0
    orr r2, r3, r2, lsr #1
    bic r0, r0, #2
    orr r0, r0, #2
    strh r0, [ip]
    mov r3, #9
L_03803014:
    subs r3, r3, #1
    bne L_03803014
    add r1, r1, #1
    cmp r1, #8
    bne L_03802FD4
    ldmia sp!, {r0, r1}
    tst r0, #1
    beq L_0380304C
    ldrh r3, [r0, #-1]
    bic r3, r3, #0xff00
    mov r2, r2, lsl #8
    orr r3, r2, r3
    strh r3, [r0, #-1]
    b L_0380305C
L_0380304C:
    ldrh r3, [r0]
    bic r3, r3, #0xff
    orr r3, r3, r2
    strh r3, [r0]
L_0380305C:
    add r0, r0, #1
    subs r1, r1, #1
    bne L_03802FBC
    bx lr
}
