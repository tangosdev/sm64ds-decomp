/* OS timer reservation (ARM7). */

extern unsigned short word_3806FCC;

/* 0x02381E94 */
void OSi_SetTimerReserved(int a1) {
    int r = word_3806FCC | (1 << a1);
    word_3806FCC = (unsigned short)r;
}
