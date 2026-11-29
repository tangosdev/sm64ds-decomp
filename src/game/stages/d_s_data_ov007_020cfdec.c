#include "types.h"

#pragma define_section sec_rodata_gap25 ".rodata.gap25"                                            \
                                        ".rodata.gap25"                                            \
                                        ".rodata.gap25" far_data
#pragma section sec_rodata_gap25 begin

typedef struct {
    u32 w[42];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020cfdec;

Lay0 data_ov007_020cfdec = {{
    0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3,
    0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fad, 0x00000f73, 0x00000f1a, 0x00000eac,
    0x00000e2e, 0x00000da9, 0x00000d23, 0x00000ca6, 0x00000c37, 0x00000bde, 0x00000ba4,
    0x00000b8f, 0x00000bad, 0x00000bff, 0x00000c77, 0x00000d0a, 0x00000da9, 0x00000e48,
    0x00000edb, 0x00000f53, 0x00000fa5, 0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3,
    0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00000fc3, 0x00001000,
}};

#pragma section sec_rodata_gap25 end
