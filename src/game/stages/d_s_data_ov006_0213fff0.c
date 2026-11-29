#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    u32 f014;
    void *f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSnowballTextSpritesByLanguage;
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
extern u8 _ZTI15dScMgSnowball_c[];

Lay0 sSnowballTextSpritesByLanguage = {
    &sMgTextSpritesEnglish[0], &sMgTextSpritesSpanish[0], &sMgTextSpritesFrench[0],
    &sMgTextSpritesGerman[0],  &sMgTextSpritesItalian[0], 0x00000000,
    &_ZTI15dScMgSnowball_c[0],
};
