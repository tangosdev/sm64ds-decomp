//cpp
/* dScMgSnowball_c -- the snowball-rolling minigame scene: 43 functions
 * (.text 0x0212568c..0x0212a554), the destructor, eight virtual overrides, the
 * constructor and the helpers they call, including the per-element helpers for
 * the 0x32-element array at this+0xbe94, and last the factory
 * dScMgSnowball_c_classInit (0x0212a520).
 * The constructor (0x021295ac) and the 18 functions after it were separate
 * one-function files (the constructor through Bit_InitAll).
 *
 * _ZTS15dScMgSnowball_c 0x0213ffdc. _ZTI15dScMgSnowball_c 0x0213ffd0.
 * _ZTV15dScMgSnowball_c 0x0214000c. The destructor is the key function:
 * D1 at 0x0212568c, D0 at 0x0212573c.
 *
 * Functions run in ROM order under `#pragma defer_codegen off`; removing it
 * breaks five functions and the section order. The two bracketed optimizer
 * pragmas are needed too, and so is the include order (see below).
 *
 * The helpers whose first parameter was the scene are now members of
 * dScMgSnowball_c, including the 17 per-element helpers dispatched through
 * the PMF tables sSnowballBitStateTable/38/50/70 (8-byte {function, 0}
 * records). __sinit_d_s_mg_snowball.cpp copies them. GetBG2CharPtr and
 * GetBG3ScrPtr stay spelled.
 */

// leftovers:
// - Measured residue, each with a note at the site: DrawCourseColumn's
//   SNOW_OFF row arithmetic, and the
//   opt_common_subs / opt_strength_reduction brackets. Neither pragma can be
//   stated once for the file (#821 r43): opt_common_subs off from the top
//   un-matches 18 functions, opt_strength_reduction off from the top 8.
/* Runtime asset handles resolved through the overlay 0 file table. */
enum dScMgSnowball_c_AssetId {
    ASSET_D_2D_MG_BG_YUKA_NSC_BIN = 0x00ac,
    ASSET_D_2D_MG_BG_YUKIDAMA_NCG_BIN = 0x00ad
};

#pragma defer_codegen off

#include "common.h"
#include "dScMgSnowball_c.h"
#include "nitro/hw/registers.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "SpawnInfo.h"
#include "types.h"
#include "nitro/os/cache.h"
#include "nitro/gx/gx_load.h"
#include "cstd.h"
#include "decl_common.h"
#include "math/Quaternion.h"
#include "LevelRng.h"
#include "Sound.h"
#include "dScMgBase_c.h"
#include "Particle__System.h"
#include "ParticleIds.h"
#include "PlayerInput.h"
#include "nitro/fx/fx.h"
#include "math/Approach.h"
#include "OamAttr.h"
#include "Vector2.h"
#include "nitro/gx/g3x.h"
#include "nitro/fx/fx_cp.h"
#include "nitro/gx/g3imm_light.h"
#include "nitro/fx/fx_trig.h"
#include "math/CalcLib.h"
#include "nitro/mi/memory.h"
#include "math/MtxStack.h"

