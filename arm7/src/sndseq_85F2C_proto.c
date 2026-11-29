/* Prototype for storage 0x02385F2C..0x02385FC0 (runtime 0x037FDDC4).
 * SNDi_SetTrackParam(player, trackMask, offset, value, size).
 *
 * The retail body deliberately keeps offset/value in r2/r3 across the call to
 * GetPlayerTrack (fn_023859CC), whose leaf body does not clobber them.  The
 * standalone b56 C pipeline always treats r0-r3 as call-clobbered, so this
 * control prototype keeps the instruction stream explicit while the C shape is
 * investigated.  Not enrolled in the tracked swap table.
 */
extern unsigned int unk_3807B04;
extern char *fn_023859CC(char *entry, int ch);

asm void fn_02385F2C(int player, unsigned int trackMask, unsigned int offset,
                     unsigned int value, int size)
{
    stmfd sp!, {r4-r8, lr}
    mov r4, r1
    ldr ip, [sp, #0x18]
    ldr r5, [pc, #0x7c]
    mov r1, #0x24
    mla r8, r0, r1, r5
    mov r7, #0
    mov r0, r3, lsl #16
    mov r5, r0, lsr #16
    and r6, r3, #0xff
    b @test
@loop:
    ands r0, r4, #1
    beq @next
    mov r0, r8
    mov r1, r7
    bl fn_023859CC
    cmp r0, #0
    beq @next
    cmp ip, #1
    beq @store_byte
    cmp ip, #2
    beq @store_half
    cmp ip, #4
    streq r3, [r0, r2]
    b @next
@store_byte:
    strb r6, [r0, r2]
    b @next
@store_half:
    strh r5, [r0, r2]
@next:
    add r7, r7, #1
    mov r4, r4, lsr #1
@test:
    cmp r7, #0x10
    bge @done
    cmp r4, #0
    bne @loop
@done:
    ldmfd sp!, {r4-r8, lr}
    bx lr
    dcd unk_3807B04
}
