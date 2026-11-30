//cpp
/* Minimap Luigi cap icons. ov001 .data 0x020ab850..0x020ab8a0.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

OamAttr OAM::MM_LUIGI_ICON = {0x00f0, 0x81f0, 0xb184, 0xffff};
OamAttr OAM::MM_LUIGI_W_CAP_ICON[] = {{0x00f0, 0x41f4, 0xc14c, 0x0000},
                                      {0x80f0, 0x0004, 0xc14e, 0x0000},
                                      {0x00f0, 0x81f0, 0xb184, 0xffff}};
OamAttr OAM::MM_LUIGI_M_CAP_ICON[] = {{0x00f0, 0x41f4, 0xa10c, 0x0000},
                                      {0x80f0, 0x0004, 0xa10e, 0x0000},
                                      {0x00f0, 0x81f0, 0xb184, 0xffff}};
OamAttr OAM::MM_LUIGI_NO_CAP_ICON[] = {{0x4000, 0x81f0, 0xb1c4, 0x0000},
                                       {0x00f0, 0x41f4, 0xb195, 0x0000},
                                       {0x80f0, 0x0004, 0xb197, 0xffff}};
