#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[1];
} Lay2;
typedef struct {
    u32 w[1];
} Lay3;
typedef struct {
    void *f000;
    void *f004;
} Lay4;
typedef struct {
    void *f000;
    void *f004;
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_02099fa4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_02099fa8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_02099fb0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_02099fac;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sPlaneDrawingFunctions;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sRotationFunctions;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sUpVector;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 SPLUtil_DrawXYPlane[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 SPLUtil_DrawXZPlane[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 SPLUtil_RotateY[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 SPLUtil_RotateXYZ[];

Lay0 data_02099fa4 = {{
    0x0000000f,
}};
Lay1 data_02099fa8 = {{
    0x0000005a,
}};
Lay2 data_02099fb0 = {{
    0x00000004,
}};
Lay3 data_02099fac = {{
    0x00000226,
}};
Lay4 sPlaneDrawingFunctions = {
    &SPLUtil_DrawXYPlane[0],
    &SPLUtil_DrawXZPlane[0],
};
Lay5 sRotationFunctions = {
    &SPLUtil_RotateY[0],
    &SPLUtil_RotateXYZ[0],
};
Lay6 sUpVector = {{
    0x10000000,
    0x00000000,
}};
