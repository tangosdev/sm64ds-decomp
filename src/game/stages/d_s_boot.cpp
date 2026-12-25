//cpp
/* d_s_boot.cpp -- dScBoot_c's registration unit: the destructor pair and
 * the dScBoot_c_classInit factory, .text 0x02023598..0x02023688. The class's
 * scene methods live in the separate TU src/game/stages/d_s_boot_methods.cpp.
 *
 * THE DESTRUCTOR. The cartridge places D1 (0x02023598) BELOW D0
 * (0x020235d4); under deferred codegen an out-of-line destructor emits D2,
 * D0, D1 -- the wrong order. With `#pragma defer_codegen off` and the file
 * in ascending order, the same out-of-line definition emits D1, D0, D2: the
 * cartridge's order, written first so they land first. The extra D2 is
 * unreferenced and is dropped at link (the cartridge has no D2 here). Because the
 * destructor is the first declared non-inline virtual in dScBoot_c.h, it is
 * the key function, so this file also emits the vtable and the typeinfo
 * chain; the cartridge's copies of those are outside this range and stay
 * canonical.
 *
 * Source order IS the ROM's: `#pragma defer_codegen off` below makes
 * mwccarm emit .text in source order. Do not reorder.
 *
 * leftovers: none.
 */
#include "dScBoot_c.h"

#pragma defer_codegen off

dScBoot_c::~dScBoot_c()
{
}

/* The BOOT registry factory: the cartridge's whole body falls out of the
 * one `new` -- fBase_c::operator new(0x58), the inlined base chain's vptr
 * stores and pauseFlags ORs, then dScBoot_c's own vptr; the null check is
 * `new`'s own. */
dScBoot_c *dScBoot_c_classInit(void) {
    return new dScBoot_c();
}

/* The boot job StartAsyncJob starts; dScBoot_c::Behavior polls it. It sits
   between AdvanceSoftResetFader's 0x10-byte run and d_s_stage_methods' bss. */
u8 sBootJobDone[4];
