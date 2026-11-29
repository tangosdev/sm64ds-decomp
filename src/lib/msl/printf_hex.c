/* NaN and the hex-float spellings. The two 4-byte strings have to be
 * defined nan-then-NAN so the size sort emits NAN then nan. */
#include "types.h"

char data_0209a618[4] = "nan";
char data_0209a614[4] = "NAN";
char data_0209a61c[8] = "0x0p0";
