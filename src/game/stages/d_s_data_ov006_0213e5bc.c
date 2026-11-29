#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS12dScMgSlot1_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN12dScMgSlot1_c9betIcon_cE[];

Lay0 _ZTS12dScMgSlot1_c = {
    0x53643231, 0x53674d63, 0x31746f6c, 0x0000635f, 0x00000000, &_ZTIN12dScMgSlot1_c9betIcon_cE[0],
};
