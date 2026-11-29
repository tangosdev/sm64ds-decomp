#include "types.h"

#pragma define_section sec_data_gap13 ".data.gap13"                                                \
                                      ".data.gap13"                                                \
                                      ".data.gap13" far_data
#pragma section sec_data_gap13 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[64];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021346bc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_021346c0;

Lay0 data_ov006_021346bc = {
    &data_ov006_021346c0,
};
Lay1 data_ov006_021346c0 = {{
    0x41c080e8, 0x0000820d, 0x01c08008, 0x0000828d, 0x41c880e8, 0x0000820e, 0x01c88008, 0x0000828e,
    0x41d080e8, 0x0000820e, 0x01d08008, 0x0000828e, 0x41d880e8, 0x0000820e, 0x01d88008, 0x0000828e,
    0x41e080e8, 0x0000820e, 0x01e08008, 0x0000828e, 0x41e880e8, 0x0000820e, 0x01e88008, 0x0000828e,
    0x41f080e8, 0x0000820e, 0x01f08008, 0x0000828e, 0x41f880e8, 0x0000820e, 0x01f88008, 0x0000828e,
    0x400080e8, 0x0000820e, 0x00008008, 0x0000828e, 0x400880e8, 0x0000820e, 0x00088008, 0x0000828e,
    0x401080e8, 0x0000820e, 0x00108008, 0x0000828e, 0x401880e8, 0x0000820e, 0x00188008, 0x0000828e,
    0x402080e8, 0x0000820e, 0x00208008, 0x0000828e, 0x402880e8, 0x0000820e, 0x00288008, 0x0000828e,
    0x403080e8, 0x0000820e, 0x00308008, 0x0000828e, 0x403880e8, 0x0000820f, 0x00388008, 0xffff828f,
}};

#pragma section sec_data_gap13 end
