/* storage 0x0238DFC0 (runtime 0x03805E58): print callback pointer used by
 * SND_main.c on the alarm-overflow path.  Retail points at fn_02380D6C, an
 * empty routine; genuine SDK uses OS_PutString.  Mutable initialized data. */
extern void fn_02380D6C(void);

void (*snd_panic_print)(void) = fn_02380D6C;
