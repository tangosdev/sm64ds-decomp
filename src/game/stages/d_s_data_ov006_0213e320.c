#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sRouletteTextSpritesByLanguage;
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

Lay0 sRouletteTextSpritesByLanguage = {
    &sMgTextSpritesEnglish[0], &sMgTextSpritesSpanish[0], &sMgTextSpritesFrench[0],
    &sMgTextSpritesGerman[0],  &sMgTextSpritesItalian[0],
};
