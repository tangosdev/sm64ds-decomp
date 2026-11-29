#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay1;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV20cMgSmartball_dokan_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSmartballTextSpritesByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSmartballOptionNcgByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20cMgSmartball_dokan_c12SaveSnapshotEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20cMgSmartball_dokan_c6UpdateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20cMgSmartball_dokan_c14RestoreInitialEv[];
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
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI24cMgSmartball_propeller_c[];

Lay0 _ZTV20cMgSmartball_dokan_c = {
    &_ZN20cMgSmartball_dokan_c12SaveSnapshotEv[0],
    &_ZN20cMgSmartball_dokan_c6UpdateEv[0],
    &_ZN20cMgSmartball_dokan_c14RestoreInitialEv[0],
};
Lay1 sSmartballTextSpritesByLanguage = {
    &sMgTextSpritesEnglish[0], &sMgTextSpritesSpanish[0], &sMgTextSpritesFrench[0],
    &sMgTextSpritesGerman[0],  &sMgTextSpritesItalian[0],
};
Lay2 sSmartballOptionNcgByLanguage = {
    0x000000de,
    0x000000df,
    0x000000db,
    0x000000dc,
    0x000000dd,
    0x00000000,
    &_ZTI24cMgSmartball_propeller_c[0],
};
