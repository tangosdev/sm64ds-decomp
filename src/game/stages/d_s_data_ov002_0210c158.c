#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
    void *f020;
    void *f024;
    void *f028;
    void *f02c;
    void *f030;
    void *f034;
    void *f038;
    void *f03c;
    void *f040;
    u32 f044;
    void *f048;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS6dMap_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_MAP;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI6dMap_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM15MM_PLAYER_ICONSE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z16dMap_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7dBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM13MM_MARIO_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_MARIO_L_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_MARIO_W_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM20MM_MARIO_NO_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_LUIGI_M_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM13MM_LUIGI_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_LUIGI_W_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM20MM_LUIGI_NO_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_WARIO_M_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_WARIO_L_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM13MM_WARIO_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM20MM_WARIO_NO_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_YOSHI_M_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_YOSHI_L_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM19MM_YOSHI_W_CAP_ICONE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM13MM_YOSHI_ICONE[];

Lay0 _ZTS6dMap_c = {{
    0x614d6436,
    0x00635f70,
}};
Lay1 g_profile_MAP = {
    &_Z16dMap_c_classInitv[0],
    0x014f014f,
};
Lay2 _ZTI6dMap_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS6dMap_c,
    &_ZTI7dBase_c[0],
};
Lay3 _ZN3OAM15MM_PLAYER_ICONSE = {
    &_ZN3OAM13MM_MARIO_ICONE[0],
    &_ZN3OAM19MM_MARIO_L_CAP_ICONE[0],
    &_ZN3OAM19MM_MARIO_W_CAP_ICONE[0],
    &_ZN3OAM20MM_MARIO_NO_CAP_ICONE[0],
    &_ZN3OAM19MM_LUIGI_M_CAP_ICONE[0],
    &_ZN3OAM13MM_LUIGI_ICONE[0],
    &_ZN3OAM19MM_LUIGI_W_CAP_ICONE[0],
    &_ZN3OAM20MM_LUIGI_NO_CAP_ICONE[0],
    &_ZN3OAM19MM_WARIO_M_CAP_ICONE[0],
    &_ZN3OAM19MM_WARIO_L_CAP_ICONE[0],
    &_ZN3OAM13MM_WARIO_ICONE[0],
    &_ZN3OAM20MM_WARIO_NO_CAP_ICONE[0],
    &_ZN3OAM19MM_YOSHI_M_CAP_ICONE[0],
    &_ZN3OAM19MM_YOSHI_L_CAP_ICONE[0],
    &_ZN3OAM19MM_YOSHI_W_CAP_ICONE[0],
    &_ZN3OAM13MM_YOSHI_ICONE[0],
    &_ZN3OAM13MM_LUIGI_ICONE[0],
    0x00000000,
    &_ZTI6dMap_c,
};

#pragma section sec_data_w10bb7c end
