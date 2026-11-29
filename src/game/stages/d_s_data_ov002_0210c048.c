#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI12daSoundObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS12daSoundObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_SOUND_OBJ;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z22daSoundObj_c_classInitv[];

Lay0 _ZTI12daSoundObj_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12daSoundObj_c,
    &_ZTI8dActor_c[0],
};
Lay1 _ZTS12daSoundObj_c = {{
    0x61643231,
    0x6e756f53,
    0x6a624f64,
    0x0000635f,
}};
Lay2 g_profile_SOUND_OBJ = {
    &_Z22daSoundObj_c_classInitv[0],
    0x01670167,
    0x24800000,
    0x00000000,
    0x00001000,
    0x00000000,
    0x00000000,
};

#pragma section sec_data_w10bb7c end
