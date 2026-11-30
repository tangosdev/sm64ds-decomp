//cpp
/* Coin and star counter sprites. ov001 .data 0x020abac0..0x020abae0.
 * Each list is one object. attr3 0xffff ends an OamAttr list. */
#include "OamAttr.h"
#include "OAM.h"

OamAttr OAM::POWER_STAR = {0x00f8, 0x41f8, 0x609e, 0xffff};
OamAttr OAM::SILVER_STAR = {0x00f8, 0x41f8, 0x609c, 0xffff};
OamAttr OAM::SMALL_STAR_EMPTY = {0x00f8, 0x41f8, 0x80dc, 0xffff};
OamAttr OAM::COIN = {0x0000, 0x41f8, 0x009a, 0xffff};
