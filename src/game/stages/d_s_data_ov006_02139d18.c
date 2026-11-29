#include "types.h"

#pragma define_section sec_data_gap33 ".data.gap33"                                                \
                                      ".data.gap33"                                                \
                                      ".data.gap33" far_data
#pragma section sec_data_gap33 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[32];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSnowballObstacleSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSnowballCourseMeterSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02139d1c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02139d2c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02139d34;

Lay0 sSnowballObstacleSprite = {
    &data_ov006_02139d1c,
};
Lay1 sSnowballCourseMeterSprites = {
    &data_ov006_02139d2c,
    &data_ov006_02139d34,
};
Lay2 data_ov006_02139d1c = {{
    0xc1f080e0,
    0xffff4005,
}};
Lay3 data_ov006_02139d2c = {{
    0x01fc00fc,
    0xffff00a2,
}};
Lay4 data_ov006_02139d34 = {{
    0x01f840c0, 0x000000a0, 0x01f840c8, 0x000000c0, 0x01f840d0, 0x000000c0, 0x01f840d8, 0x000000c0,
    0x01f840e0, 0x000000c0, 0x01f840e8, 0x000000c0, 0x01f840f0, 0x000000c0, 0x01f840f8, 0x000000c0,
    0x21f84038, 0x000000a0, 0x21f84030, 0x000000c0, 0x21f84028, 0x000000c0, 0x21f84020, 0x000000c0,
    0x21f84018, 0x000000c0, 0x21f84010, 0x000000c0, 0x21f84008, 0x000000c0, 0x21f84000, 0xffff00c0,
}};

#pragma section sec_data_gap33 end
