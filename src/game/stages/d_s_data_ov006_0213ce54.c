#include "types.h"

#pragma define_section sec_data_gap57 ".data.gap57"                                                \
                                      ".data.gap57"                                                \
                                      ".data.gap57" far_data
#pragma section sec_data_gap57 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    u32 w[5];
} Lay2;
typedef struct {
    u32 w[5];
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay4;
typedef struct {
    u32 w[5];
} Lay5;
typedef struct {
    u32 w[8];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI12dScMgLuigi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS12dScMgLuigi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sLuigiBoardFlags;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sLuigiBoardModes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sLuigiTextSpritesByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sLuigiBoardMovers;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sLuigiWantedPicks;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11dScMgBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sMgTextSpritesEnglish[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sMgTextSpritesSpanish[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sMgTextSpritesFrench[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sMgTextSpritesGerman[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sMgTextSpritesItalian[];

Lay0 _ZTI12dScMgLuigi_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12dScMgLuigi_c,
    &_ZTI11dScMgBase_c[0],
};
Lay1 _ZTS12dScMgLuigi_c = {{
    0x53643231,
    0x4c674d63,
    0x69676975,
    0x0000635f,
}};
Lay2 sLuigiBoardFlags = {{
    0x01000000,
    0x00000001,
    0x00000000,
    0x00000000,
    0x00000000,
}};
Lay3 sLuigiBoardModes = {{
    0x00030201,
    0x00000300,
    0x00000400,
    0x00000000,
    0x00000000,
}};
Lay4 sLuigiTextSpritesByLanguage = {
    &sMgTextSpritesEnglish[0], &sMgTextSpritesSpanish[0], &sMgTextSpritesFrench[0],
    &sMgTextSpritesGerman[0],  &sMgTextSpritesItalian[0],
};
Lay5 sLuigiBoardMovers = {{
    0x00000000,
    0x00000300,
    0x06020000,
    0x02000700,
    0x00060000,
}};
Lay6 sLuigiWantedPicks = {{
    0x02010300,
    0x02010300,
    0x00020003,
    0x00020103,
    0x01020301,
    0x01020103,
    0x01020100,
    0x00000001,
}};

#pragma section sec_data_gap57 end
