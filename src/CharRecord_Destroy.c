#include "Ov007MenuMem.h"

// Long-branch veneer. #pragma long_calls makes mwccarm emit the pooled
// `ldr ip,[pc]; bx ip` absolute tail-call the ROM uses to reach the target.
#pragma long_calls on

void CharRecord_Destroy(void *p) {
    MenuMem_Free(p);
}
