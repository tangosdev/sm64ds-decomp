/* ASM IN REFERENCE: hand-written assembly in the original SDK and in the
   reference projects alike (pret/Marionea) — correct representation, not a
   decompilation gap. */
/* ARM7 microphone multiple-interrupt support. */

typedef unsigned int u32;

extern int OS_DisableInterrupts(void);
extern void *OS_RestoreInterrupts(int a1);
/* Mic interrupt service state, 4 cells (coined; inline-asm literals that name the
 * same address are a documented leftover). */
static int MICi_IntrState[4];
#define dword_38098A8 MICi_IntrState
extern void (*OS_IRQTable[])(void);

static const struct {
    u32 mask;
    u32 shift;
} mic_bit_table[22] = {
    { 0x00000040, 6 }, { 0x01000000, 24 }, { 0x00080000, 19 }, { 0x00100000, 20 },
    { 0x00040000, 18 }, { 0x00000008, 3 }, { 0x00000010, 4 }, { 0x00000020, 5 },
    { 0x00000100, 8 }, { 0x00000200, 9 }, { 0x00000400, 10 }, { 0x00000800, 11 },
    { 0x00001000, 12 }, { 0x00002000, 13 }, { 0x00000002, 1 }, { 0x00000004, 2 },
    { 0x00000001, 0 }, { 0x00010000, 16 }, { 0x00400000, 22 }, { 0x00000080, 7 },
    { 0x00020000, 17 }, { 0x00800000, 23 }
};

void fn_0238BB20(void);

asm void fn_0238BB20(void) {
    mov ip, #0x4000000
    add r1, ip, #0x208
    ldrh r0, [r1]
    tst r0, r0
    bxeq lr
    ldr r3, [ip, #0x210]
    ldr r1, [ip, #0x214]
    ands r2, r1, r3
    bxeq lr
    ldr r0, =0x1DF3FFF
    tst r2, r0
    streq r2, [ip, #0x214]
    bxeq lr
    stmdb sp!, {lr}
    mrs r0, spsr
    stmdb sp!, {r0}
    stmdb sp, {sp, lr} ^
    sub sp, sp, #8
    mov r0, #0xdf
    msr cpsr_c, r0
    ldr r1, =0x3806E60
    ldrh r0, [r1, #4]
    add r0, r0, #1
    strh r0, [r1, #4]
    ldr r1, =0x38098A8
    cmp r0, #1
    moveq r0, sp
    ldreq sp, [r1, #4]
    streq r0, [r1, #4]
    stmdb sp!, {r3}
    ldr r1, =0x3805A64
    ldr r0, [r1]
    tst r0, r2
    strne r0, [ip, #0x214]
    ldrne r0, [r1, #4]
    ldrne r3, =0x3805DF4
    ldrne r0, [r3, r0, lsl #2]
    bne L_03803A94
    mov r3, #1
L_03803A54:
    ldr r0, [r1, r3, lsl #3]
    tst r0, r2
    addeq r3, r3, #1
    beq L_03803A54
    str r0, [ip, #0x214]
    add r0, r1, r3, lsl #3
    ldr r2, [r0, #4]
    ldr r3, =0x3805DF4
    ldr r0, [r3, r2, lsl #2]
    ldr r2, =0x3806E60
    ldrh r3, [r2, #4]
    cmp r3, #1
    ldreq r2, [r1]
    streq r2, [ip, #0x210]
    moveq r2, #0x1f
    msreq cpsr_c, r2
L_03803A94:
    ldr r1, [ip, #0x210]
    stmdb sp!, {r1}
    add lr, pc, #0
    bx r0
    mov r0, #0xdf
    msr cpsr_c, r0
    mov ip, #0x4000000
    ldmia sp!, {r0}
    ldr r1, [ip, #0x210]
    eor r2, r0, r1
    and r1, r2, r1
    and r0, r2, r0
    ldmia sp!, {r3}
    orr r3, r3, r1
    bic r3, r3, r0
    str r3, [ip, #0x210]
    ldr r2, =0x3806E60
    ldr r3, =0x38098A8
    ldrh r0, [r2, #4]
    subs r1, r0, #1
    strh r1, [r2, #4]
    moveq r0, sp
    ldreq sp, [r3, #4]
    streq r0, [r3, #4]
    mov r0, #0xd2
    msr cpsr_c, r0
    ldmia sp, {sp, lr} ^
    mov r0, r0
    add sp, sp, #8
    ldmia sp!, {r0}
    msr spsr_fc, r0
    tst r1, r1
    ldreq r0, =0x37F8490
    addeq lr, pc, #0
    bxeq r0
    ldmia sp!, {pc}
}

unsigned fn_0238BD5C(unsigned result, int a2) {
    int v2 = 0;
    do {
        if ((result & 1) != 0)
            OS_IRQTable[v2] = (void (*)(void))a2;
        result >>= 1;
        ++v2;
    } while (v2 < 25);
    return result;
}

void *fn_0238BCF0(void) {
    int v0 = *(int *)0x0380FFFC;
    if (v0 != 0x038039B8) {
        int *v2 = dword_38098A8;
        *v2 = 0;
        v2[1] = 0x0380FE80;
        v2[2] = 64;
        v2[3] = v0;
        int v3 = OS_DisableInterrupts();
        *(int *)0x0380FFFC = 0x038039B8;
        return OS_RestoreInterrupts(v3);
    }
    return (void *)0x038039B8;
}

void *fn_0238BCA4(void) {
    if (*(void **)0x0380FFFC == (void *)0x038039B8) {
        int v1 = OS_DisableInterrupts();
        *(int *)0x0380FFFC = dword_38098A8[3];
        return OS_RestoreInterrupts(v1);
    }
    return (void *)0x038039B8;
}
