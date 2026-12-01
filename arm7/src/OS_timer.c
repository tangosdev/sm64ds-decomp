/* OS timer reservation (ARM7). */

/* Genuine name per nitrosdk os_timer.c. */
static unsigned short OSi_TimerReserved;

/* 0x02381E94 */
void OSi_SetTimerReserved(int a1) {
    int r = OSi_TimerReserved | (1 << a1);
    OSi_TimerReserved = (unsigned short)r;
}
