#include "nitro/os/printf.h"

/* local extern: the literal "\n\n", in the .data of the file around
   0x02019f10..0x0201a490 that this function closes; that file is still
   split into address-named shards, so nothing claims it yet. */
extern char data_0208ee60[];

/* Print two blank lines through the SDK's debug output. NitroStartUp calls
   it right after OS_Init. A final ROM leaves OS_PutString on the empty
   OS_PutStringInit, so on a retail cartridge it prints nothing. */
void PutStartupNewlines(void) {
    OS_PutString(data_0208ee60);
}
