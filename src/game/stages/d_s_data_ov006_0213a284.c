#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    void *f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
    void *f018;
    u32 f01c;
    void *f020;
    u32 f024;
    void *f028;
    u32 f02c;
    void *f030;
    u32 f034;
    void *f038;
    u32 f03c;
    void *f040;
    u32 f044;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
    void *f018;
    u32 f01c;
    void *f020;
    u32 f024;
    void *f028;
    u32 f02c;
    void *f030;
    u32 f034;
    void *f038;
    u32 f03c;
    void *f040;
    u32 f044;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213a284;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213a2cc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139e2c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213a18c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139f4c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139f7c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139fac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139eec[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139f1c[];

Lay0 data_ov006_0213a284 = {
    &data_ov006_02139e2c[0], 0x00000003, &data_ov006_0213a18c[0], 0x00000003,
    &data_ov006_02139f4c[0], 0x00000003, &data_ov006_02139f7c[0], 0x00000005,
    &data_ov006_02139fac[0], 0x00000014, &data_ov006_02139eec[0], 0x00000005,
    &data_ov006_02139f1c[0], 0x00000005, &data_ov006_02139eec[0], 0x00000005,
    &data_ov006_02139fac[0], 0x00000005,
};
Lay1 data_ov006_0213a2cc = {
    &data_ov006_02139eec[0], 0x00000005, &data_ov006_02139f1c[0], 0x00000005,
    &data_ov006_02139eec[0], 0x00000005, &data_ov006_02139fac[0], 0x00000014,
    &data_ov006_02139eec[0], 0x00000005, &data_ov006_02139f1c[0], 0x00000005,
    &data_ov006_02139eec[0], 0x00000005, &data_ov006_02139fac[0], 0x00000005,
    &data_ov006_02139eec[0], 0x00000005,
};

#pragma section sec_data_gap38 end
