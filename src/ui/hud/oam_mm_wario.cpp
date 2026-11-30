//cpp
/* Minimap Wario cap icons. ov001 .data 0x020ab8a0..0x020ab8e8.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

OamAttr OAM::MM_WARIO_ICON = {0x00f0, 0x81f0, 0xc188, 0xffff};
OamAttr OAM::MM_WARIO_NO_CAP_ICON[] = {{0x4000, 0x81f0, 0xc1c8, 0x0000},
                                       {0x40f0, 0x81f0, 0xc198, 0xffff}};
OamAttr OAM::MM_WARIO_L_CAP_ICON[] = {{0x00f0, 0x41f4, 0xb14f, 0x0000},
                                      {0x80f0, 0x0004, 0xb151, 0x0000},
                                      {0x00f0, 0x81f0, 0xc188, 0xffff}};
OamAttr OAM::MM_WARIO_M_CAP_ICON[] = {{0x00f0, 0x41f4, 0xa10f, 0x0000},
                                      {0x80f0, 0x0004, 0xa111, 0x0000},
                                      {0x00f0, 0x81f0, 0xc188, 0xffff}};
