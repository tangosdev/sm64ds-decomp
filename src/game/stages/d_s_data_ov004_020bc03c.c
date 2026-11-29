#include "types.h"

#pragma define_section sec_data_gap24 ".data.gap24"                                                \
                                      ".data.gap24"                                                \
                                      ".data.gap24" far_data
#pragma section sec_data_gap24 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;
typedef struct {
    u32 w[9];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTVN11dScMgBase_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTSN11dScMgBase_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMgBase_c15graphCallback_c14GraphCallback0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMgBase_c15graphCallback_c14GraphCallback1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMgBase_c15graphCallback_c14GraphCallback2Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMgBase_c15graphCallback_c14GraphCallback3Ev[];

Lay0 _ZTVN11dScMgBase_c15graphCallback_cE = {
    &_ZN11dScMgBase_c15graphCallback_c14GraphCallback0Ev[0],
    &_ZN11dScMgBase_c15graphCallback_c14GraphCallback1Ev[0],
    &_ZN11dScMgBase_c15graphCallback_c14GraphCallback2Ev[0],
    &_ZN11dScMgBase_c15graphCallback_c14GraphCallback3Ev[0],
};
Lay1 _ZTSN11dScMgBase_c15graphCallback_cE = {{
    0x6431314e,
    0x674d6353,
    0x65736142,
    0x3531635f,
    0x70617267,
    0x6c614368,
    0x6361626c,
    0x45635f6b,
    0x00000000,
}};

#pragma section sec_data_gap24 end
