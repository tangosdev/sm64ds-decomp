#include "types.h"

#pragma define_section sec_data_m11Rest ".data.m11Rest"                                            \
                                        ".data.m11Rest"                                            \
                                        ".data.m11Rest" far_data
#pragma section sec_data_m11Rest begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI16daObjCtMecha11_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS16daObjCtMecha11_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_CT_MECHA11;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z26daObjCtMecha11_c_classInitv[];

Lay0 _ZTI16daObjCtMecha11_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS16daObjCtMecha11_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS16daObjCtMecha11_c = {{
    0x61643631,
    0x436a624f,
    0x63654d74,
    0x31316168,
    0x0000635f,
}};
Lay2 g_profile_CT_MECHA11 = {
    &_Z26daObjCtMecha11_c_classInitv[0],
    0x00f30078,
    0x00000002,
    0x00060000,
    0x00350000,
    0x01000000,
    0x01000000,
    0x00000000,
    &_ZTI16daObjCtMecha11_c,
};

#pragma section sec_data_m11Rest end
