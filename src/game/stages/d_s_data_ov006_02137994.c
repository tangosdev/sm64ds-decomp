#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02137998;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSmartballWingBodySprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213799c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021379ac[];

Lay0 data_ov006_02137998 = {
    &data_ov006_0213799c,
};
Lay1 sSmartballWingBodySprites = {
    &data_ov006_021379ac[0],
};
Lay2 data_ov006_0213799c = {{
    0x81ec44f8,
    0x000011da,
    0x000c84f8,
    0xffff11de,
}};

#pragma section sec_data_gap31 end
