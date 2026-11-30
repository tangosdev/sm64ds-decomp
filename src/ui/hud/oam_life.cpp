//cpp
/* Life-counter icon lists and the two star-select plate marks. ov001 .data 0x020ab938..0x020ab9c8.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

extern "C" {
extern OamAttr data_ov001_020ab988[];
extern OamAttr data_ov001_020ab9a8[];
extern OamAttr data_ov001_020ab968[];
}
extern "C" {
OamAttr data_ov001_020ab938 = {0x00f8, 0x41f8, 0x6000, 0xffff};
OamAttr data_ov001_020ab940 = {0x00f8, 0x41f8, 0x6002, 0xffff};
OamAttr data_ov001_020ab958[] = {{0x00f8, 0x41f0, 0xd072, 0x0000},
                                 {0x80f8, 0x0000, 0xd074, 0xffff}};
}
OamAttr *OAM::LIFE_ICONS[] = {data_ov001_020ab988, data_ov001_020ab9a8, data_ov001_020ab968,
                              data_ov001_020ab958};
extern "C" {
OamAttr data_ov001_020ab968[] = {{0x00f4, 0x41f0, 0xc06f, 0x0000},
                                 {0x80f4, 0x0000, 0xc071, 0x0000},
                                 {0x4004, 0x01f0, 0xc0af, 0x0000},
                                 {0x0004, 0x0000, 0xc0b1, 0xffff}};
OamAttr data_ov001_020ab988[] = {{0x00f4, 0x41f0, 0xa069, 0x0000},
                                 {0x80f4, 0x0000, 0xa06b, 0x0000},
                                 {0x4004, 0x01f0, 0xa0a9, 0x0000},
                                 {0x0004, 0x0000, 0xa0ab, 0xffff}};
OamAttr data_ov001_020ab9a8[] = {{0x00f4, 0x41f0, 0xb06c, 0x0000},
                                 {0x80f4, 0x0000, 0xb06e, 0x0000},
                                 {0x4004, 0x01f0, 0xb0ac, 0x0000},
                                 {0x0004, 0x0000, 0xb0ae, 0xffff}};
}
