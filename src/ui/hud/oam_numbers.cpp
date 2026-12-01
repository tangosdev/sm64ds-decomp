//cpp
/* HUD digit sprites and OAM::NUMBERS. ov001 .data 0x020ab9c8..0x020abac0.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

extern "C" {
OamAttr data_ov001_020aba68 = {0x8000, 0x0000, 0x10c0, 0xffff};
OamAttr data_ov001_020aba60 = {0x8000, 0x0000, 0x10c1, 0xffff};
OamAttr data_ov001_020aba58 = {0x8000, 0x0000, 0x10c2, 0xffff};
OamAttr data_ov001_020aba50 = {0x8000, 0x0000, 0x10c3, 0xffff};
OamAttr data_ov001_020aba48 = {0x8000, 0x0000, 0x10c4, 0xffff};
OamAttr data_ov001_020aba40 = {0x8000, 0x0000, 0x10c5, 0xffff};
OamAttr data_ov001_020aba38 = {0x8000, 0x0000, 0x10c6, 0xffff};
OamAttr data_ov001_020aba30 = {0x8000, 0x0000, 0x10c7, 0xffff};
OamAttr data_ov001_020aba28 = {0x8000, 0x0000, 0x10c8, 0xffff};
OamAttr data_ov001_020aba20 = {0x8000, 0x0000, 0x14c9, 0xffff};
OamAttr data_ov001_020aba18 = {0x8000, 0x0000, 0x80c0, 0xffff};
OamAttr data_ov001_020aba10 = {0x8000, 0x0000, 0x80c1, 0xffff};
OamAttr data_ov001_020aba08 = {0x8000, 0x0000, 0x80c2, 0xffff};
OamAttr data_ov001_020aba00 = {0x8000, 0x0000, 0x80c3, 0xffff};
OamAttr data_ov001_020ab9f8 = {0x8000, 0x0000, 0x80c4, 0xffff};
OamAttr data_ov001_020ab9f0 = {0x8000, 0x0000, 0x80c5, 0xffff};
OamAttr data_ov001_020ab9e8 = {0x8000, 0x0000, 0x80c6, 0xffff};
OamAttr data_ov001_020ab9e0 = {0x8000, 0x0000, 0x80c7, 0xffff};
OamAttr data_ov001_020ab9d8 = {0x8000, 0x0000, 0x80c8, 0xffff};
OamAttr data_ov001_020ab9d0 = {0x8000, 0x0000, 0x84c9, 0xffff};
}
OamAttr OAM::TIMES = {0x00f8, 0x41f8, 0x10de, 0xffff};
OamAttr *OAM::NUMBERS[] = {
    &data_ov001_020aba68, &data_ov001_020aba60, &data_ov001_020aba58, &data_ov001_020aba50,
    &data_ov001_020aba48, &data_ov001_020aba40, &data_ov001_020aba38, &data_ov001_020aba30,
    &data_ov001_020aba28, &data_ov001_020aba20, &data_ov001_020aba18, &data_ov001_020aba10,
    &data_ov001_020aba08, &data_ov001_020aba00, &data_ov001_020ab9f8, &data_ov001_020ab9f0,
    &data_ov001_020ab9e8, &data_ov001_020ab9e0, &data_ov001_020ab9d8, &data_ov001_020ab9d0};
