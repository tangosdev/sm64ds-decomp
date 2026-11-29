#include "types.h"

#pragma define_section sec_data_gap_rtti ".data.gap_rtti"                                          \
                                         ".data.gap_rtti"                                          \
                                         ".data.gap_rtti" far_data
#pragma section sec_data_gap_rtti begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI8daOnms_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_ONIMASU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS8daOnms_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z18daOnms_c_classInitv[];

Lay0 _ZTI8daOnms_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS8daOnms_c[0],
    &_ZTI10dBgActor_c[0],
};
Lay1 g_profile_ONIMASU = {
    &_Z18daOnms_c_classInitv[0],
    0x01320135,
    0x02000002,
    0x000fa000,
    0x002ee000,
    0x01fa0000,
    0x01fa0000,
};

#pragma section sec_data_gap_rtti end