extern OamAttr data_ov006_02138da4[28];
extern OamAttr data_ov006_02138e84[28];
extern OamAttr data_ov006_02138f64[28];
extern OamAttr data_ov006_02139044[28];
extern OamAttr data_ov006_02139124[28];
extern OamAttr data_ov006_02139204[28];
extern OamAttr data_ov006_021392e4[28];
extern OamAttr data_ov006_021393c4[28];
extern OamAttr data_ov006_021394a4[30];
extern OamAttr data_ov006_02139594[30];
extern OamAttr data_ov006_02139684[30];
extern OamAttr data_ov006_02139774[30];
extern OamAttr data_ov006_02139864[30];
extern OamAttr data_ov006_02139954[30];
extern OamAttr data_ov006_02139a44[30];
extern OamAttr data_ov006_02139b34[30];
OamAttr *sSnowballBreakableAnimSprites[] = {
    data_ov006_021392e4, data_ov006_02138e84, data_ov006_02138f64, data_ov006_02139204,
    data_ov006_02139044, data_ov006_02139124, data_ov006_02138da4, data_ov006_021393c4,
    data_ov006_02139864, data_ov006_02139954, data_ov006_021394a4, data_ov006_02139594,
    data_ov006_02139774, data_ov006_02139a44, data_ov006_02139684, data_ov006_02139b34,
};
OamAttr data_ov006_02138da4[28] = {
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00e2, 0x5008, 0x6410, 0x0000}, {0x80e2, 0x1000, 0x6412, 0x0000},
    {0x40f2, 0x1008, 0x6450, 0x0000}, {0x00f2, 0x1000, 0x6452, 0x0000},
    {0x00fa, 0x5008, 0x6c70, 0x0000}, {0x80fa, 0x1000, 0x6c72, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64dc, 0x0000}, {0x80e2, 0x900b, 0x64dc, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02138e84[28] = {
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00e2, 0x5008, 0x6410, 0x0000}, {0x80e2, 0x1000, 0x6412, 0x0000},
    {0x40f2, 0x1008, 0x6450, 0x0000}, {0x00f2, 0x1000, 0x6452, 0x0000},
    {0x00fa, 0x5008, 0x6c70, 0x0000}, {0x80fa, 0x1000, 0x6c72, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64d2, 0x0000}, {0x80e2, 0x900b, 0x64d2, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02138f64[28] = {
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00e2, 0x5008, 0x6410, 0x0000}, {0x80e2, 0x1000, 0x6412, 0x0000},
    {0x40f2, 0x1008, 0x6450, 0x0000}, {0x00f2, 0x1000, 0x6452, 0x0000},
    {0x00fa, 0x5008, 0x6c70, 0x0000}, {0x80fa, 0x1000, 0x6c72, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64d4, 0x0000}, {0x80e2, 0x900b, 0x64d4, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139044[28] = {
    {0x40d3, 0x81ef, 0x6413, 0x0000}, {0x40e3, 0x41ef, 0x6453, 0x0000},
    {0x00e1, 0x5008, 0x6410, 0x0000}, {0x80e1, 0x1000, 0x6412, 0x0000},
    {0x40f1, 0x1008, 0x6450, 0x0000}, {0x00f1, 0x1000, 0x6452, 0x0000},
    {0x00f9, 0x5008, 0x6c70, 0x0000}, {0x80f9, 0x1000, 0x6c72, 0x0000},
    {0x00e1, 0x41e8, 0x6410, 0x0000}, {0x80e1, 0x01f8, 0x6412, 0x0000},
    {0x40f1, 0x01e8, 0x6450, 0x0000}, {0x00f1, 0x01f8, 0x6452, 0x0000},
    {0x00f9, 0x41e8, 0x6c70, 0x0000}, {0x80f9, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c79, 0x0000}, {0x8004, 0x01fa, 0x6c7b, 0x0000},
    {0x0004, 0x5006, 0x6c79, 0x0000}, {0x8004, 0x11fe, 0x6c7b, 0x0000},
    {0x80e1, 0x81e5, 0x64d8, 0x0000}, {0x80e1, 0x900b, 0x64d8, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139124[28] = {
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00e2, 0x5008, 0x6410, 0x0000}, {0x80e2, 0x1000, 0x6412, 0x0000},
    {0x40f2, 0x1008, 0x6450, 0x0000}, {0x00f2, 0x1000, 0x6452, 0x0000},
    {0x00fa, 0x5008, 0x6c70, 0x0000}, {0x80fa, 0x1000, 0x6c72, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64da, 0x0000}, {0x80e2, 0x900b, 0x64da, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139204[28] = {
    {0x40d3, 0x81ef, 0x6413, 0x0000}, {0x40e3, 0x41ef, 0x6453, 0x0000},
    {0x00e1, 0x5008, 0x6410, 0x0000}, {0x80e1, 0x1000, 0x6412, 0x0000},
    {0x40f1, 0x1008, 0x6450, 0x0000}, {0x00f1, 0x1000, 0x6452, 0x0000},
    {0x00f9, 0x5008, 0x6c70, 0x0000}, {0x80f9, 0x1000, 0x6c72, 0x0000},
    {0x00e1, 0x41e8, 0x6410, 0x0000}, {0x80e1, 0x01f8, 0x6412, 0x0000},
    {0x40f1, 0x01e8, 0x6450, 0x0000}, {0x00f1, 0x01f8, 0x6452, 0x0000},
    {0x00f9, 0x41e8, 0x6c70, 0x0000}, {0x80f9, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c79, 0x0000}, {0x8004, 0x01fa, 0x6c7b, 0x0000},
    {0x0004, 0x5006, 0x6c79, 0x0000}, {0x8004, 0x11fe, 0x6c7b, 0x0000},
    {0x80e1, 0x81e5, 0x64d6, 0x0000}, {0x80e1, 0x900b, 0x64d6, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_021392e4[28] = {
    {0x40d5, 0x81ef, 0x6413, 0x0000}, {0x40e5, 0x41ef, 0x6453, 0x0000},
    {0x00e3, 0x41e8, 0x6410, 0x0000}, {0x00e3, 0x5008, 0x6410, 0x0000},
    {0x80e3, 0x1000, 0x6412, 0x0000}, {0x40f3, 0x1008, 0x6450, 0x0000},
    {0x00f3, 0x1000, 0x6452, 0x0000}, {0x00fb, 0x5008, 0x6c70, 0x0000},
    {0x80fb, 0x1000, 0x6c72, 0x0000}, {0x80e3, 0x01f8, 0x6412, 0x0000},
    {0x40f3, 0x01e8, 0x6450, 0x0000}, {0x00f3, 0x01f8, 0x6452, 0x0000},
    {0x00fb, 0x41e8, 0x6c70, 0x0000}, {0x80fb, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c73, 0x0000}, {0x8004, 0x01fa, 0x6c75, 0x0000},
    {0x0004, 0x5006, 0x6c73, 0x0000}, {0x8004, 0x11fe, 0x6c75, 0x0000},
    {0x80e3, 0x81e5, 0x64d0, 0x0000}, {0x80e3, 0x900b, 0x64d0, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_021393c4[28] = {
    {0x40d5, 0x81ef, 0x6413, 0x0000}, {0x40e5, 0x41ef, 0x6453, 0x0000},
    {0x00e3, 0x5008, 0x6410, 0x0000}, {0x80e3, 0x1000, 0x6412, 0x0000},
    {0x40f3, 0x1008, 0x6450, 0x0000}, {0x00f3, 0x1000, 0x6452, 0x0000},
    {0x00fb, 0x5008, 0x6c70, 0x0000}, {0x80fb, 0x1000, 0x6c72, 0x0000},
    {0x00e3, 0x41e8, 0x6410, 0x0000}, {0x80e3, 0x01f8, 0x6412, 0x0000},
    {0x40f3, 0x01e8, 0x6450, 0x0000}, {0x00f3, 0x01f8, 0x6452, 0x0000},
    {0x00fb, 0x41e8, 0x6c70, 0x0000}, {0x80fb, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c73, 0x0000}, {0x8004, 0x01fa, 0x6c75, 0x0000},
    {0x0004, 0x5006, 0x6c73, 0x0000}, {0x8004, 0x11fe, 0x6c75, 0x0000},
    {0x80e3, 0x81e5, 0x64de, 0x0000}, {0x80e3, 0x900b, 0x64de, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_021394a4[30] = {
    {0x00dd, 0x0005, 0x6417, 0x0000}, {0x00dd, 0x01f2, 0x6437, 0x0000},
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00fa, 0x5008, 0x6c70, 0x0000}, {0x80fa, 0x1000, 0x6c72, 0x0000},
    {0x00e2, 0x5008, 0x6410, 0x0000}, {0x80e2, 0x1000, 0x6412, 0x0000},
    {0x40f2, 0x1008, 0x6450, 0x0000}, {0x00f2, 0x1000, 0x6452, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64d4, 0x0000}, {0x80e2, 0x900b, 0x64d4, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139594[30] = {
    {0x00dc, 0x0005, 0x6417, 0x0000}, {0x00dc, 0x01f2, 0x6437, 0x0000},
    {0x40d3, 0x81ef, 0x6413, 0x0000}, {0x40e3, 0x41ef, 0x6453, 0x0000},
    {0x00e1, 0x5008, 0x6410, 0x0000}, {0x80e1, 0x1000, 0x6412, 0x0000},
    {0x40f1, 0x1008, 0x6450, 0x0000}, {0x00f1, 0x1000, 0x6452, 0x0000},
    {0x00f9, 0x5008, 0x6c70, 0x0000}, {0x80f9, 0x1000, 0x6c72, 0x0000},
    {0x00e1, 0x41e8, 0x6410, 0x0000}, {0x80e1, 0x01f8, 0x6412, 0x0000},
    {0x40f1, 0x01e8, 0x6450, 0x0000}, {0x00f1, 0x01f8, 0x6452, 0x0000},
    {0x00f9, 0x41e8, 0x6c70, 0x0000}, {0x80f9, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c79, 0x0000}, {0x8004, 0x01fa, 0x6c7b, 0x0000},
    {0x0004, 0x5006, 0x6c79, 0x0000}, {0x8004, 0x11fe, 0x6c7b, 0x0000},
    {0x80e1, 0x81e5, 0x64d6, 0x0000}, {0x80e1, 0x900b, 0x64d6, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139684[30] = {
    {0x00dd, 0x0005, 0x6417, 0x0000}, {0x00dd, 0x01f2, 0x6437, 0x0000},
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x00e2, 0x5008, 0x6410, 0x0000},
    {0x80e2, 0x1000, 0x6412, 0x0000}, {0x40f2, 0x1008, 0x6450, 0x0000},
    {0x00f2, 0x1000, 0x6452, 0x0000}, {0x00fa, 0x5008, 0x6c70, 0x0000},
    {0x80fa, 0x1000, 0x6c72, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64dc, 0x0000}, {0x80e2, 0x900b, 0x64dc, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139774[30] = {
    {0x00dc, 0x0005, 0x6417, 0x0000}, {0x00dc, 0x01f2, 0x6437, 0x0000},
    {0x40d3, 0x81ef, 0x6413, 0x0000}, {0x40e3, 0x41ef, 0x6453, 0x0000},
    {0x00e1, 0x5008, 0x6410, 0x0000}, {0x80e1, 0x1000, 0x6412, 0x0000},
    {0x40f1, 0x1008, 0x6450, 0x0000}, {0x00f1, 0x1000, 0x6452, 0x0000},
    {0x00f9, 0x5008, 0x6c70, 0x0000}, {0x80f9, 0x1000, 0x6c72, 0x0000},
    {0x00e1, 0x41e8, 0x6410, 0x0000}, {0x80e1, 0x01f8, 0x6412, 0x0000},
    {0x40f1, 0x01e8, 0x6450, 0x0000}, {0x00f1, 0x01f8, 0x6452, 0x0000},
    {0x00f9, 0x41e8, 0x6c70, 0x0000}, {0x80f9, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c79, 0x0000}, {0x8004, 0x01fa, 0x6c7b, 0x0000},
    {0x0004, 0x5006, 0x6c79, 0x0000}, {0x8004, 0x11fe, 0x6c7b, 0x0000},
    {0x80e1, 0x81e5, 0x64d8, 0x0000}, {0x80e1, 0x900b, 0x64d8, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139864[30] = {
    {0x00de, 0x0005, 0x6417, 0x0000}, {0x00de, 0x01f2, 0x6437, 0x0000},
    {0x40d5, 0x81ef, 0x6413, 0x0000}, {0x40e5, 0x41ef, 0x6453, 0x0000},
    {0x00fb, 0x5008, 0x6c70, 0x0000}, {0x80fb, 0x1000, 0x6c72, 0x0000},
    {0x00e3, 0x5008, 0x6410, 0x0000}, {0x80e3, 0x1000, 0x6412, 0x0000},
    {0x40f3, 0x1008, 0x6450, 0x0000}, {0x00f3, 0x1000, 0x6452, 0x0000},
    {0x00e3, 0x41e8, 0x6410, 0x0000}, {0x80e3, 0x01f8, 0x6412, 0x0000},
    {0x40f3, 0x01e8, 0x6450, 0x0000}, {0x00f3, 0x01f8, 0x6452, 0x0000},
    {0x00fb, 0x41e8, 0x6c70, 0x0000}, {0x80fb, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c73, 0x0000}, {0x8004, 0x01fa, 0x6c75, 0x0000},
    {0x0004, 0x5006, 0x6c73, 0x0000}, {0x8004, 0x11fe, 0x6c75, 0x0000},
    {0x80e3, 0x81e5, 0x64d0, 0x0000}, {0x80e3, 0x900b, 0x64d0, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139954[30] = {
    {0x00dd, 0x0005, 0x6417, 0x0000}, {0x00dd, 0x01f2, 0x6437, 0x0000},
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00e2, 0x5008, 0x6410, 0x0000}, {0x80e2, 0x1000, 0x6412, 0x0000},
    {0x40f2, 0x1008, 0x6450, 0x0000}, {0x00f2, 0x1000, 0x6452, 0x0000},
    {0x00fa, 0x5008, 0x6c70, 0x0000}, {0x80fa, 0x1000, 0x6c72, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64d2, 0x0000}, {0x80e2, 0x900b, 0x64d2, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139a44[30] = {
    {0x00dd, 0x0005, 0x6417, 0x0000}, {0x00dd, 0x01f2, 0x6437, 0x0000},
    {0x40d4, 0x81ef, 0x6413, 0x0000}, {0x40e4, 0x41ef, 0x6453, 0x0000},
    {0x00e2, 0x5008, 0x6410, 0x0000}, {0x80e2, 0x1000, 0x6412, 0x0000},
    {0x40f2, 0x1008, 0x6450, 0x0000}, {0x00f2, 0x1000, 0x6452, 0x0000},
    {0x00fa, 0x5008, 0x6c70, 0x0000}, {0x80fa, 0x1000, 0x6c72, 0x0000},
    {0x00e2, 0x41e8, 0x6410, 0x0000}, {0x80e2, 0x01f8, 0x6412, 0x0000},
    {0x40f2, 0x01e8, 0x6450, 0x0000}, {0x00f2, 0x01f8, 0x6452, 0x0000},
    {0x00fa, 0x41e8, 0x6c70, 0x0000}, {0x80fa, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c76, 0x0000}, {0x8004, 0x01fa, 0x6c78, 0x0000},
    {0x0004, 0x5006, 0x6c76, 0x0000}, {0x8004, 0x11fe, 0x6c78, 0x0000},
    {0x80e2, 0x81e5, 0x64da, 0x0000}, {0x80e2, 0x900b, 0x64da, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};
OamAttr data_ov006_02139b34[30] = {
    {0x00de, 0x0005, 0x6417, 0x0000}, {0x00de, 0x01f2, 0x6437, 0x0000},
    {0x40d5, 0x81ef, 0x6413, 0x0000}, {0x40e5, 0x41ef, 0x6453, 0x0000},
    {0x00e3, 0x5008, 0x6410, 0x0000}, {0x80e3, 0x1000, 0x6412, 0x0000},
    {0x40f3, 0x1008, 0x6450, 0x0000}, {0x00f3, 0x1000, 0x6452, 0x0000},
    {0x00fb, 0x5008, 0x6c70, 0x0000}, {0x80fb, 0x1000, 0x6c72, 0x0000},
    {0x00e3, 0x41e8, 0x6410, 0x0000}, {0x80e3, 0x01f8, 0x6412, 0x0000},
    {0x40f3, 0x01e8, 0x6450, 0x0000}, {0x00f3, 0x01f8, 0x6452, 0x0000},
    {0x00fb, 0x41e8, 0x6c70, 0x0000}, {0x80fb, 0x01f8, 0x6c72, 0x0000},
    {0x0004, 0x41ea, 0x6c73, 0x0000}, {0x8004, 0x01fa, 0x6c75, 0x0000},
    {0x0004, 0x5006, 0x6c73, 0x0000}, {0x8004, 0x11fe, 0x6c75, 0x0000},
    {0x80e3, 0x81e5, 0x64de, 0x0000}, {0x80e3, 0x900b, 0x64de, 0x0000},
    {0x4001, 0x01e8, 0x1cb0, 0x0000}, {0x0001, 0x01f8, 0x1cb2, 0x0000},
    {0x4001, 0x1008, 0x1cb0, 0x0000}, {0x0001, 0x1000, 0x1cb2, 0x0000},
    {0x4009, 0x21e8, 0x1cb0, 0x0000}, {0x0009, 0x21f8, 0x1cb2, 0x0000},
    {0x4009, 0x3008, 0x1cb0, 0x0000}, {0x0009, 0x3000, 0x1cb2, 0xffff},
};

/* Declarations the recovered sources need that no project header supplies.
 * Each one was checked against include/*.h first; these are the residue. */

/* Byte offset of a dScMgSnowball_c member, for the sites that must keep
   `pointer + constant` arithmetic because every member spelling moved bytes. */
#define SNOW_OFF(m) ((int)&((dScMgSnowball_c *)0)->m)

extern "C" {
extern void RenderOamBothScreens(void *a, int b, int c, int d, int e, Matrix2x2 *f);
extern OamAttr *sSnowballBitSprites[];
extern void Sound_PlayBank2AtScreenX(int a, int b);
extern union Matrix4x3 gScratchMtx;
extern const unsigned char data_ov006_0212f3ac[4] = {1, 2, 0, 0};
extern const unsigned char data_ov006_0212f3b0[4] = {1, 2, 0, 0};
extern const int data_ov006_0212f3b4[2] = {1, 2};
extern const u16 sSnowballCourseTiles[33][4] = {
    {0xf200, 0xf200, 0xf200, 0xf200}, {0xf3c0, 0xf3c1, 0xf3e0, 0xf3e1},
    {0xf3c3, 0xf3c4, 0xf3e3, 0xf3e4}, {0xf363, 0xf364, 0xf383, 0xf384},
    {0xf366, 0xf367, 0xf386, 0xf387}, {0xf303, 0xf304, 0xf323, 0xf324},
    {0xf306, 0xf307, 0xf326, 0xf327}, {0xf3cc, 0xf3cd, 0xf3ec, 0xf3ed},
    {0xf369, 0xf36a, 0xf389, 0xf38a}, {0xf36c, 0xf36d, 0xf38c, 0xf38d},
    {0xf309, 0xf30a, 0xf329, 0xf32a}, {0xf30c, 0xf30d, 0xf32c, 0xf32d},
    {0xf3c6, 0xf3c7, 0xf3e6, 0xf3e7}, {0xf38e, 0xf38f, 0xf3ae, 0xf3af},
    {0xf30f, 0xf310, 0xf32f, 0xf330}, {0xf312, 0xf313, 0xf332, 0xf333},
    {0xf3d2, 0xf3d3, 0xf3f2, 0xf3f3}, {0xf3d5, 0xf3d6, 0xf3f5, 0xf3f6},
    {0xf375, 0xf376, 0xf395, 0xf396}, {0xf378, 0xf379, 0xf398, 0xf399},
    {0xf315, 0xf316, 0xf335, 0xf336}, {0xf318, 0xf319, 0xf338, 0xf339},
    {0xf3de, 0xf3df, 0xf3fe, 0xf3ff}, {0xf37b, 0xf37c, 0xf39b, 0xf39c},
    {0xf37e, 0xf37f, 0xf39e, 0xf39f}, {0xf31b, 0xf31c, 0xf33b, 0xf33c},
    {0xf31e, 0xf31f, 0xf33e, 0xf33f}, {0xf3d5, 0xf38f, 0xf3f5, 0xf3af},
    {0xf38e, 0xf3df, 0xf3ae, 0xf3ff}, {0xf240, 0xf241, 0xf260, 0xf261},
    {0xf243, 0xf244, 0xf263, 0xf264}, {0xf2a0, 0xf2a1, 0xf2c0, 0xf2c1},
    {0xf2a3, 0xf2a4, 0xf2c3, 0xf2c4},
};

/* A random integer in [0, n): the generator's top 15 bits, scaled. */
static inline u32 MgRandom(u32 n) {
    return (((u32)RandomIntInternal(&gMinigameRng.value) >> 16) & 0x7fff) * n >> 15;
}
extern void DrawOamSprite(OamAttr *attr, int x, int y, struct Matrix2x2 *mtx);
extern void Mg_SetTopScreenYOffset(int);
extern void SetBg2Offset(int, int);
extern void SetBg3Offset(int, int);
extern void SetSubBg2Offset(int, int);
extern void SetSubBg3Offset(int, int);
extern Quaternion gIdentityQuaternion; /* identity */
void Mg_RenderSpriteBoth(OamAttr *a0, int a1, int a2, int a3, int a4);
void Mg_DrawNumberRotated(int a1, int a2, int a3, int a4, int a5, int a6, u16 a7);
s32 GetGameLanguage(void);
void FreeGfxSlotsById(int arg);
extern void Ov004_Deallocate(void *p);
u32 LoadCompressedFileAt(int fileID, void *target);
void *Ov004_LoadFileByPath(void *p);
void DecompressLZ16(void *src, void *dst);
extern int gFrameStep;
extern u8 gMainScreenLayers;
extern u8 gSubScreenLayers;
/* Where two recovered declarations disagreed, the more precise one is
  * kept. */
}

/* Empty: every call in the ROM's body is compiler-generated. The members go
   in reverse declaration order -- __cxa_vec_cleanup on mSprays (with
   SnowSpray's destructor), mObstaclePos and mBreakablePos (with Vector2's,
   Vector2::~Vector2), then ~dExtSimpleModel_c on mModel -- and the rest
   is the inlined dScMgSingle3DBase_c destructor. */
dScMgSnowball_c::~dScMgSnowball_c() {}

/* The deleting destructor (D0) has no source of its own: the compiler emits
   it from the definition above. */

/* SnowSpray's empty inline destructor (dScMgSnowball_c.h), emitted here. */

void dScMgSnowball_c::SnowSpray_DrawAll() {
    int i;
    for (i = 0; i < 32; i++) {
        if (mSprays[i].active != 0) {
            RenderOamBothScreens(sSnowballBitSprites[mSprays[i].sprite], mSprays[i].pos.x >> 12,
                                 ((mSprays[i].pos.y - mSprays[i].pos.z - mScroll.y) >> 12) - 0x110,
                                 -1, 0, 0);
        }
    }
}

void dScMgSnowball_c::SnowSpray_UpdateAll() {
    int i;
    for (i = 0; i < 32; i++) {
        if (mSprays[i].active) {
            if (mSprays[i].life > 0) {
                mSprays[i].life--;
                if (mSprays[i].life <= 0) {
                    mSprays[i].active = 0;
                    return;
                }
            }
            mSprays[i].vel.z -= 0x200;
            VEC_Add(&mSprays[i].pos, &mSprays[i].vel, &mSprays[i].pos);
            if (mSprays[i].vel.z < 0 && mSprays[i].pos.z < 0) {
                mSprays[i].active = 0;
                return;
            }
        }
    }
}

void dScMgSnowball_c::SnowSpray_ClearAll() {
    int i;
    for (i = 0; i < 32; i++) {
        mSprays[i].pos.x = 0;
        mSprays[i].pos.y = 0;
        mSprays[i].pos.z = 0;
        mSprays[i].vel.x = 0;
        mSprays[i].vel.y = 0;
        mSprays[i].vel.z = 0;
        mSprays[i].life = 0;
        mSprays[i].active = 0;
        mSprays[i].sprite = 0;
    }
}

int dScMgSnowball_c::IsInWater(int *point) {
    int x = point[0];
    int y;
    int pixelX;
    int pixelY;
    int lane;
    int courseRow;
    unsigned int tile;
    int diagonalSum;
    int diagonalDifference;

    if (x < 0) {
        return 1;
    }
    if (x >= 0x100000) {
        return 1;
    }

    y = point[1];
    if (y < 0) {
        return 0;
    }
    if (y >= (mScrollLimit << 16)) {
        return 0;
    }
    if (y >= (mScroll.y + 0x1d0000)) {
        return 0;
    }

    pixelX = x >> 12;
    pixelY = y >> 12;
    lane = pixelX / 16;
    courseRow = pixelY / 16;
    tile = mTileMap[lane][courseRow];
    diagonalSum = (pixelX & 0xf) + (pixelY & 0xf);
    diagonalDifference = (pixelX & 0xf) - (pixelY & 0xf);

    switch (tile) {
    case 0:
    case 0xd:
        return 0;
    case 0x10:
        return 1;
    case 0x11:
    case 0x1b:
        return (pixelX & 8) == 0;
    case 0x12:
        return diagonalSum < 0x18;
    case 0x13:
        return diagonalSum < 8;
    case 0x14:
        return diagonalDifference < 8;
    case 0x15:
        return diagonalDifference < -8;
    case 0x16:
    case 0x1c:
        return (pixelX & 8) != 0;
    case 0x17:
        return diagonalDifference >= 8;
    case 0x18:
        return diagonalDifference >= -8;
    case 0x19:
        return diagonalSum >= 0x18;
    case 0x1a:
        return diagonalSum >= 8;
    case 0xc:
        return 0;
    default:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xe:
    case 0xf:
        return 0;
    }
}

int dScMgSnowball_c::HitsBreakable(int *point) {
    int i;
    for (i = 0; i < 128; i++) {
        if (mBreakableActive[i] == 1) {
            int dx, dy;
            if (point[0] >= mBreakablePos[i].x + 0x10000)
                continue;
            if (point[0] < mBreakablePos[i].x - 0x10000)
                continue;
            if (point[1] >= mBreakablePos[i].y + 0x8000)
                continue;
            if (point[1] < mBreakablePos[i].y - 0x8000)
                continue;
            dy = mBreakablePos[i].y - point[1];
            dx = mBreakablePos[i].x - point[0];
            if (FX_MUL(dx, dx) + FX_MUL(dy, dy) / 4 > 0x100000)
                continue;
            mBreakableHit[i] = 1;
            if (mBreakableKind[i] == 1) {
                mSoundPending = 1;
                mHitSound.x = mBreakablePos[i].x;
                mHitSound.y = mBreakablePos[i].y;
            }
            return 1;
        }
    }
    return 0;
}

// kept: the ROM recomputes x >> 12 and courseY >> 12 after the tile lookup; with
// CSE on they are reused and the function is 0x288. A tile-lookup inline helper,
// u16/unsigned casts or % 16 on the locals, and reading point[0] directly do not
// break the reuse. Re-measured (#821, 2026-11-16): a ternary tile-row pick 0x264,
// the two lookup branches swapped 0x288, x / 0x10000 0x1e0, the else branch
// re-reading point[] 0x288. Re-measured (#821 r43), all 0x288: x and courseY
// shifted in place after the lookup (`x >>= 12`), the lookup reading point[0],
// x re-read from point[0] after the lookup, and x/courseY declared long.
/* Kept (#821 r79): localX/localY taken before the tile lookup, the bit-8 tests on localX, and a
   column pointer for the lookup are 0x230, 0x288 (not identical) and 0x270 against 0x28c. */
#pragma opt_common_subs off
int dScMgSnowball_c::HitsWall(int *point) {
    int courseY = point[1];
    int x;
    unsigned short tile;
    int diagonalSum, diagonalDifference, localX, localY;

    if (courseY < -0x20000)
        return 1;
    if (courseY >= mScrollLimit << 16)
        return 1;
    if (courseY >= mScroll.y + 0x1d0000)
        return 1;
    x = point[0];
    if (x < 0)
        return 1;
    if (x >= 0x100000)
        return 1;
    if (courseY < 0)
        tile = mTileMap[(x >> 12) / 16][0];
    else
        tile = mTileMap[(x >> 12) / 16][(courseY >> 12) / 16];
    localY = (courseY >> 12) & 0xf;
    localX = (x >> 12) & 0xf;
    diagonalSum = localX + localY;
    diagonalDifference = localX - localY;
    switch (tile) {
    case 0:
    case 13:
        return 0;
    case 1:
        return 1;
    case 2:
    case 14:
        return ((x >> 12) & 8) == 0;
    case 3:
        return diagonalSum < 0x18;
    case 4:
        return diagonalSum < 8;
    case 5:
        return diagonalDifference < 8;
    case 6:
        return diagonalDifference < -8;
    case 7:
    case 15:
        return ((x >> 12) & 8) != 0;
    case 8:
        return diagonalDifference >= 8;
    case 9:
        return diagonalDifference >= -8;
    case 10:
        return diagonalSum >= 0x18;
    case 11:
        return diagonalSum >= 8;
    case 12:
        return 0;
    default:
        return 0;
    }
}
#pragma opt_common_subs on

/* The collision ring.
 * Once a tick the snowball fires 32 probes around itself, one every 0x800 of
 * angle at the current ball radius. Each probe records three flags -- solid,
 * push-out, in-water -- and the whole ring is re-fired (up to 0x21 times)
 * while anything is still hit, pushing the ball out along the averaged normal
 * each pass. If nothing is hit and the ball started inside water, the water
 * probes instead add buoyancy to the velocity. A breakable hit shrinks the
 * ball, spawns the two 0xf1/0xf2 particle systems scaled by the new radius,
 * and fires the break sound; a fast non-breakable hit fires the bump sound.
 * The tail re-walks the push flags to build the separation vector and
 * reflects the velocity off it.
 *
 * Four spellings are load-bearing, all measured against the ROM on 2004/b56:
 *   - `hit` is a Vector2, whose empty destructor keeps it an
 *     8-byte aggregate in the frame (sample at sp+0x38, hit at sp+0x40, acc at
 *     sp+0x48). As two ints or an int[2] it is scalarised into spill words at
 *     sp+0x18/0x1c and every later slot shifts.
 *   - `part` is Vector3 for the same reason: as three ints or an int[3] the
 *     two Particle::System::New calls keep the scaled coordinates in
 *     callee-saved registers instead of storing them at sp+0x90 and reloading
 *     for the second call (-6 instructions).
 *   - the four Particle rate fields re-read self->mBallSize instead of caching
 *     `mBallSize - 0x4000` in a local: the ROM re-loads 0xba0 for each of the
 *     six assignments.
 *   - `sample[1] += self->mBallSize` (not `0 + mBallSize`): the ROM adds
 *     through the register that just stored the zero, so the add survives.
 * The nine zero/constant scalars before the ring are the ROM's own frame
 * words sp+0x14..0x34 in source order; folding any pair together drops a
 * store the cartridge makes. The push loop divides its own `k * 0x10000`
 * rather than carrying an angle accumulator, which is what stops mwccarm
 * strength-reducing the /32 into a second induction variable. */
void dScMgSnowball_c::UpdateSnowball() {
    int i;
    int k;
    int fastWallHit;
    int anyHit;
    int startedInWater;
    int resolvePass;
    int zNoHit;
    int zDry;
    int zOrigin;
    int pushDirX;
    int pushDirY;
    int floatDirX;
    int floatDirY;
    int zNotAllWater;
    s16 angle;
    int j;
    Vector2 sample;
    Vector2 hit;
    Vector2 response;
    Vector2 hitNormal;
    Vector2 waterNormal;
    Vector2 push;
    Vector2 rotPush;
    int startPoint[2];
    int wallProbe[2];
    int breakableProbe[2];
    int waterProbe[2];
    Vector3 part;
    int allWater;
    int len;
    Particle::System *sys;
    u32 id1;
    u32 id2;
    int headingComponent;
    int normalVelocity;
    int vx;
    int vy;

    i = 0;
    do {
        mProbeHit[i] = 0;
        mProbePush[i] = 0;
        mProbeWater[i] = 0;
        i = i + 1;
    } while (i < 32);
    fastWallHit = 0;
    mHitBreakable = 0;

    startPoint[0] = mPos.x;
    startPoint[1] = mPos.y;
    startedInWater = IsInWater(startPoint);

    resolvePass = 0;
    zDry = 0;
    pushDirX = 0;
    pushDirY = 0x800;
    zNotAllWater = 0;
    floatDirX = 0;
    floatDirY = 0x1000;
    zOrigin = 0;
    zNoHit = 0;
    do {
        anyHit = zNoHit;
        angle = zNoHit;
        for (j = zNoHit; j < 32; j++) {
            mProbeHit[j] = 0;
            sample.x = 0;
            sample.y = 0;
            sample.y += mBallSize;
            sample.Rotate(angle);
            sample.x += mPos.x;
            sample.y += mPos.y;
            wallProbe[0] = sample.x;
            wallProbe[1] = sample.y;
            if (HitsWall(wallProbe) != 0) {
                mProbeHit[j] = 1;
                mProbePush[j] = 1;
                anyHit = 1;
                if (mVel.Len() >= 0x800)
                    fastWallHit = 1;
                hit.x = sample.x;
                hit.y = sample.y;
            } else {
                breakableProbe[0] = sample.x;
                breakableProbe[1] = sample.y;
                if (HitsBreakable(breakableProbe) != 0) {
                    mProbeHit[j] = 1;
                    anyHit = 1;
                    mProbePush[j] = 1;
                    mHitBreakable = 1;
                    hit.x = sample.x;
                    hit.y = sample.y;
                }
            }
            waterProbe[0] = sample.x;
            waterProbe[1] = sample.y;
            if (IsInWater(waterProbe) != 0)
                mProbeWater[j] = 1;
            else
                mProbeWater[j] = zDry;
            angle += 0x800;
        }

        response.x = zOrigin;
        response.y = zOrigin;
        angle = zOrigin;
        if (anyHit != 0) {
            for (i = 0; i < 32; i++) {
                if (mProbeHit[i] == 1) {
                    hitNormal.x = pushDirX;
                    hitNormal.y = pushDirY;
                    hitNormal.Rotate(angle);
                    response.x += hitNormal.x;
                    response.y += hitNormal.y;
                }
                angle += 0x800;
            }
            response.Normalize();
            if (mVel.Len() < 0x800)
                response.Scale(mVel.Len());
            else
                response.Scale(pushDirY);
            mPos.x -= response.x;
            mPos.y -= response.y;
        } else if (startedInWater == 1) {
            allWater = 1;
            for (i = 0; i < 32; i++) {
                if (mProbeWater[i] == 1) {
                    waterNormal.x = floatDirX;
                    waterNormal.y = floatDirY;
                    waterNormal.Rotate(angle);
                    response.x += waterNormal.x;
                    response.y += waterNormal.y;
                } else {
                    allWater = zNotAllWater;
                }
                angle += 0x800;
            }
            response.Normalize();
            mVel.x += response.x;
            mVel.y += response.y;
            if (allWater == 1)
                mAllWater = 1;
        }
        resolvePass = resolvePass + 1;
    } while (anyHit == 1 && resolvePass < 33);

    if (mHitBreakable == 1) {
        len = mVel.Len();
        mBallSize -= len;
        if (mBallSize < 0x4000)
            mBallSize = 0x4000;
        if (len >= 0x800) {
            int pz = mBallSize;
            int py = (mScroll.y - hit.y) + 0x110000;
            int px = hit.x - 0x80000;
            part.x = px;
            part.y = py;
            part.z = pz;
            id1 = Particle::System::New(0, kPtclMgSnowballHitA, part.x * 8, part.y * 8, part.z * 8,
                                        0, 0);
            id2 = Particle::System::New(0, kPtclMgSnowballHitB, part.x * 8, part.y * 8, part.z * 8,
                                        0, 0);
            sys = Particle::System::FromUniqueID(id1);
            if (sys != 0) {
                /* 0x44 lies in Particle::System's unnamed pad_042. */
                ((int *)sys)[0x44 / 4] = (s16)((mBallSize - 0x4000) * 11 / 60 + 0x3000);
                sys->initVelPositionAmplifier = (s16)((mBallSize - 0x4000) * 36 / 10 / 60 + 0x1333);
                sys->initVelAxisAmplifier = (s16)((mBallSize - 0x4000) * 26 / 10 / 60 + 0x1666);
                sys->callbackScale = (s16)((mBallSize - 0x4000) * 8 / 10 / 60 + 0x666);
            }
            sys = Particle::System::FromUniqueID(id2);
            if (sys != 0) {
                sys->initVelPositionAmplifier = (s16)((mBallSize - 0x4000) * 62 / 10 / 60 + 0x1ccc);
                sys->callbackScale = (s16)((mBallSize - 0x4000) * 45 / 10 / 60 + 0x1800);
            }
            if (mState == 1) {
                Sound_PlayBank2AtScreenX(0x169, hit.x);
                if (mSoundPending == 1) {
                    Sound_PlayBank2AtScreenX(0x16a, mHitSound.x);
                    mSoundPending = 0;
                }
            }
        }
    } else if (fastWallHit == 1 && mState == 1) {
        Sound_PlayBank2AtScreenX(0x168, hit.x);
    }

    k = 0;
    mSoundPending = 0;
    push.x = 0;
    push.y = 0;
    do {
        if (mProbePush[k] == 1) {
            rotPush.x = 0;
            rotPush.y = 0x1000;
            rotPush.Rotate(k * 0x10000 / 32);
            push.x -= rotPush.x;
            push.y -= rotPush.y;
        }
        k = k + 1;
    } while (k < 32);

    if (push.x == 0 && push.y == 0)
        return;

    push.Normalize();
    normalVelocity = FX_MUL(mVel.x, push.x) + FX_MUL(mVel.y, push.y);
    if (mHitBreakable == 1) {
        normalVelocity = FX_MUL(normalVelocity, 0x1800);
        mVel.x -= FX_MUL(normalVelocity, push.x);
        mVel.y -= FX_MUL(normalVelocity, push.y);
        headingComponent = FX_SinIdx((unsigned short)cstd::atan2(mVel.y, mVel.x) >> 4);
        vx = mVel.x;
        mVel.x = vx / 8 + FX_MUL(vx, headingComponent) / 4;
        vy = mVel.y;
        mVel.y = vy / 8 + FX_MUL(vy, headingComponent) / 4;
    } else {
        normalVelocity = FX_MUL(normalVelocity, 0x1200);
        mVel.x -= FX_MUL(normalVelocity, push.x);
        mVel.y -= FX_MUL(normalVelocity, push.y);
    }
}

void dScMgSnowball_c::UpdateCamera() {
    int t = FX_Div(0xc0000, data_02082314[0]);
    Vector3 v;
    int x, y;
    if (mScreensSwapped == 0) {
        mCamera.mLookAt.x = 0;
        mCamera.mLookAt.y = 0xd0000;
        mCamera.mLookAt.z = 0;
        mCamera.mPos.x = 0;
        mCamera.mPos.y = 0;
        mCamera.mPos.z = t;
        mCamera.mFovAngle = 0x200;
        Camera_UpdateMatrices(&mCamera);
    } else {
        mCamera.mLookAt.x = 0;
        mCamera.mLookAt.y = -0x60000;
        mCamera.mLookAt.z = 0;
        mCamera.mPos.x = 0;
        mCamera.mPos.y = 0;
        mCamera.mPos.z = t;
        mCamera.mFovAngle = 0x200;
        Camera_UpdateMatrices(&mCamera);
    }
    y = mScroll.y - mPos.y + 0x110000;
    x = mPos.x - 0x80000;
    v.x = x;
    v.y = y;
    v.z = 0;
    Matrix4x3_FromTranslation(&gScratchMtx, v.x, v.y, v.z);
    Matrix4x3_ApplyInPlaceToRotationZ(&gScratchMtx, mHeadingAngle);
    Matrix4x3_ApplyInPlaceToRotationX(&gScratchMtx, mRollAngle);
    Matrix4x3_ApplyInPlaceToRotationY(&gScratchMtx, mAngleY);
    mModel.mat4x3 = gScratchMtx;
}

void dScMgSnowball_c::RedrawCourse() {
    int row = (mScroll.y >> 12) / 16 - 2;
    int i;
    if (row < 0)
        row = 0;
    for (i = 0; i < 16; i++) {
        DrawCourseColumn(row, 1);
        row++;
    }
    row = ((mScroll.y >> 12) + 0x110) / 16 - 2;
    for (i = 0; i < 16; i++) {
        if (row >= mScrollLimit)
            return;
        DrawCourseColumn(row, 0);
        row++;
    }
}

// kept: natural indexing (sSnowballCourseTiles[mTileMap[x][y]][k], scr + x * 2)
// with strength reduction on reproduces the size, the prologue and the whole
// flag == 1 loop, but colours the second loop as a register permutation
// (47 words: x/j/row/line/tiles/2 land in r4/r6/r7/r5/sb/r8 against the ROM
// r4/r8/sb/r7/r6/r5). Declaration order, block-scoped or per-branch locals,
// else-vs-return, `long line` and dead initialisers did not move it.
// Re-measured (#821 r43): mTileMap[i][col] with and without the `row` walk and
// `j`, 76 of 230 words off in every combination.
#pragma opt_strength_reduction off
/* BG2 tile-column writer.
 *
 * Copies one 16-row column of 2x2 BG tiles into the BG2 screen of both the
 * main and the sub engine. Each cell index comes from the u16 grid at
 * self+0x4f38 (row stride 0x5c0, column `col`); its four tiles are the four
 * u16 words of sSnowballCourseTiles[idx], written with MI_CpuFill16 (two
 * halfwords each) at screen offset ((col & 0xf) << 7) + 2*j, +2, +0x40,
 * +0x42. flag == 1 targets the first half of the screen block, anything else
 * the half at +0x800.
 *
 * Three spellings are load-bearing for the second loop's register colouring
 * (notes/mwccarm-codegen.md 6cd and the 6cu addendum): the two dead
 * assignments at the head of the first loop (`tile`, `row`), the dead
 * initialiser on `i`, and `off` declared as long rather than int.
 */
void dScMgSnowball_c::DrawCourseColumn(int col, int flag) {
    /* Kept (#821 r73): row as (char *)&mTileMap[0][col] read through
       *(u16 *)row is 0x36c of 0x398; the ROM keeps row this-based. */
    char *scene = (char *)this;
    int n;
    int i = 0;
    u16 tile;
    char *row;
    int j;
    long off;
    int k842;
    int masked;
    u32 idx;
    u16 *scr;

    if (flag == 1) {
        masked = col & 0xf;
        tile = sSnowballCourseTiles[0][3];
        row = scene;
        i = 0;
        j = i;
        row = scene + (col << 1);
        off = masked << 7;
        n = 2;
        /* every member spelling of these mTileMap reads shrinks the function,
           so they keep the `row + offset` arithmetic, named through SNOW_OFF.
           Re-measured 2026-11-16 (ROM 0x398), all sixteen reads in both
           loops: mTileMap[i][col] 0x388; a `u16 *row` walk from
           &mTileMap[0][col] (or mTileMap[0] + col) stepping 0x2e0 0x36c,
           with or without the dead `row = scene` kept; a `u16 (*row)[0x2e0]`
           row pointer with (*row)[col] 0x3bc. Without the SR-off bracket:
           mTileMap[i][col] is the right size but 76 of 230 words off, the
           u16 walk 0x36c, the row pointer 0x3b0. */
        do {
            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][0];
            scr = (u16 *)((char *)G2_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j, tile, n);

            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][1];
            scr = (u16 *)((char *)G2_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j + 1, tile, n);

            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][2];
            scr = (u16 *)((char *)G2_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j + 0x20, tile, n);

            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][3];
            scr = (u16 *)((char *)G2_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j + 0x21, tile, n);

            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][0];
            scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j, tile, n);

            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][1];
            scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j + 1, tile, n);

            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][2];
            scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j + 0x20, tile, n);

            idx = *(u16 *)(row + SNOW_OFF(mTileMap));
            tile = sSnowballCourseTiles[idx][3];
            scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + off);
            MI_CpuFill16(scr + j + 0x21, tile, n);

            row += 0x5c0;
            j += 2;
            i += 1;
        } while (i < 16);
        return;
    }

    masked = col & 0xf;
    i = 0;
    j = i;
    row = scene + (col << 1);
    off = masked << 7;
    n = 2;
    k842 = 0x842;
    do {
        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][0];
        scr = (u16 *)((char *)G2_GetBG2ScrPtr() + 0x800 + off);
        MI_CpuFill16(scr + j, tile, n);

        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][1];
        scr = (u16 *)((char *)G2_GetBG2ScrPtr() + 0x802 + off);
        MI_CpuFill16(scr + j, tile, n);

        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][2];
        scr = (u16 *)((char *)G2_GetBG2ScrPtr() + 0x840 + off);
        MI_CpuFill16(scr + j, tile, n);

        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][3];
        scr = (u16 *)((char *)G2_GetBG2ScrPtr() + k842 + off);
        MI_CpuFill16(scr + j, tile, n);

        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][0];
        scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + 0x800 + off);
        MI_CpuFill16(scr + j, tile, n);

        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][1];
        scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + 0x802 + off);
        MI_CpuFill16(scr + j, tile, n);

        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][2];
        scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + 0x840 + off);
        MI_CpuFill16(scr + j, tile, n);

        idx = *(u16 *)(row + SNOW_OFF(mTileMap));
        tile = sSnowballCourseTiles[idx][3];
        scr = (u16 *)((char *)G2S_GetBG2ScrPtr() + k842 + off);
        MI_CpuFill16(scr + j, tile, n);

        row += 0x5c0;
        j += 2;
        i += 1;
    } while (i < 16);
}
#pragma opt_strength_reduction on

/* The course generator.
 * Paints mTileMap row by row from the bottom of the course upwards, carving a
 * corridor between a left and a right edge cursor that random-walk one lane at
 * a time. Each row draws two kinds (0 hold, 1 pull in, 2 push out), clamps
 * them against the corridor width and against the dead zones at both ends of
 * the course, then paints solid 1 outside the corridor, a two-tile cap at each
 * wall and 0 in between. Obstacle tile 12 drops in on a cooldown and takes an
 * mBreakablePos slot with it. A second pass recolours the two goal rows, and a third
 * walks every solid tile to seed decoration tiles 0x1d..0x20 and the mObstaclePos
 * props.
 *
 * FIVE SPELLINGS ARE LOAD-BEARING, all measured against the ROM on 2004/b56;
 * every one of them was worth whole blocks of registers, never one or two
 * instructions:
 *   - mBreakablePos and mObstaclePos carry their 8-byte stride in the TYPE (the header
 *     now spells them `s32 [0x80][2]`). Written as byte arrays with the
 *     stride in the expression, mwccarm strength-reduces `slot * 8` into a
 *     second induction variable, which costs the third pass the register the
 *     ROM keeps 0x7fff in and spills the constant 1 to the frame: +9 words.
 *   - `row` is declared AFTER rightKind. Declaration order picks the
 *     callee-saved register here: declared earlier it takes sb and rotates
 *     leftKind/rightKind/left/right one register each, 145 wrong words.
 *   - the goal-row pass, the prop pass and the first `left` fill each own
 *     their loop counter (goalRow/j, propRow/col, k). Sharing one `i` with
 *     the rest of the function swaps the counter and the derived row pointer
 *     between r1 and r2 in each of them.
 *   - the wide-corridor obstacle owns `wideLane` rather than sharing `lane`
 *     with the other two obstacle sites, which is what puts the lane in r2
 *     and the mBreakablePos scan counter in r1 the way the ROM has them.
 *   - `right - left` in the else arm stays an EXPRESSION. As a named local it
 *     is allocated a frame slot ahead of the three induction temporaries and
 *     every later slot shifts; the ROM spills it last, at sp+0x28.
 * The run of literal stores at sp+0x2c..0xc4 is not a table: it is mwccarm
 * hoisting one value per textual constant out of the row loop and spilling
 * all of them, which falls out of writing the constants inline. */
void dScMgSnowball_c::BuildCourse() {
    int k;
    int i;
    int left;
    int right;
    int leftKind;
    int rightKind;
    int row;
    int margin;
    int narrow;
    int wide;
    int prevLeft;
    int prevRight;
    int cooldown;
    int propRow;
    int lane;
    int slot;
    int roll;
    u16 tile;
    int goalRow;
    int col;
    int j;
    int wideLane;

    for (i = 0; i < 128; i++) {
        mBreakableActive[i] = 0;
        mBreakableKind[i] = 0;
        mBreakableHit[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        mObstacleActive[i] = 0;
    }
    mGoalCenterX = 0;

    if (IsAltVariant()) {
        narrow = 0xb;
        wide = 0xe;
        margin = 6;
    } else {
        narrow = 0xa;
        wide = 0xd;
        margin = 7;
    }

    rightKind = leftKind = 0;
    left = 2;
    right = 0xd;
    cooldown = 0x12;

    for (row = mScrollLimit - 1; row >= 0; row--) {
        prevLeft = leftKind;
        prevRight = rightKind;
        leftKind = MgRandom(3);
        rightKind = MgRandom(3);

        if (row >= mScrollLimit - 8) {
            rightKind = leftKind = 0;
        } else if (row <= mGoalY / 16) {
            rightKind = leftKind = 0;
        } else if (right - left <= narrow) {
            if (leftKind == 1) {
                leftKind = 0;
            }
            if (rightKind == 1) {
                rightKind = 0;
            }
        } else if (right - left == narrow + 1 && leftKind == 1 && rightKind == 1) {
            rightKind = leftKind = 0;
        } else if (right - left >= wide) {
            if (leftKind == 2) {
                leftKind = 0;
            }
            if (rightKind == 2) {
                rightKind = 0;
            }
        } else if (right - left == wide - 1 && leftKind == 2 && rightKind == 2) {
            rightKind = leftKind = 0;
        }

        switch (leftKind) {
        case 0:
            break;
        case 1:
            if (prevLeft == 2) {
                leftKind = 0;
            } else if (left >= margin) {
                if (prevLeft == 0) {
                    leftKind = 2;
                    left--;
                } else {
                    leftKind = 0;
                }
            }
            break;
        case 2:
            if (prevLeft == 1) {
                leftKind = 0;
            } else if (left < 1) {
                if (prevLeft == 0) {
                    leftKind = 1;
                } else {
                    leftKind = 0;
                }
            } else {
                left--;
            }
            break;
        default:
            leftKind = 0;
            break;
        }

        switch (rightKind) {
        case 0:
            break;
        case 1:
            if (prevRight == 2) {
                rightKind = 0;
            } else if (right <= 0x10 - margin) {
                if (prevRight == 0) {
                    rightKind = 2;
                    right++;
                } else {
                    rightKind = 0;
                }
            }
            break;
        case 2:
            if (prevRight == 1) {
                rightKind = 0;
            } else if (right >= 0xf) {
                if (prevRight == 0) {
                    rightKind = 1;
                } else {
                    rightKind = 0;
                }
            } else {
                right++;
            }
            break;
        default:
            rightKind = 0;
            break;
        }

        for (k = 0; k < left; k++) {
            mTileMap[k][row] = 1;
        }
        switch (leftKind) {
        case 0:
            mTileMap[left][row] = 2;
            mTileMap[left + 1][row] = 0;
            break;
        case 1:
            mTileMap[left][row] = 3;
            mTileMap[left + 1][row] = 4;
            break;
        case 2:
            mTileMap[left][row] = 5;
            mTileMap[left + 1][row] = 6;
            break;
        }
        for (i = left + 2; i < right - 1; i++) {
            mTileMap[i][row] = 0;
        }
        switch (rightKind) {
        case 0:
            mTileMap[right - 1][row] = 0;
            mTileMap[right][row] = 7;
            break;
        case 1:
            mTileMap[right - 1][row] = 8;
            mTileMap[right][row] = 9;
            break;
        case 2:
            mTileMap[right - 1][row] = 10;
            mTileMap[right][row] = 11;
            break;
        }
        for (i = right + 1; i < 16; i++) {
            mTileMap[i][row] = 1;
        }

        if (leftKind == 1) {
            left++;
        }
        if (rightKind == 1) {
            right--;
        }
        if (row == mGoalY / 16 - 1) {
            mGoalCenterX = (right + left + 1) * 16 / 2 << 12;
        }

        if (row > mGoalY / 16 + 0x11) {
            if (cooldown > 0) {
                cooldown--;
            } else if (IsAltVariant() && row < mScrollLimit / 2) {
                if (right - left >= 0xd) {
                    if (MgRandom(8) == 0) {
                        if (MgRandom(2) == 0) {
                            lane = left + 2;
                        } else {
                            lane = right - 2;
                        }
                        mTileMap[lane][row] = 12;
                        cooldown = 0x10;
                        for (i = 0; i < 128; i++) {
                            if (mBreakableActive[i] == 0) {
                                mBreakablePos[i].x = (lane * 16 + 8) << 12;
                                mBreakablePos[i].y = (row * 16 + 8) << 12;
                                mBreakableActive[i] = 1;
                                break;
                            }
                        }
                    }
                }
            } else {
                if (right - left >= 0xd) {
                    if (MgRandom(16) == 0) {
                        wideLane = left + MgRandom(right - left - 3) + 2;
                        mTileMap[wideLane][row] = 12;
                        cooldown = 0x10;
                        for (i = 0; i < 128; i++) {
                            if (mBreakableActive[i] == 0) {
                                mBreakablePos[i].x = (wideLane * 16 + 8) << 12;
                                mBreakablePos[i].y = (row * 16 + 8) << 12;
                                mBreakableActive[i] = 1;
                                break;
                            }
                        }
                    }
                } else if (right - left >= 0xa) {
                    if (MgRandom(16) == 0) {
                        if (MgRandom(2) == 0) {
                            lane = left + 2;
                        } else {
                            lane = right - 2;
                        }
                        mTileMap[lane][row] = 12;
                        cooldown = 0x10;
                        for (i = 0; i < 128; i++) {
                            if (mBreakableActive[i] == 0) {
                                mBreakablePos[i].x = (lane * 16 + 8) << 12;
                                mBreakablePos[i].y = (row * 16 + 8) << 12;
                                mBreakableActive[i] = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    if (IsAltVariant()) {
        for (i = 0; i < 128; i++) {
            if (mBreakableActive[i] == 1) {
                if (MgRandom(2) == 0) {
                    mBreakableKind[i] = 1;
                }
            }
        }
    }

    for (goalRow = mGoalY / 16 - 1; goalRow <= mGoalY / 16; goalRow++) {
        for (j = 0; j < 16; j++) {
            tile = mTileMap[j][goalRow];
            if (tile == 0) {
                mTileMap[j][goalRow] = 13;
            } else if (tile == 2) {
                mTileMap[j][goalRow] = 14;
            } else if (tile == 7) {
                mTileMap[j][goalRow] = 15;
            }
        }
    }

    slot = 0;
    for (propRow = mScrollLimit - 1; propRow >= 0; propRow--) {
        for (col = 0; col < 16; col++) {
            if (mTileMap[col][propRow] == 1) {
                roll = MgRandom(16);
                if (roll < 4) {
                    mTileMap[col][propRow] = (roll + 0x1d);
                } else if (roll == 4) {
                    if (slot < 0x80) {
                        mObstaclePos[slot].x = (col * 16 + 8) << 12;
                        mObstaclePos[slot].y = (propRow * 16 + 8) << 12;
                        mObstacleActive[slot] = 1;
                        mObstacleKind[slot] = MgRandom(4);
                        slot++;
                    }
                }
            }
        }
    }
}

void dScMgSnowball_c::ResetScene() {
    Vector3 axis;
    int i;
    int y;
    Vector2 *saved;

    if (IsAltVariant()) {
        mStartY = 0x2dc0;
        mGoalY = 0x190;
        mScrollLimit = 0x2e0;
        mTimeLeft = 0x960;
    } else {
        mStartY = 0x1740;
        mGoalY = 0x190;
        mScrollLimit = 0x178;
        mTimeLeft = 0x4b0;
    }

    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    mScreensSwapped = 1;
    Mg_SetTopScreenYOffset(0x50);

    y = mStartY;
    mPos.x = 0x80000;
    mPos.y = y << 12;
    mSoundPos = mPos;
    y = mPos.y;
    mScroll.x = 0;
    mScroll.y = y - 0x190000;

    y = mScroll.y >> 12;
    SetBg2Offset(0x100, y);
    SetBg3Offset(0, mScroll.y >> 12);
    SetSubBg2Offset(0, (mScroll.y >> 12) + 0x110);
    SetSubBg3Offset(0, (mScroll.y >> 12) + 0x110);

    G2_SetBG2Offset(0x100, mScroll.y >> 12);
    G2_SetBG3Offset(0, mScroll.y >> 12);
    G2S_SetBG2Offset(0, (mScroll.y >> 12) + 0x110);
    G2S_SetBG3Offset(0, (mScroll.y >> 12) + 0x110);

    mPrevPos = mPos;
    /* kept: copied through a pointer; `mDrawPos = mPrevPos;` directly
       reschedules ResetScene (measured on 2004/b56). */
    saved = &mPrevPos;
    mDrawPos = *saved;
    mVel.x = 0;
    mVel.y = 0;
    mBallSize = 0x4000;
    mRollAngle = 0;
    mAngleY = 0;
    mHeadingAngle = 0;
    mPrevRollAngle = 0;
    mPrevAngleY = 0;
    mPrevHeadingAngle = 0;

    /* Constructed on the first call: mwcc emits the guard test, the three
       stores and the ~Vector3() registration inline here. */
    static Vector3 sUnitY(0, 0x1000, 0);

    mSpinAxis = sUnitY;
    func_0203ce80(&axis, &mSpinAxis);

    mSpinQuat[0] = gIdentityQuaternion.x;
    mSpinQuat[1] = gIdentityQuaternion.y;
    mSpinQuat[2] = gIdentityQuaternion.z;
    mSpinQuat[3] = gIdentityQuaternion.w;
    Quaternion_FromVector3(mSpinQuat, &sUnitY, &mSpinAxis);
    Quaternion_Normalize(mSpinQuat);

    UpdateCamera();
    for (i = 0; i < 32; i++) {
        mProbeHit[i] = 0;
        mProbePush[i] = 0;
        mProbeWater[i] = 0;
    }

    mScore = 0;
    mHitBreakable = 0;
    mAllWater = 0;
    mState = 0;
    mUphillDebt = 0;
    mMeltStarted = 0;

    Bit_InitAll();
    SnowSpray_ClearAll();

    mCountdownTimer = 241;
    mCrashTimer = 0;
    mAnimCounter = 0;
    mSoundPending = 0;
    mEndDelayTimer = 0;
}

/* Slot 9. Draws the course meter, the snowball, and every live mBreakablePos and
 * mObstaclePos slot inside the visible scroll window. */
s32 dScMgSnowball_c::Render() {
    Vector3 light;
    Vector3 scale;

    mAnimCounter++;
    if (mAnimCounter >= 0x20) {
        mAnimCounter = 0;
    }

    {
        int base = mGoalY;
        int t = (((mPos.y >> 0xc) - base) * 0x7c) / (mStartY - base);
        Mg_RenderSpriteBoth(sSnowballCourseMeterSprites[0], 240, t + 34, -1, 0);
    }
    Mg_RenderSpriteBoth(sSnowballCourseMeterSprites[1], 240, 96, -1, 0);

    light.z = -0xff8;
    light.y = 0;
    light.x = 0;
    func_0203cd80(&light, -0x2000);
    G3_LightVector(GX_LIGHTID_0, light.x, light.y, light.z);
    G3_LightColor(GX_LIGHTID_0, GX_RGB(31, 31, 31));

    {
        int t = mBallSize / 2 + mBallSize * 4;
        scale.x = t;
        scale.y = t;
        scale.z = t;
        if (mBallSize > 0) {
            mModel.Render(&scale);
        }
    }

    RedrawCourse();

    for (int i = 0; i < 128; i++) {
        if (mBreakableActive[i] == 1) {
            if (mBreakablePos[i].y >= mScroll.y - 0x20000 &&
                mBreakablePos[i].y < mScroll.y + 0x1a0000 + (Mg_GetTopScreenYOffset() << 0xc)) {
                if (mBreakableKind[i] == 1) {
                    int idx = (mAnimCounter / 4) & 7;
                    if (mBreakableHit[i] == 1)
                        idx += 8;
                    Mg_RenderSpriteBoth(sSnowballBreakableAnimSprites[idx],
                                        (mBreakablePos[i].x - mScroll.x) >> 0xc,
                                        ((mBreakablePos[i].y - mScroll.y) >> 0xc) - 0x110, -1, -1);
                } else {
                    Mg_RenderSpriteBoth(sSnowballBreakableSprite,
                                        (mBreakablePos[i].x - mScroll.x) >> 0xc,
                                        ((mBreakablePos[i].y - mScroll.y) >> 0xc) - 0x110, -1, 2);
                }
            }
        }
    }

    for (int i = 0; i < 128; i++) {
        if (mObstacleActive[i] == 1) {
            if (mObstaclePos[i].y >= mScroll.y - 0x40000 &&
                mObstaclePos[i].y < mScroll.y + 0x1c0000 + (Mg_GetTopScreenYOffset() << 0xc)) {
                switch (mObstacleKind[i]) {
                case 0:
                case 1:
                case 2:
                    Mg_RenderSpriteBoth(sSnowballObstacleSprite,
                                        (mObstaclePos[i].x - mScroll.x) >> 0xc,
                                        ((mObstaclePos[i].y - mScroll.y) >> 0xc) - 0x110, -1, 1);
                    break;
                case 3: {
                    int x = mObstaclePos[i].x;
                    Mg_RenderSpriteBoth(sSnowballObstacleSideSprites[x < 0x80000],
                                        (x - mScroll.x) >> 0xc,
                                        ((mObstaclePos[i].y - mScroll.y) >> 0xc) - 0x110, -1, 1);
                    break;
                }
                }
            }
        }
    }

    Mg_RenderSpriteBoth(sSnowballBallSprite, (mDrawPos.x - mScroll.x) >> 0xc,
                        ((mDrawPos.y - mScroll.y) >> 0xc) - 0x110, -1, 2);

    {
        if (mCountdownTimer <= 240 && mCountdownTimer > 60) {
            int q = mCountdownTimer / 60;
            if (q >= 4)
                q = 3;
            Mg_DrawNumberRotated(0x80, 0x60, q, -1, -1, 0x800, 0);
        } else {
            int mode = mState;
            if (mode == 1 || mode == 2 || (mode == 3 && mEndDelayTimer > 0) ||
                (mode == 4 && mCrashTimer <= 60)) {
                int v = mTimeLeft;
                int q60 = v / 60;
                int centis = v % 60 * 100 / 60;
                int timerY;
                int ones;
                if (v < 0x258) {
                    timerY = 0xc;
                } else if (v >= 0x276) {
                    timerY = -0x104;
                } else {
                    timerY = ((0x258 - v) * 0x110) / 30 + 0xc;
                }
                Mg_DrawBigNumber(0x84, timerY, q60, -1, -1, 1, 0);
                Mg_DrawBigNumber(0x9c, timerY, centis / 10, -1, -1, 1, 0);
                ones = centis % 10;
                if (ones == 5 || ones == 0) {
                    Mg_DrawBigNumber(0xac, timerY, ones, -1, -1, 1, 0);
                } else {
                    Mg_DrawBigNumber(0xac, timerY, ones + 1, -1, -1, 1, 0);
                }
                Mg_RenderSpriteBothMtx(sSnowballTextSpritesByLanguage[GetGameLanguage()][3], 92,
                                       timerY, 0);
                Mg_RenderSpriteBothMtx(sSnowballTextSpritesByLanguage[GetGameLanguage()][7], 144,
                                       timerY, 0);
            }
        }
    }

    Bit_DrawAll();
    SnowSpray_DrawAll();
    return 1;
}

/* Slot 6. The five-state snowball roll: 0 counts in, 1 steers with the
 * touch screen and grows the ball, 2 and 3 are the crash, 4 is the melt and
 * 5 is over.
 */
s32 dScMgSnowball_c::Behavior() {
    int scrollStart, scrollMax;
    int speed;
    int slot, held, touched;
    s16 heading;
    Vector2 steer;
    Vector2 moved;
    Vector3 part;
    int v, q, t;
    unsigned short m;
    int gate;
    int id2, id1;
    Particle::System *p;

    if (mPromptBlinkCount == 0) {
        mPromptEnabled = 1;
        mPromptBlinkCount = 1;
        mPromptBlinkTimer = 0;
    }

    mPrevRollAngle = mRollAngle;
    mPrevAngleY = mAngleY;
    mPrevHeadingAngle = mHeadingAngle;
    mPrevPos = mPos;

    scrollMax = (mScrollLimit << 16) - 0x1d0000;
    scrollStart = mScroll.y;

    switch (mState) {
    case 0:
        mCountdownTimer -= 1;
        v = mCountdownTimer;
        if (v == 0x3c) {
            mState = 1;
            Mg_ShowBanner(0xc, 0x80, 0x60, 0, -1, 0xd);
            func_02012790(0x2a);
        } else if (v == 0x78 || v == 0xb4 || v == 0xf0) {
            func_02012790(0x2b);
        }
        break;

    case 1:
        if (mCountdownTimer > 0) {
            mCountdownTimer -= 1;
            if (mCountdownTimer == 0)
                FreeGfxSlotsById(0xc);
        }

        slot = gActivePlayerSlot;
        held = gTouchInfo[slot].held;
        touched = 0;
        if (held != 0)
            touched = (gTouchInfo[slot].edge != 0);
        if (touched != 0) {
            int vb = gTouchInfo[slot].y;
            int va = gTouchInfo[slot].x;
            mTouch.x = va;
            mTouch.y = vb;
        } else if (held != 0) {
            int tx = gTouchInfo[slot].x;
            steer.x = ((tx - mTouch.x) << 12) / 296;
            int ty = gTouchInfo[slot].y;
            steer.y = ((ty - mTouch.y) << 12) / 296;
            mTouch.x = tx;
            mTouch.y = ty;
            if (steer.Len() >= 0x400) {
                steer.x = 0;
                steer.y = 0;
            }
            heading = cstd::atan2(mVel.y, mVel.x);
            steer.Rotate(-heading);
            steer.y = steer.y << 2;
            steer.Rotate(heading);
            if (mVel.y >= 0) {
                if (steer.y > 0)
                    steer.y = 0;
            }
            if (steer.y > 0) {
                if (steer.y >= -mVel.y) {
                    mVel.y = 0;
                    steer.y = 0;
                }
            }
            mVel.x += steer.x;
            mVel.y += steer.y;
        }

        if (mVel.x != 0 || mVel.y != 0) {
            if (mVel.Len() >= 0x8000 && mVel.Normalize() != 0)
                mVel.Scale(0x8000);
        }
        UpdateSnowball();

        mPos.x += mVel.x;
        mPos.y += mVel.y;

        if (mPos.y >= mPrevPos.y) {
            mUphillDebt += mPos.y - mPrevPos.y;
        } else if (mUphillDebt > 0) {
            mUphillDebt += mPos.y - mPrevPos.y;
            if (mUphillDebt < 0) {
                mBallSize += (-mUphillDebt) / 128;
                mUphillDebt = 0;
            }
        } else {
            mBallSize += (mPrevPos.y - mPos.y) / 128;
        }

        if (mBallSize >= 0x37000)
            mBallSize = 0x37000;
        moved.SetDiff(&mPos, &mSoundPos);
        gate = moved.Len() >= 0x30000;
        if (gate != 0) {
            mSoundPos = mPos;
            if (mBallSize < 0x10000)
                Sound_PlayBank2AtScreenX(0x165, mPos.x);
            else if (mBallSize < 0x20000)
                Sound_PlayBank2AtScreenX(0x166, mPos.x);
            else
                Sound_PlayBank2AtScreenX(0x167, mPos.x);
        }

        mScroll.y = mPos.y - 0x190000;
        if (mScroll.y > scrollStart)
            mScroll.y = scrollStart;
        if (mScroll.y < 0)
            mScroll.y = 0;
        if (mScroll.y >= scrollMax)
            mScroll.y = scrollMax;

        if (mVel.Len() >= 0x10) {
            v = mVel.Len();
            q = v * 0x2710 / mBallSize;
            mRollAngle += (u16)q;
            m = cstd::atan2(mVel.x, mVel.y);
            ApproachLinear(mHeadingAngle, m, (mVel.Len() / 16));
        }

        if (mAllWater == 1 || mTimeLeft <= 0) {
            mMeltStarted = 1;
            mState = 4;
            break;
        }
        mTimeLeft -= 1;
        mScore += 1;
        t = mTimeLeft;
        if (t % 60 == 0) {
            func_02012790(0x2b);
        } else {
            if (t < 0x258 && t % 30 == 0)
                func_02012790(0x2b);
            else if (t < 0xb4 && t % 15 == 0)
                func_02012790(0x2b);
        }
        if (mPos.y - mBallSize < (mGoalY << 12) + 0x10000) {
            Mg_SubmitScore(mScore);
            mState = 2;
            Sound::PlayBank2_2D(0x10e);
        }
        break;

    case 2:
        mCrashTimer += 1;
        if (mCrashTimer >= 60) {
            Mg_SetNextBanner(4);
            Mg_SetSharedState(MG_STATE_FINISHED);
            mEndDelayTimer = 180;
            mState = 3;
        }
        /* fall through */

    case 3:
        mPromptEnabled = 0;
        if (mEndDelayTimer > 0)
            mEndDelayTimer -= 1;
        slot = gActivePlayerSlot;
        held = gTouchInfo[slot].held;
        touched = 0;
        if (held != 0)
            touched = (gTouchInfo[slot].edge != 0);
        if (touched != 0)
            mEndDelayTimer = 0;
        UpdateSnowball();

        if (mVel.x != 0 || mVel.y != 0) {
            speed = mVel.Len();
            if (mPos.y < 0xc0000)
                speed -= 0x80;
            if (speed < 0) {
                mVel.x = 0;
                mVel.y = 0;
            } else if (mVel.Normalize() != 0) {
                mVel.Scale(speed);
            }
        }

        mPos.x += mVel.x;
        mPos.y += mVel.y;
        if (mPos.y < 0xe8000)
            mScreensSwapped = 0;
        else
            mScreensSwapped = 1;

        if (mVel.Len() >= 0x10) {
            v = mVel.Len();
            q = v * 0x2710 / mBallSize;
            mRollAngle += (u16)q;
            mHeadingAngle = cstd::atan2(mVel.x, mVel.y);
        }

        mScroll.y = mPos.y - 0x190000;
        if (mScroll.y > scrollStart)
            mScroll.y = scrollStart;
        if (mScroll.y < 0)
            mScroll.y = 0;
        if (mScroll.y >= scrollMax)
            mScroll.y = scrollMax;
        break;

    case 4:
        if (mCrashTimer < 60) {
            if (mVel.x != 0 || mVel.y != 0) {
                speed = mVel.Len() + 0x100;
                if (speed >= 0x8000)
                    speed = 0x8000;
                if (mVel.Normalize() != 0)
                    mVel.Scale(speed);
            }
            mCrashTimer += 1;
        } else if (mCrashTimer == 60) {
            if (mBallSize > 0) {
                mBallSize -= 0x1000;
                if (mBallSize <= 0) {
                    int t1, t0;
                    mBallSize = 0;
                    t1 = mScroll.y - mPos.y + 0x110000;
                    t0 = mPos.x - 0x80000;
                    part.x = t0;
                    part.y = t1;
                    part.z = 0x20000;
                    id1 =
                        Particle::System::New(0, 0xf1, part.x << 3, part.y << 3, part.z << 3, 0, 0);
                    id2 =
                        Particle::System::New(0, 0xf2, part.x << 3, part.y << 3, part.z << 3, 0, 0);
                    p = Particle::System::FromUniqueID(id1);
                    if (p != 0) {
                        /* 0x44 lies in Particle::System's unnamed pad_042. */
                        ((int *)p)[0x44 / 4] = 0xffff8222;
                        p->initVelPositionAmplifier = 0x2e14;
                        p->initVelAxisAmplifier = 0x29cf;
                        p->callbackScale = 0xc5f;
                    }
                    p = Particle::System::FromUniqueID(id2);
                    if (p != 0) {
                        p->initVelPositionAmplifier = 0x4b17;
                        p->callbackScale = 0x3999;
                    }
                    Sound_PlayBank2AtScreenX(0x16b, mPos.x);
                    mCrashTimer += 1;
                }
            }
        } else {
            mCrashTimer += 1;
            if (mCrashTimer >= 90) {
                Mg_SetNextBanner(0xe);
                Mg_SetSharedState(MG_STATE_RETRY_PROMPT);
                mState = 5;
            }
        }

        if (mVel.Len() >= 0x10) {
            v = mVel.Len();
            q = v * 0x2710 / mBallSize;
            mRollAngle += (u16)q;
            mHeadingAngle = cstd::atan2(mVel.x, mVel.y);
        }
        break;

    case 5:
        mPromptEnabled = 0;
        break;
    }

    Bit_UpdateAll();
    SnowSpray_UpdateAll();
    UpdateCamera();
    return 1;
}

/* dScMgSnowball_c::OnGraphCallback2, from its vtable slot. */
int dScMgSnowball_c::OnGraphCallback2() {
    if (mMenuOpen == 0) {
        if (mScreensSwapped == 0) {
            GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
            SetBg2Offset(0, mScroll.y >> 12);
            SetBg3Offset(0, mScroll.y >> 12);
            SetSubBg2Offset(0x100, (mScroll.y >> 12) + 0x110);
            SetSubBg3Offset(0, (mScroll.y >> 12) + 0x110);
            G2_SetBG2Offset(0, mScroll.y >> 12);
            G2_SetBG3Offset(0, mScroll.y >> 12);
            G2S_SetBG2Offset(0x100, (mScroll.y >> 12) + 0x110);
            G2S_SetBG3Offset(0, (mScroll.y >> 12) + 0x110);
        } else {
            GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
            SetBg2Offset(0x100, (mScroll.y >> 12) + 0x110);
            SetBg3Offset(0, (mScroll.y >> 12) + 0x110);
            SetSubBg2Offset(0, mScroll.y >> 12);
            SetSubBg3Offset(0, mScroll.y >> 12);
            G2_SetBG2Offset(0x100, (mScroll.y >> 12) + 0x110);
            G2_SetBG3Offset(0, (mScroll.y >> 12) + 0x110);
            G2S_SetBG2Offset(0, mScroll.y >> 12);
            G2S_SetBG3Offset(0, mScroll.y >> 12);
        }
    }
    return dScMgBase_c::OnGraphCallback2() != 0;
}

/* dScMgSnowball_c::OnGraphCallback3, from its vtable slot. */
int dScMgSnowball_c::OnGraphCallback3() {
    return dScMgBase_c::OnGraphCallback3() != 0;
}

/* dScMgSnowball_c::OnGraphCallback0, from its vtable slot. */
int dScMgSnowball_c::OnGraphCallback0() {
    return dScMgBase_c::OnGraphCallback0() != 0;
}

/* Slot 3. Frees the BMD that InitResources parked in mBallBmd. */
s32 dScMgSnowball_c::CleanupResources() {
    Ov004_Deallocate(mBallBmd);
    return 1;
}

/* Slot 18, an override of dScMgBase_c::StartRound(int). The signature must repeat the base
   declaration exactly, or mwcc appends a slot instead of overriding. */
void dScMgSnowball_c::StartRound(int i) {
    Mg_SubmitScore(0);
    ResetScene();
    if (i != 0x13)
        return;
    BuildCourse();
    RedrawCourse();
}

/* Slot 0. Sets up both screens' BG2 and BG3 layers, loads the palettes and
 * tiles, then loads the snowball BMD into mBallBmd and hands it to mModel.
 * Returning 0 when dExtModel_c::SetFile fails aborts the scene. */
s32 dScMgSnowball_c::InitResources() {
    void *buf;

    gFrameStep = 1;
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    mScreensSwapped = 1;

    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x9000,
                         GX_BG_CHARBASE_0x14000);
    G2_BG2Mosaic(false);
    G2_SetBG2Offset(0, 0);
    G2_SetBG2Priority(2);

    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x9000,
                          GX_BG_CHARBASE_0x14000);
    G2S_BG2Mosaic(false);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG2Priority(2);

    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xb000,
                         GX_BG_CHARBASE_0x14000);
    G2_BG3Mosaic(false);
    G2_SetBG3Offset(0, 0);
    G2_SetBG3Priority(3);

    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xb000,
                          GX_BG_CHARBASE_0x14000);
    G2S_BG3Mosaic(false);
    G2S_SetBG3Offset(0, 0);
    G2S_SetBG3Priority(3);

    LoadCompressedFileAt(ASSET_D_2D_MG_BG_YUKIDAMA_NCG_BIN, (u8 *)G2_GetBG2CharPtr() + 0x4000);
    LoadCompressedFileAt(ASSET_D_2D_MG_BG_YUKIDAMA_NCG_BIN, (u8 *)G2S_GetBG2CharPtr() + 0x4000);
    LoadCompressedFileAt(ASSET_D_2D_MG_BG_YUKA_NSC_BIN, G2_GetBG3ScrPtr());
    LoadCompressedFileAt(ASSET_D_2D_MG_BG_YUKA_NSC_BIN, G2S_GetBG3ScrPtr());

    gMainScreenLayers |= DISPLAY_LAYER_BG2 | DISPLAY_LAYER_BG3;
    gSubScreenLayers |= 0xc;

    buf = Ov004_LoadFileByPath(&sSnowballBgNclPath);
    DC_FlushRange(buf, 0x100);
    GX_LoadBGPltt(buf, 0x100, 0x100);
    GXS_LoadBGPltt(buf, 0x100, 0x100);
    Ov004_Deallocate(buf);

    buf = Ov004_LoadFileByPath(&sSnowballNcgPath);
    DecompressLZ16(buf, G2_GetOBJCharPtr());
    DecompressLZ16(buf, G2S_GetOBJCharPtr());
    Ov004_Deallocate(buf);

    buf = Ov004_LoadFileByPath(&sSnowballNclPath);
    DC_FlushRange(buf, 0x100);
    GX_LoadOBJPltt(buf, 0, 0x100);
    GXS_LoadOBJPltt(buf, 0, 0x100);
    Ov004_Deallocate(buf);

    G2_SetBG0Priority(1);
    G3X_SetFog(false, 0, 2, 0x1000);
    G3X_AlphaBlend(true);
    InitialiseVramGlobals();

    mBallBmd = (BMD_File *)Ov004_LoadFileByPath(&data_ov006_021400fc);
    dExtSimpleModel_c::UpdateFileOffsets(*mBallBmd);

    if (!mModel.SetFile(mBallBmd, 1, -1))
        return 0;

    G2_SetBG0Priority(1);
    gMainScreenLayers |= DISPLAY_LAYER_BG0;

    ResetScene();
    BuildCourse();
    RedrawCourse();
    return 1;
}

/* Everything but the `= 0` at 0xabf4 is compiler-generated: the base C2, the
   two vptr stores (dScMgSingle3DBase_c's, then this class's own, which lands
   on the cartridge's _ZTV15dScMgSnowball_c), the tracker at 0x471c, mModel,
   and the three element arrays through __cxa_vec_ctor (mBreakablePos and mObstaclePos
   with Vector2's func_0203d738 / Vector2::~Vector2, mSprays with
   SnowSpray's pair), in the order ~dScMgSnowball_c unwinds them. */
dScMgSnowball_c::dScMgSnowball_c() : mBallBmd(0) {}

/* SnowSpray's empty inline constructor (dScMgSnowball_c.h), emitted here. */

void dScMgSnowball_c::Bit_DrawAll() {
    int i;
    for (i = 0; i < BIT_NUM; i++) {
        if (mBits[i].visible != 0) {
            int bb = mBits[i].x >> 12;
            int cc = (mBits[i].y - mScroll.y) >> 12;
            Mg_RenderSubSpriteMtx(sSnowballBitSprites[mBits[i].spriteA], bb, cc, 0);
            DrawOamSprite(sSnowballBitSprites[mBits[i].spriteB], bb, cc, 0);
        }
    }
}

void dScMgSnowball_c::Bit_StateFallSlowDown(int idx) {
    if (mBits[idx].fallTimer != 0) {
        mBits[idx].fallTimer--;
        if ((s16)mBits[idx].fallTimer < 0)
            mBits[idx].fallTimer = 0;
        return;
    }
    if (mBits[idx].vy > 0x100) {
        mBits[idx].vy -= 0x10;
        if ((s16)mBits[idx].vy < 0x100)
            mBits[idx].vy = 0x100;
        return;
    }
    mBits[idx].fallState = 0;
}

void dScMgSnowball_c::Bit_StateFallSpeedUp(int idx) {
    if (mBits[idx].fallSpeed > mBits[idx].vy) {
        mBits[idx].vy += 0x10;
        if (mBits[idx].fallSpeed > mBits[idx].vy)
            mBits[idx].vy = mBits[idx].fallSpeed;
    }
    if (mBits[idx].fallTimer != 0) {
        mBits[idx].fallTimer--;
        if ((s16)mBits[idx].fallTimer < 0)
            mBits[idx].fallTimer = 0;
        return;
    }
    mBits[idx].fallState = 2;
    mBits[idx].fallTimer = (u8)(MgRandom(32) + 32);
}

void dScMgSnowball_c::Bit_StateFallStart(int i) {
    mBits[i].vy = 0;
    mBits[i].fallSpeed = (MgRandom(16) << 4) + 0x300;
    mBits[i].fallState = 1;
    mBits[i].fallTimer = (u8)(MgRandom(32) + 32);
}

void dScMgSnowball_c::BitA_StateDriftStop(int idx) {
    mBits[idx].x += mBits[idx].vx;
    mBits[idx].y += mBits[idx].vy;
    if (mBits[idx].holdTimer != 0) {
        mBits[idx].driftTimer--;
        if ((s16)mBits[idx].driftTimer < 0)
            mBits[idx].driftTimer = 0;
        return;
    }
    if (mBits[idx].vx > 0) {
        mBits[idx].vx -= 8;
        if ((s16)mBits[idx].vx < 0)
            mBits[idx].vx = 0;
        return;
    }
    if (mBits[idx].vx < 0) {
        mBits[idx].vx += 8;
        if (mBits[idx].vx > 0)
            mBits[idx].vx = 0;
        return;
    }
    mBits[idx].driftState = 0;
}

void dScMgSnowball_c::BitA_StateDriftLeft(int i) {
    mBits[i].x += mBits[i].vx;
    mBits[i].y += mBits[i].vy;
    if (mBits[i].holdTimer != 0) {
        mBits[i].holdTimer--;
        if ((s16)mBits[i].holdTimer < 0)
            mBits[i].holdTimer = 0;
        return;
    }
    if (mBits[i].vx > -0x300) {
        mBits[i].vx -= 8;
        if (mBits[i].vx <= -0x300)
            mBits[i].vx = 0x300;
    }
    if (mBits[i].driftTimer != 0) {
        mBits[i].driftTimer--;
        if ((s16)mBits[i].driftTimer < 0)
            mBits[i].driftTimer = 0;
        return;
    }
    mBits[i].driftState = 3;
    mBits[i].driftTimer = (u8)(MgRandom(32) + 32);
}

void dScMgSnowball_c::BitA_StateDriftRight(int index) {
    mBits[index].x += mBits[index].vx;
    mBits[index].y += mBits[index].vy;
    if (mBits[index].holdTimer != 0) {
        mBits[index].holdTimer--;
        if ((s16)mBits[index].holdTimer < 0)
            mBits[index].holdTimer = 0;
        return;
    }
    if (mBits[index].vx < 0x300) {
        mBits[index].vx += 8;
        if (mBits[index].vx >= 0x300)
            mBits[index].vx = 0x300;
    }
    if (mBits[index].driftTimer != 0) {
        mBits[index].driftTimer--;
        if ((s16)mBits[index].driftTimer < 0)
            mBits[index].driftTimer = 0;
        return;
    }
    mBits[index].driftState = 3;
    mBits[index].driftTimer = (u8)(MgRandom(32) + 32);
}

void dScMgSnowball_c::BitA_StatePause(int i) {
    if (mBits[i].holdTimer != 0) {
        mBits[i].holdTimer--;
        if ((s16)mBits[i].holdTimer < 0)
            mBits[i].holdTimer = 0;
        return;
    }
    mBits[i].vx = 0;
    mBits[i].driftState = data_ov006_0212f3b0[MgRandom(2)];
    mBits[i].holdTimer = (u8)MgRandom(0x10);
    mBits[i].driftTimer = (u8)(MgRandom(0x40) + 0x60);
}

typedef void (dScMgSnowball_c::*PMF_02129d94)(int);
struct Entry_02129d94 {
    PMF_02129d94 pmf;
};
extern Entry_02129d94 sSnowballBitAStateTable[];
extern Entry_02129d94 sSnowballBitStateTable[];
/* Through a dScMgSnowball_c * copy of this: bare mBits[i] renumbers @NNN. */
void dScMgSnowball_c::Bit_RunKindA(int i) {
    (this->*sSnowballBitAStateTable[mBits[i].driftState].pmf)(i);
    (this->*sSnowballBitStateTable[mBits[i].fallState].pmf)(i);
}

void dScMgSnowball_c::BitB_StateDriftStop(int i) {
    mBits[i].x += mBits[i].vx;
    mBits[i].y += mBits[i].vy;
    if (mBits[i].vx > 0) {
        mBits[i].vx -= 0x20;
        if ((s16)mBits[i].vx < 0)
            mBits[i].vx = 0;
    } else if (mBits[i].vx < 0) {
        mBits[i].vx += 0x20;
        if (mBits[i].vx > 0)
            mBits[i].vx = 0;
    } else {
        mBits[i].driftState = 0;
    }
}

void dScMgSnowball_c::BitB_StateDriftLeft(int idx) {
    mBits[idx].x += mBits[idx].vx;
    mBits[idx].y += mBits[idx].vy;
    if (mBits[idx].holdTimer != 0) {
        mBits[idx].holdTimer--;
        if ((s16)mBits[idx].holdTimer < 0)
            mBits[idx].holdTimer = 0;
        return;
    }
    if (mBits[idx].vx > -0x400) {
        mBits[idx].vx -= 0x20;
        if (mBits[idx].vx <= -0x400)
            mBits[idx].vx = 0x400;
    }
    if (mBits[idx].driftTimer != 0) {
        mBits[idx].driftTimer--;
        if ((s16)mBits[idx].driftTimer < 0)
            mBits[idx].driftTimer = 0;
        return;
    }
    mBits[idx].driftState = 3;
}

void dScMgSnowball_c::BitB_StateDriftRight(int index) {
    mBits[index].x += mBits[index].vx;
    mBits[index].y += mBits[index].vy;
    if (mBits[index].holdTimer != 0) {
        mBits[index].holdTimer--;
        if ((s16)mBits[index].holdTimer < 0)
            mBits[index].holdTimer = 0;
        return;
    }
    if (mBits[index].vx < 0x400) {
        mBits[index].vx += 0x20;
        if (mBits[index].vx >= 0x400)
            mBits[index].vx = 0x400;
    }
    if (mBits[index].driftTimer != 0) {
        mBits[index].driftTimer--;
        if ((s16)mBits[index].driftTimer < 0)
            mBits[index].driftTimer = 0;
        return;
    }
    mBits[index].driftState = 3;
}

void dScMgSnowball_c::BitB_StatePause(int idx) {
    if (mBits[idx].holdTimer != 0) {
        mBits[idx].holdTimer--;
        if ((s16)mBits[idx].holdTimer < 0)
            mBits[idx].holdTimer = 0;
        return;
    }
    mBits[idx].vx = 0;
    mBits[idx].vy = (MgRandom(32) << 4) + 0x600;
    mBits[idx].driftState = data_ov006_0212f3ac[MgRandom(2)];
    mBits[idx].holdTimer = (u8)MgRandom(16);
    mBits[idx].driftTimer = (u8)(MgRandom(0x30) + 0x30);
}

typedef void (dScMgSnowball_c::*PMF_0212a224)(int);
extern "C" PMF_0212a224 sSnowballBitBStateTable[];

void dScMgSnowball_c::Bit_RunKindB(int idx) {
    (this->*sSnowballBitBStateTable[mBits[idx].driftState])(idx);
}

void dScMgSnowball_c::Bit_PickKind(int idx) {
    unsigned int v = MgRandom(8);
    int b = 0;
    if (v == 5)
        b = 1;
    mBits[idx].kind = data_ov006_0212f3b4[b];
    mBits[idx].driftState = 0;
}

typedef void (dScMgSnowball_c::*PMF_0212a2e0)(int);

extern "C" PMF_0212a2e0 sSnowballBitKindTable[];

void dScMgSnowball_c::Bit_UpdateAll() {
    int i;
    for (i = 0; i < BIT_NUM; i++) {
        if (mBits[i].active != 0) {
            (this->*sSnowballBitKindTable[mBits[i].kind])(i);
            if ((mBits[i].y - mScroll.y) >> 12 >= 0xc8) {
                mBits[i].x = MgRandom(32) << 15;
                mBits[i].y = mScroll.y - 0x8000;
                mBits[i].driftState = 0;
                mBits[i].kind = 0;
                mBits[i].fallState = 0;
            }
        }
    }
}

/* The y and spriteB draws keep the raw value in `r`: through MgRandom the
 * 0x18 multiplier and this + 0xa000 trade registers (11 words). */
void dScMgSnowball_c::Bit_InitAll() {
    int i;
    int j;
    unsigned int r;
    unsigned int v;
    int q;

    for (i = 0; i < BIT_NUM; i++) {
        mBits[i].x = 0;
        mBits[i].y = 0;
        mBits[i].vx = 0;
        mBits[i].vy = 0;
        mBits[i].holdTimer = 0;
        mBits[i].driftTimer = 0;
        mBits[i].fallTimer = 0;
        mBits[i].active = 0;
        mBits[i].kind = 0;
        mBits[i].driftState = 0;
        mBits[i].fallState = 0;
        mBits[i].visible = 0;
        mBits[i].spriteA = 0;
        mBits[i].spriteB = 1;
    }

    for (j = 0; j < BIT_NUM; j++) {
        mBits[j].x = MgRandom(32) << 15;
        r = RandomIntInternal(&gMinigameRng.value);
        q = (((r >> 16) & 0x7fff) * 0x18) >> 15;
        mBits[j].y = mScroll.y - 0x8000 + (q << 15);
        mBits[j].active = 1;
        mBits[j].visible = 1;
        mBits[j].kind = 0;
        mBits[j].driftState = 0;
        mBits[j].spriteA = MgRandom(5);
        r = RandomIntInternal(&gMinigameRng.value);
        v = mBits[j].spriteA + ((((r >> 16) & 0x7fff) * 4) >> 15) + 1;
        v = v & 0xff;
        if (v >= 5)
            v = (v - 5) & 0xff;
        mBits[j].spriteB = v;
        mBits[j].holdTimer = 0;
    }
}

/* MG_SNOWBALL's base profile, between the PMF descriptors: classInit, then
 * the same priority (0x179, the registry id) in both halfwords. */
dScMgSnowball_c *dScMgSnowball_c_classInit(void);
BaseSpawnInfo<dScMgSnowball_c> g_profile_MG_SNOWBALL = {
    dScMgSnowball_c_classInit,
    0x179,
    0x179,
};

/* Source order is copy order. Each entry is a {function, 0} descriptor;
 * __sinit_d_s_mg_snowball.cpp copies them into the tables. */
extern "C" PMF_0212a2e0 sSnowballBitKindTable[3] = {
    &dScMgSnowball_c::Bit_PickKind,
    &dScMgSnowball_c::Bit_RunKindB,
    &dScMgSnowball_c::Bit_RunKindA,
};
extern "C" PMF_0212a224 sSnowballBitBStateTable[4] = {
    &dScMgSnowball_c::BitB_StatePause,
    &dScMgSnowball_c::BitB_StateDriftRight,
    &dScMgSnowball_c::BitB_StateDriftLeft,
    &dScMgSnowball_c::BitB_StateDriftStop,
};
/* Six slots so the symbol runs to the overlay bss end at 0x021430a0.
 * Only the first four are copied from descriptors; the tail stays zero. */
Entry_02129d94 sSnowballBitAStateTable[6] = {
    {&dScMgSnowball_c::BitA_StatePause},
    {&dScMgSnowball_c::BitA_StateDriftRight},
    {&dScMgSnowball_c::BitA_StateDriftLeft},
    {&dScMgSnowball_c::BitA_StateDriftStop},
};
Entry_02129d94 sSnowballBitStateTable[3] = {
    {&dScMgSnowball_c::Bit_StateFallStart},
    {&dScMgSnowball_c::Bit_StateFallSpeedUp},
    {&dScMgSnowball_c::Bit_StateFallSlowDown},
};

/* Reconstructed source-style name: SM64DS proves dScMgSnowball_c through RTTI,
 * allocation size, vtable identity, and the MG_SNOWBALL registry profile;
 * later EAD lineage supplies classInit. Exact original spelling is not
 * preserved. Historical alias: MgSnowballSlalom_Spawn.
 * `new` goes through fBase_c's operator new for the 0xc59c bytes and runs
 * the real constructor above on them. */
dScMgSnowball_c *dScMgSnowball_c_classInit(void) {
    return new dScMgSnowball_c;
}
