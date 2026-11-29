/* RTC GPIO start sequence. Original hand-written assembly: the exact bus timing is instruction-counted.
 * storage 0x0238AFA8 runtime 0x03802E40 size 0x40 wram ARM. */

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
