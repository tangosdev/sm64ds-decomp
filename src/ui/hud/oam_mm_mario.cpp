//cpp
/* Minimap Mario cap icons. ov001 .data 0x020ab800..0x020ab850.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

OamAttr OAM::MM_MARIO_ICON = {0x00f0, 0x81f0, 0xa180, 0xffff};
OamAttr OAM::MM_MARIO_W_CAP_ICON[] = {{0x00f0, 0x41f4, 0xc149, 0x0000},
                                      {0x80f0, 0x0004, 0xc14b, 0x0000},
                                      {0x00f0, 0x81f0, 0xa180, 0xffff}};
OamAttr OAM::MM_MARIO_L_CAP_ICON[] = {{0x00f0, 0x41f4, 0xb109, 0x0000},
                                      {0x80f0, 0x0004, 0xb10b, 0x0000},
                                      {0x00f0, 0x81f0, 0xa180, 0xffff}};
OamAttr OAM::MM_MARIO_NO_CAP_ICON[] = {{0x00f0, 0x41f4, 0xa192, 0x0000},
                                       {0x80f0, 0x0004, 0xa194, 0x0000},
                                       {0x4000, 0x81f0, 0xa1c0, 0xffff}};
