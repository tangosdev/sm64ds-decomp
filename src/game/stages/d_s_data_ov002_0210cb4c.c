#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;
typedef struct {
    u32 w[6];
} Lay2;
typedef struct {
    u32 w[12];
} Lay3;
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
} Lay4;
typedef struct {
    u32 w[163];
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM8VS_PAUSEE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sEntranceWipes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sDoorVariants;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sDoorActorIds;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sObjectLoaders;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sObjToActorIdTable;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z19LoadStandardObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z19LoadEntranceObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z19LoadPathNodeObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z15LoadPathObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z15LoadViewObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z17LoadSimpleObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z25LoadTeleportSourceObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23LoadTeleportDestObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z14LoadFogObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z15LoadDoorObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z15LoadExitObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z22LoadMinimapTileObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23LoadMinimapScaleObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23LoadUnusedType13ObjectsRN11LVL_Overlay11ObjSubTableEaj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21LoadStarCameraObjectsRN11LVL_Overlay11ObjSubTableEaj[];

Lay0 _ZN3OAM8VS_PAUSEE = {{
    0x81e040f8,
    0x00004084,
    0x800040f8,
    0xffff4088,
}};
Lay1 sEntranceWipes = {{
    0x060505ff,
    0xffff0505,
    0x05ff0505,
    0x00060505,
    0x00000000,
}};
Lay2 sDoorVariants = {{
    0x02010000,
    0x08070604,
    0x0201000e,
    0x0f050303,
    0x09121110,
    0x0d0c0b0a,
}};
Lay3 sDoorActorIds = {{
    0x0161015c,
    0x01610161,
    0x01610161,
    0x01610161,
    0x01620161,
    0x01620162,
    0x01610162,
    0x01610161,
    0x01610161,
    0x01610161,
    0x01610161,
    0x01610161,
}};
Lay4 sObjectLoaders = {
    &_Z19LoadStandardObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z19LoadEntranceObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z19LoadPathNodeObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z15LoadPathObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z15LoadViewObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z17LoadSimpleObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z25LoadTeleportSourceObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z23LoadTeleportDestObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z14LoadFogObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z15LoadDoorObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z15LoadExitObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z22LoadMinimapTileObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z23LoadMinimapScaleObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z23LoadUnusedType13ObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
    &_Z21LoadStarCameraObjectsRN11LVL_Overlay11ObjSubTableEaj[0],
};
Lay5 sObjToActorIdTable = {{
    0x00aa00bf, 0x00ac00ab, 0x00ae00ad, 0x001d00af, 0x001f001e, 0x014d00db, 0x00dc001c, 0x00c800dd,
    0x00ca00c9, 0x00ce00c6, 0x00cb00b5, 0x000f00cc, 0x00130010, 0x001a0132, 0x000e00c2, 0x00150014,
    0x00170016, 0x00190018, 0x0120001b, 0x01220121, 0x011e0117, 0x000b0133, 0x0028000c, 0x00440043,
    0x01140151, 0x002900cf, 0x015700d0, 0x01500158, 0x00df00bd, 0x00fa00f9, 0x00b200b1, 0x00b400b3,
    0x00a500a4, 0x00d100a1, 0x00d300d2, 0x009e0041, 0x00a0009f, 0x00b700b6, 0x012700b8, 0x01290128,
    0x00ba00b9, 0x00a700a6, 0x00e1011d, 0x006d006c, 0x006f006e, 0x00710070, 0x00730072, 0x00750074,
    0x00770076, 0x00790078, 0x0057007a, 0x00550058, 0x00590056, 0x005b005a, 0x007c007b, 0x007e007d,
    0x0080007f, 0x00840081, 0x0066005c, 0x00690068, 0x006b006a, 0x005f005e, 0x00610060, 0x00630062,
    0x00650064, 0x00470046, 0x00490048, 0x004b004a, 0x004d004c, 0x00510050, 0x00530052, 0x00c40054,
    0x00e200c5, 0x010400ff, 0x01050109, 0x01070106, 0x010a00c1, 0x010b0067, 0x0100010c, 0x01020101,
    0x010e0103, 0x01110110, 0x01130112, 0x012400e3, 0x01260125, 0x004000e6, 0x002700e7, 0x00860085,
    0x00890087, 0x0038008a, 0x003a0039, 0x003c003b, 0x003e003d, 0x012b012a, 0x00e8012c, 0x012d00de,
    0x012f012e, 0x01310130, 0x002b002a, 0x002d002c, 0x002f002e, 0x00310030, 0x00330032, 0x00360034,
    0x00370035, 0x008b0042, 0x008d008c, 0x008f008e, 0x00910090, 0x00930092, 0x00950094, 0x00980096,
    0x009a0099, 0x009c009b, 0x003f0022, 0x002000e9, 0x00830021, 0x009d00e4, 0x00bb011c, 0x00ea00e5,
    0x00d800d7, 0x011f0135, 0x00c000eb, 0x00ec0045, 0x01370136, 0x00ee00ed, 0x00f000ef, 0x004e010d,
    0x00a8004f, 0x013800a9, 0x00f20139, 0x013b013a, 0x013d013c, 0x013f013e, 0x01410140, 0x01430142,
    0x00240144, 0x00260025, 0x011a0082, 0x00b0011b, 0x00bc00f8, 0x00d400cd, 0x00120011, 0x01470145,
    0x00d50148, 0x00da00d9, 0x0152000d, 0x01530146, 0x01550154, 0x00a20156, 0x00be00a3, 0x00230115,
    0x000a0149, 0x00d6014a, 0x01640163, 0x00f400f3, 0x00fc00fb, 0x016500fd, 0x00f50166, 0x00f700f6,
    0x01190134, 0x015e00c3, 0x0167015f,
}};

#pragma section sec_data_w10bb7c end
