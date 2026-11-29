#include "types.h"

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
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSlot1Sprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213e848[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213e688[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213e928[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213e888[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213e8a8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213ea60[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sSlot1SymbolIcon0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sSlot1SymbolIcon1[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sSlot1SymbolIcon2[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sSlot1SymbolIcon3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sSlot1SymbolIcon4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sSlot1SymbolIcon5[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213e908[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 sSlot1GameOverReelSprite[];

Lay0 sSlot1Sprites = {
    &data_ov006_0213e848[0], &data_ov006_0213e688[0],      &data_ov006_0213e928[0],
    &data_ov006_0213e888[0], &data_ov006_0213e8a8[0],      &data_ov006_0213ea60[0],
    &sSlot1SymbolIcon0[0],   &sSlot1SymbolIcon1[0],        &sSlot1SymbolIcon2[0],
    &sSlot1SymbolIcon3[0],   &sSlot1SymbolIcon4[0],        &sSlot1SymbolIcon5[0],
    &data_ov006_0213e908[0], &sSlot1GameOverReelSprite[0],
};
