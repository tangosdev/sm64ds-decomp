#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov055_02111ad4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV9daLuigi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI9daLuigi_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN9daLuigi_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN9daLuigi_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];

Lay0 data_ov055_02111ad4 = {
    0x01f40000,
    0x00000000,
    &_ZTI9daLuigi_c[0],
};
Lay1 _ZTV9daLuigi_c = {
    &_ZN9daLuigi_c13InitResourcesEv[0],         &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],     &_ZN9daLuigi_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
};
