#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    void *f00c;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    void *f00c;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    void *f00c;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV15dExtAnmTexPat_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV15dExtAnmTexSRT_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTV15dExtFrameCtrl_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15dExtAnmTexPat_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15dExtAnmTexPat_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15dExtFrameCtrl_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15dExtAnmTexSRT_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15dExtAnmTexSRT_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15dExtAnmTexPat_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15dExtFrameCtrl_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15dExtFrameCtrl_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dExtAnmMaterial_c[];

Lay0 _ZTV15dExtAnmTexPat_c = {
    &_ZN15dExtAnmTexPat_cD1Ev[0],
    &_ZN15dExtAnmTexPat_cD0Ev[0],
    0x00000000,
    &_ZTI15dExtFrameCtrl_c[0],
};
Lay1 _ZTV15dExtAnmTexSRT_c = {
    &_ZN15dExtAnmTexSRT_cD1Ev[0],
    &_ZN15dExtAnmTexSRT_cD0Ev[0],
    0x00000000,
    &_ZTI15dExtAnmTexPat_c[0],
};
Lay2 _ZTV15dExtFrameCtrl_c = {
    &_ZN15dExtFrameCtrl_cD1Ev[0],
    &_ZN15dExtFrameCtrl_cD0Ev[0],
    0x00000000,
    &_ZTI17dExtAnmMaterial_c[0],
};
