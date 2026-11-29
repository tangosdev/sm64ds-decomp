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
    void *f038;
    void *f03c;
    void *f040;
    void *f044;
    void *f048;
    void *f04c;
    void *f050;
    void *f054;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 OS_IRQTable;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OS_IrqDummy[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqTimer0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqTimer1[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqTimer2[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqTimer3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqDma0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqDma1[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqDma2[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 OSi_IrqDma3[];

Lay0 OS_IRQTable = {
    &OS_IrqDummy[0],   &OS_IrqDummy[0],   &OS_IrqDummy[0], &OSi_IrqTimer0[0], &OSi_IrqTimer1[0],
    &OSi_IrqTimer2[0], &OSi_IrqTimer3[0], &OS_IrqDummy[0], &OSi_IrqDma0[0],   &OSi_IrqDma1[0],
    &OSi_IrqDma2[0],   &OSi_IrqDma3[0],   &OS_IrqDummy[0], &OS_IrqDummy[0],   &OS_IrqDummy[0],
    &OS_IrqDummy[0],   &OS_IrqDummy[0],   &OS_IrqDummy[0], &OS_IrqDummy[0],   &OS_IrqDummy[0],
    &OS_IrqDummy[0],   &OS_IrqDummy[0],
};
