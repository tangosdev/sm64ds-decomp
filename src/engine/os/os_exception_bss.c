/* User exception handler, its argument, the debugger flag and the
 * 0x80-byte exception context. OSi_SetExContext stores through +0x7c.
 * The two middle words are swapped in source order so they link arg-then-flag. */
#include "types.h"

void (*data_020a63a0)(u32, void *);
u32 data_020a63a8;
void *data_020a63a4;
u32 data_020a63ac[0x20];

typedef char ex_context_extent[sizeof data_020a63ac == 0x80 ? 1 : -1];
