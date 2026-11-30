//cpp
/* Minimap Yoshi cap icons. ov001 .data 0x020ab8e8..0x020ab938.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

OamAttr OAM::MM_YOSHI_ICON = {0x00f0, 0x81f0, 0xd18c, 0xffff};
OamAttr OAM::MM_YOSHI_L_CAP_ICON[] = {{0x00eb, 0x41f4, 0xb103, 0x0000},
                                      {0x80eb, 0x0004, 0xb105, 0x0000},
                                      {0x00f0, 0x81f0, 0xd18c, 0xffff}};
OamAttr OAM::MM_YOSHI_M_CAP_ICON[] = {{0x00ea, 0x41f4, 0xa100, 0x0000},
                                      {0x80ea, 0x0004, 0xa102, 0x0000},
                                      {0x00f0, 0x81f0, 0xd18c, 0xffff}};
OamAttr OAM::MM_YOSHI_W_CAP_ICON[] = {{0x00ea, 0x41f4, 0xc106, 0x0000},
                                      {0x80ea, 0x0004, 0xc108, 0x0000},
                                      {0x00f0, 0x81f0, 0xd18c, 0xffff}};
