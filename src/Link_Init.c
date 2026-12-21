#include "Ov007Spring.h"
#include "nitro/mi/memory.h"
#include "Ov007MenuMem.h"

extern void Link_Init(void *c);

/* Allocates a link and clears it (Link_Init). */
Ov007Link *Link_Create(void) {
    Ov007Link *c = func_ov007_020c3df4(0, sizeof(Ov007Link));
    Link_Init(c);
    return c;
}

/* Long-branch veneer: long_calls emits the pooled `ldr ip,[pc]; bx ip`
 * absolute tail-call; bracketed because the pragma is positional. */
#pragma long_calls on
void Link_Destroy(void *p) {
    func_ov007_020c3d1c(p);
}
#pragma long_calls off

void Link_Init(void *c) {
    MI_CpuClear32(c, 0x18);
}
