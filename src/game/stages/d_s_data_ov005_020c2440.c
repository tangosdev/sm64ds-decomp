#include "types.h"

#pragma define_section sec_data_early ".data.early"                                                \
                                      ".data.early"                                                \
                                      ".data.early" far_data
#pragma section sec_data_early begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_MINIGAME;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI11dScMiniGm_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS11dScMiniGm_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21dScMiniGm_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dScene_c[];

Lay0 g_profile_MINIGAME = {
    &_Z21dScMiniGm_c_classInitv[0],
    0x00080005,
};
Lay1 _ZTI11dScMiniGm_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS11dScMiniGm_c,
    &_ZTI8dScene_c[0],
};
Lay2 _ZTS11dScMiniGm_c = {{
    0x53643131,
    0x6e694d63,
    0x5f6d4769,
    0x00000063,
}};

#pragma section sec_data_early end
