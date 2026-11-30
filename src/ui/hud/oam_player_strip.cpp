//cpp
/* Player-select mark pointer table. ov001 .data 0x020abb18..0x020abb34.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

extern "C" {
extern OamAttr data_ov001_020abb10;
extern OamAttr data_ov001_020abb08;
extern OamAttr data_ov001_020abb00;
extern OamAttr data_ov001_020abaf8;
extern OamAttr data_ov001_020abaf0;
extern OamAttr data_ov001_020abae8;
extern OamAttr data_ov001_020abae0;
}
extern "C" {
OamAttr *data_ov001_020abb18[] = {&data_ov001_020abb10, &data_ov001_020abb08, &data_ov001_020abb00,
                                  &data_ov001_020abaf8, &data_ov001_020abaf0, &data_ov001_020abae8,
                                  &data_ov001_020abae0};
}
