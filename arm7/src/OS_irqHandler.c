/* ASM IN REFERENCE: hand-written assembly in the original SDK and in the
   reference projects alike (pret/Marionea) — correct representation, not a
   decompilation gap. */
/* OS IRQ dispatch. OS_IrqHandler acks the lowest set IRQ bit and jumps straight
 * to its table handler with lr preloaded to the thread-switch continuation,
 * so every handler returns into OS_IrqHandler_ThreadSwitch. Hand-written
 * assembly: banked-register context switch, no C expression. */

asm void fn_023805A4(void) {
    STMFD SP!, {LR}
    MOV R12, #0x4000000
    ADD R12, R12, #0x210
    LDR R1, [R12, #-8]
    CMP R1, #0
    LDMEQFD SP!, {PC}
    LDMIA R12, {R1, R2}
    ANDS R1, R1, R2
    LDMEQFD SP!, {PC}
    MOV R3, #1
    MOV R0, #0
scan:
    ANDS R2, R1, R3, LSL R0
    ADDEQ R0, R0, #1
    BEQ scan
    STR R2, [R12, #4]
    LDR R1, =0x03805DF4
    LDR R0, [R1, R0, LSL #2]
    LDR LR, =0x037F8490
    BX R0
}

extern short word_3806DE0;   /* irq wakeup mask (OS_interrupt.c clears it) */
extern int dat_03806E60[];   /* scheduler head (OS_thread.c: OSThreadInfoStorage) */

asm void OS_IrqHandler_ThreadSwitch(void) {
    LDR IP, =word_3806DE0     /* irq wakeup mask; pools at the end */
    LDRH R3, [IP]
    MOV R0, #0
    CMP R3, #0
    BEQ _resched
    STRH R0, [IP]
    LDR IP, =dat_03806E60     /* scheduler head; pools at the end */
    MOV R1, #1
    STRH R1, [IP]
    LDR IP, [IP, #0xC]
    MOV R2, #1
_wake:
    CMP IP, #0
    BEQ _resched
    LDR R0, [IP, #0x50]
    TST R3, R1, LSL R0
    STRNE R2, [IP, #0x48]
    LDR IP, [IP, #0x4C]
    B _wake

_resched:
    LDR IP, =dat_03806E60     /* same symbol again: one shared pool word */
    LDRH R1, [IP]
    CMP R1, #0
    LDREQ PC, [SP], #4
    MOV R1, #0
    STRH R1, [IP]
    MOV R3, #0xD2
    MSR CPSR_c, R3
    ADD R2, IP, #0xC
    LDR R1, [R2]
_pick:
    CMP R1, #0
    LDRNEH R0, [R1, #0x48]
    CMPNE R0, #1
    LDRNE R1, [R1, #0x4C]
    BNE _pick
    CMP R1, #0
    BNE _have
_leave:
    MOV R3, #0x92
    MSR CPSR_c, R3
    LDR PC, [SP], #4

_have:
    LDR R0, [IP, #8]
    CMP R1, R0
    BEQ _leave
    LDR R3, [IP, #0x10]
    CMP R3, #0
    BEQ _switch
    STMDB SP!, {R0, R1, IP}
    MOV LR, PC
    BX R3
    LDMIA SP!, {R0, R1, IP}
_switch:
    STR R1, [IP, #8]
    MRS R2, SPSR
    STR R2, [R0, #0]!
    LDMIB SP!, {R2, R3}
    STMIB R0!, {R2, R3}
    LDMIB SP!, {R2, R3, IP, LR}
    STMIB R0!, {R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, SP, LR}^
    STMIB R0!, {LR}
    MOV R3, #0xD3
    MSR CPSR_c, R3
    STMIB R0!, {SP}
    LDR SP, [R1, #0x44]
    MOV R3, #0xD2
    MSR CPSR_c, R3
    LDR R2, [R1, #0]!
    MSR SPSR_fc, R2
    LDR LR, [R1, #0x40]
    LDMIB R1!, {R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, SP, LR}^
    NOP
    STMDA SP!, {R0, R1, R2, R3, IP, LR}
    LDMIA SP!, {PC}
}
