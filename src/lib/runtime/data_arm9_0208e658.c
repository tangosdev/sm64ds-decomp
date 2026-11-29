#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 w[2];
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
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay4;
typedef struct {
    u32 w[3];
} Lay5;
typedef struct {
    u32 w[3];
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    u32 f010;
    void *f014;
} Lay7;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay8;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    u32 f010;
    void *f014;
} Lay9;
typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay10;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI5dCc_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS5dCc_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI10dCcAcPos_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTI7dCcAc_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTI8dCcPos_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTS7dCcAc_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTS8dCcPos_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 _ZTV8dCcPos_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 _ZTS10dCcAcPos_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 _ZTV7dCcAc_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 _ZTV5dCc_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dCcPos_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dCcPos_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dCcPos_c6GetPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dCcPos_c10GetOwnerIDEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dCcAc_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dCcAc_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dCcAc_c6GetPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dCcAc_c10GetOwnerIDEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN5dCc_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN5dCc_cD0Ev[];

Lay0 _ZTI5dCc_c = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS5dCc_c,
};
Lay1 _ZTS5dCc_c = {{
    0x63436435,
    0x0000635f,
}};
Lay2 _ZTI10dCcAcPos_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS10dCcAcPos_c,
    &_ZTI7dCcAc_c,
};
Lay3 _ZTI7dCcAc_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS7dCcAc_c,
    &_ZTI5dCc_c,
};
Lay4 _ZTI8dCcPos_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS8dCcPos_c,
    &_ZTI5dCc_c,
};
Lay5 _ZTS7dCcAc_c = {{
    0x63436437,
    0x635f6341,
    0x00000000,
}};
Lay6 _ZTS8dCcPos_c = {{
    0x63436438,
    0x5f736f50,
    0x00000063,
}};
Lay7 _ZTV8dCcPos_c = {
    &_ZN8dCcPos_cD1Ev[0],           &_ZN8dCcPos_cD0Ev[0], &_ZN8dCcPos_c6GetPosEv[0],
    &_ZN8dCcPos_c10GetOwnerIDEv[0], 0x00000000,           &_ZTI7dCcAc_c,
};
Lay8 _ZTS10dCcAcPos_c = {
    0x43643031, 0x50634163, 0x635f736f, 0x00000000, 0x00000000, &_ZTI8dCcPos_c,
};
Lay9 _ZTV7dCcAc_c = {
    &_ZN7dCcAc_cD1Ev[0],           &_ZN7dCcAc_cD0Ev[0], &_ZN7dCcAc_c6GetPosEv[0],
    &_ZN7dCcAc_c10GetOwnerIDEv[0], 0x00000000,          &_ZTI5dCc_c,
};
Lay10 _ZTV5dCc_c = {
    &_ZN5dCc_cD1Ev[0], &_ZN5dCc_cD0Ev[0], 0x00000000, 0x00000000, 0x00000000, &_ZTI10dCcAcPos_c,
};
