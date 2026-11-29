/* Arena init flag and the nine per-arena heap-info pointers. Ids in
 * use are 0, 2, 3, 4, 5 and 6; the table is nine pointers. */
#include "types.h"

struct OSHeapInfo;

unsigned int OSi_Initialized;
struct OSHeapInfo *OSiHeapInfo[9];
