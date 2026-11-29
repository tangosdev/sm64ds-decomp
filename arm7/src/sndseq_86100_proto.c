/* Prototype for storage 0x02386100..0x02386170 (runtime 0x037FDF98).
 * SND_SetTrackAllocatableChannel(player, trackMask, channelMask).
 *
 * The retail body deliberately keeps channelMask/trackMask in r2/r3 across
 * the call to GetPlayerTrack (fn_023859CC), whose leaf body does not clobber
 * them.  The standalone b56 C pipeline always treats r0-r3 as call-clobbered,
 * so this control prototype keeps the instruction stream explicit while the C
 * shape is investigated.  Not enrolled in the tracked swap table.
 */
extern unsigned int unk_3807B04;
extern char *fn_023859CC(char *entry, int ch);

asm void fn_02386100(int player, unsigned int trackMask, unsigned int channelMask)
{
    stmfd sp!, {r4, lr}
    mov r3, r1
    ldr ip, [pc, #0x5c]
    mov r1, #0x24
    mla r4, r0, r1, ip
    mov ip, #0
    mov r0, r2, lsl #16
    mov r2, r0, lsr #16
    b @test
@loop:
    ands r0, r3, #1
    beq @next
    mov r0, r4
    mov r1, ip
    bl fn_023859CC
    cmp r0, #0
    strneh r2, [r0, #0x1e]
    ldrneb r1, [r0]
    orrne r1, r1, #0x80
    strneb r1, [r0]
@next:
    add ip, ip, #1
    mov r3, r3, lsr #1
@test:
    cmp ip, #0x10
    bge @done
    cmp r3, #0
    bne @loop
@done:
    ldmfd sp!, {r4, lr}
    bx lr
    dcd unk_3807B04
}
