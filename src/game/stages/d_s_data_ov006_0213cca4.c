#include "types.h"

#pragma define_section sec_data_gap56 ".data.gap56"                                                \
                                      ".data.gap56"                                                \
                                      ".data.gap56" far_data
#pragma section sec_data_gap56 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI12dScMgJump2_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sJump2RenderScale;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS12dScMgJump2_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sJump2TextSpritesByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14dScMgD3DBase_c[];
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

Lay0 _ZTI12dScMgJump2_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12dScMgJump2_c,
    &_ZTI14dScMgD3DBase_c[0],
};
Lay1 sJump2RenderScale = {{
    0x00003600,
    0x00003600,
    0x00001000,
}};
Lay2 _ZTS12dScMgJump2_c = {{
    0x53643231,
    0x4a674d63,
    0x32706d75,
    0x0000635f,
}};
Lay3 sJump2TextSpritesByLanguage = {
    &sMgTextSpritesEnglish[0], &sMgTextSpritesSpanish[0], &sMgTextSpritesFrench[0],
    &sMgTextSpritesGerman[0],  &sMgTextSpritesItalian[0],
};

#pragma section sec_data_gap56 end
