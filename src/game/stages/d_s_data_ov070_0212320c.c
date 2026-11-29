#include "types.h"

#pragma define_section sec_data_brqPmf ".data.brqPmf"                                              \
                                       ".data.brqPmf"                                              \
                                       ".data.brqPmf" far_data
#pragma section sec_data_brqPmf begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
} Lay2;
typedef struct {
    void *f000;
    u32 f004;
} Lay3;
typedef struct {
    void *f000;
    u32 f004;
} Lay4;
typedef struct {
    void *f000;
    u32 f004;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov070_0212322c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov070_02123224;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov070_0212321c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov070_02123214;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov070_0212320c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov070_02123234;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daBrq_c19UpdateDefeatedStateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daBrq_c19UpdateCooldownStateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daBrq_c18EnterDefeatedStateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daBrq_c16EnterActiveStateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daBrq_c18EnterCooldownStateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daBrq_c17UpdateActiveStateEv[];

Lay0 data_ov070_0212322c = {
    &_ZN7daBrq_c19UpdateDefeatedStateEv[0],
    0x00000000,
};
Lay1 data_ov070_02123224 = {
    &_ZN7daBrq_c19UpdateCooldownStateEv[0],
    0x00000000,
};
Lay2 data_ov070_0212321c = {
    &_ZN7daBrq_c18EnterDefeatedStateEv[0],
    0x00000000,
};
Lay3 data_ov070_02123214 = {
    &_ZN7daBrq_c16EnterActiveStateEv[0],
    0x00000000,
};
Lay4 data_ov070_0212320c = {
    &_ZN7daBrq_c18EnterCooldownStateEv[0],
    0x00000000,
};
Lay5 data_ov070_02123234 = {
    &_ZN7daBrq_c17UpdateActiveStateEv[0],
    0x00000000,
};

#pragma section sec_data_brqPmf end
