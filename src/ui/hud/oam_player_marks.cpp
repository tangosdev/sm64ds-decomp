//cpp
/* Player-select mark sprites. ov001 .data 0x020abae0..0x020abb18.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

extern "C" {
OamAttr data_ov001_020abb08 = {0x00fc, 0x01fc, 0x0078, 0xffff};
OamAttr data_ov001_020abb00 = {0x00fc, 0x01fc, 0x0079, 0xffff};
OamAttr data_ov001_020abaf8 = {0x00fc, 0x01fc, 0x007a, 0xffff};
OamAttr data_ov001_020abaf0 = {0x00fc, 0x01fc, 0x007b, 0xffff};
OamAttr data_ov001_020abae8 = {0x00fc, 0x01fc, 0x007c, 0xffff};
OamAttr data_ov001_020abae0 = {0x00fc, 0x01fc, 0x007d, 0xffff};
OamAttr data_ov001_020abb10 = {0x00fc, 0x01fc, 0x0077, 0xffff};
}
