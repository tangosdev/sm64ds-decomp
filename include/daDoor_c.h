#ifndef DADOOR_C_H
#define DADOOR_C_H

#include "types.h"
#include "dActor_c.h"
#include "dExtAnmModel_c.h"

class daPly_c;
struct ModelFile;

/* The plain warp door -- the leaf dActor_c child whose code is the ov100
 * linker unit 0x021443f4..0x021458d4, src/game/actors/d_a_door.cpp (its registry
 * factory included; daStarGate_c starts at 0x021458d4). Distinct from
 * StarDoor and daChRoom_c, which are their own classes/headers.
 *
 * DERIVATION. tools/rtti_extract.py has the RTTI record at ov100 0x02148158,
 * mangled "8daDoor_c", with ONE base, dActor_c, at subobject offset 0.
 *
 * NAME. The cartridge names this class: _ZTS8daDoor_c at 0x0214814c,
 * _ZTI8daDoor_c at 0x02148158, and the vtable _ZTV8daDoor_c at 0x02148188
 * that the factory and destructor store. Earlier work coined the name
 * "Door" for it (_ZTV4Door, _ZN4DoorD1Ev and so on); every one of those now
 * spells the ROM's name. It is a leaf: nothing in the image derives from it.
 *
 * VTABLE. data_02148188 (_ZTV8daDoor_c) is 31 slots, the same count as dActor_c's
 * own table -- confirmed with tools/rtti_vtables.py --own daDoor_c, which also
 * shows the destructor pair already migrated as a method pair
 * (_ZN8daDoor_cD1Ev / _ZN8daDoor_cD0Ev, ov100 0x021443f4 / 0x02144424) by earlier
 * work, before this class had its own header. This class overrides five
 * slots beyond the destructor:
 *
 *   0   InitResources      ov100 0x021455a0
 *   3   CleanupResources   ov100 0x0214542c
 *   6   Behavior           ov100 0x02145550
 *   9   Render             ov100 0x021454c8
 *   12  OnPendingDestroy   ov100 0x021454c4
 *
 * all five in src/game/actors/d_a_door.cpp.
 *
 * (config/arm9/overlays/ov100/relocs.txt: 0x02148188/0x02148194/0x021481a0/
 * 0x021481ac/0x021481b8 -- the vtable words at slots 0/3/6/9/12 -- each load
 * exactly the addresses above.)
 *
 * REAL METHOD STATUS. The destructor and all five overrides are genuine
 * `daDoor_c::` definitions in src/game/actors/d_a_door.cpp, byte-exact under the
 * pinned 2004/b56 and built from that one translation unit. InitResources
 * was the last to convert: it was a C free function taking the object
 * explicitly, and its param1 shift reads through GetParam1() to reach the
 * ROM's folded read-modify-write (described at the accessor).
 *
 * The flat C placeholder that once restated dActor_c's fields inline
 * (pad_000[0x5c] + unk_05c/unk_060/...) is gone; every member names its
 * fields through the class below.
 *
 * SIZE. daDoor_c_classInit's `new daDoor_c` calls fBase_c's operator new
 * with 328 -- 0x148 -- then _ZN8dActor_cC2Ev and _ZN14dExtAnmModel_cC1Ev at +0xd4. dActor_c is 0xd4
 * (include/dActor_c.h) and dExtAnmModel_c is 0x64 (include/dExtAnmModel_c.h), so the
 * embedded dExtAnmModel_c runs 0xd4..0x138 (the same 4-byte alignment pad
 * include/dBgActor_c.h takes before its own dExtSimpleModel_c member). That leaves
 * 0x138..0x147 (0x10 = 16 bytes) as this class's own storage, touched by the sources in src/game/actors/d_a_door.cpp: two pointers at
 * 0x138/0x13c, a state pointer at 0x140 (read in Behavior as a
 * pointer-to-member dispatch, written by SetState), a key-model
 * index byte at 0x144 and a countdown byte at 0x145 (touched only by the
 * state helpers). 0x146..0x147 are untouched padding.
 *
 * 0x138 IS A dExtSimpleModel_c*, and this header used to say the opposite -- that the
 * virtual calls through it "resolve to unidentified dExtSimpleModel_c vtable slots" and
 * typing it was future work. They were never unidentified. include/dExtSimpleModel_c.h
 * names slot 4 Virtual10(Matrix4x3&) at vtable offset 0x10 and slot 5
 * Render(const VecFx32*) at 0x14, and those are exactly the two the ROM
 * dispatches in _ZN8daDoor_c6RenderEv (`ldr r2,[r2,#0x10]`, `ldr r2,[r2,#0x14]`);
 * CleanupResources' third call is slot 1, the deleting destructor. Four
 * independent things agree the object is a dExtSimpleModel_c and not merely dExtSimpleModel_c-shaped:
 * InitResources allocates it `operator new(0x50)` and sizeof(dExtSimpleModel_c) is 0x50; it runs
 * _ZN17dExtSimpleModel_cC1Ev on the result; it stores a matrix at +0x1c, which is
 * dExtSimpleModel_c::mat4x3; and Render hands it this door's own bone transforms. Typed
 * below, and the shadow structs both consumers carried for it are gone.
 * 0x13c is a ModelFile *: all three of its sources (gPowerStarModelFile,
 * a gKeyModelFiles entry, gKoopaKeyModelFile) are ModelFile objects.
 * 0x140 stays void*: mState below holds a state record's address, which
 * func_ov100_021453d8 installs (see the note in d_a_door.cpp).
 *
 * Field NAMES elsewhere are placeholders and cannot change codegen. Offsets
 * and widths are observed.
 *
 * SM64DS RTTI names the implementation daDoor_c. The reconstructed
 * factory daDoor_c_classInit (historical alias
 * Door_Spawn) constructs it for the DOOR
 * registry profile.
 */

struct daDoor_c : dActor_c {
    /* Named by daDoor_c_classInit's own _ZN14dExtAnmModel_cC1Ev call at +0xd4 -- a
       relocation the ROM build checks, same idiom as include/dBgActor_c.h's
       mModel. */
    dExtAnmModel_c mModel; /* 0x0d4 */

    /* This class's own storage, 0x138..0x147 -- see SIZE above.
       The decoration group. A door variant may hang a second model off itself. Only
       InitResources fills it and only when data_ov100_02148204[param1] carries
       a second file (`e->keyFile`). Which doors carry one: variant 1, the
       star doors (the file is chosen by star count) and the key doors (one
       shared file); what each of those models shows is not identified.
         mKeyModel  -- `new dExtSimpleModel_c` + dExtModel_c::SetFile in InitResources,
                       dExtSimpleModel_c::Virtual10(mModel.data.transforms) + Render in
                       Render (the local there is literally called `key`), and
                       `delete key` through dExtSimpleModel_c's vtable slot 1 in
                       CleanupResources. Owned by this class.
         mKeyFile   -- a separate file the door pre-loads (dExtSimpleModel_c::LoadFile) only
                       in game mode 0 and Release()s in CleanupResources; it is
                       not mKeyModel's file (that is e->keyFile). Three
                       sources: gPowerStarModelFile when the entry's
                       starsNeeded is positive, gKeyModelFiles[mKeyModelIdx
                       + 1] for a key door in the param1 9..0xd range, else
                       gKoopaKeyModelFile; it stays null for a door with
                       neither stars nor a key.
         mKeyModelIdx -- param1 - 8 for the 9..0xd range, re-zeroed for param1
                       0xc; mKeyModelIdx + 1 (taken before that re-zero, so
                       param1 - 7) indexes LoadKeyModels/gKeyModelFiles.
       [src/game/actors/d_a_door.cpp] */
    dExtSimpleModel_c *mKeyModel; /* 0x138 -- owned, see SIZE above */
    ModelFile *mKeyFile;          /* 0x13c */
    /* The current state: a 16-byte {enter, execute} pair of
       pointers-to-member, one of the nine tables data_ov100_021488a4 ..
       data_ov100_02148924. SetState stores it and calls the enter
       half; Behavior calls the execute half, a `void (daDoor_c::*)(int)` at
       +0x8, on this daDoor_c. [src/game/actors/d_a_door.cpp] */
    void *mState;                 /* 0x140 -- the state pair, see SIZE above */
    s8   mKeyModelIdx;            /* 0x144 -- key-model index */
    /* A countdown/phase byte. St_CharChange_Main and UpdateCharIntro tick
       it with DecIfAbove0_Byte and also set it directly (0x40 and 0x78 ticks,
       or the 0/1 result of daPly_c::TryExitWhiteDoorWithStar), and it is zeroed
       when a swing starts. The comments in src/game/actors/d_a_door.cpp say what
       each does with it. */
    u8   mTimer;                  /* 0x145 */
    u8   pad_146[0x2];

    /* --- vtable. The out-of-line destructor is the key function:
       src/game/actors/d_a_door.cpp defines it, so that TU emits D1, D0, the vtable
       and the RTTI. --- */
    virtual ~daDoor_c();

    /* --- overrides of inherited fBase_c slots dActor_c left untouched (see
       include/dActor_c.h: "Slots 0, 3, 6, 9, 12 ... still point at the
       fBase_c implementations"), all five real daDoor_c methods. --- */
    virtual s32 InitResources();          /* slot 0 */
    virtual s32 CleanupResources();       /* slot 3 */
    virtual s32 Behavior();               /* slot 6 */
    virtual s32 Render();                 /* slot 9 */
    virtual void OnPendingDestroy();      /* slot 12 */

    /* param1, the spawn word; defined inline in d_a_door.cpp. */
    u32 GetParam1() const;

    /* The helpers the state tables' pointer-to-member pairs name, and the
       ones those call: each takes the door as its implicit this exactly
       where the old C sources took it explicitly. The state record's
       execute half always receives the player (as daPly_c* or, where the
       body only forwards it, the int the dispatch carries).

       The St_<state>_Init / St_<state>_Main spelling and SetState are
       reconstructions, not ROM text: they follow daStarGate_c
       (include/daStarGate_c.h), the adjacent ov100 class whose state machine
       is the same 0x10 two-PTMF record driven the same way, and each name is
       earned from the body in src/game/actors/d_a_door.cpp. Nine state
       records, so a state with two entry points (021488f4 and 02148914 share
       one Main) carries two Inits.

       The helpers after the states are coined from their bodies.
       TryOpenDoor, IsInFrontOfPlayer and CalculateRelativePlayerPos have the
       same bodies as daStarGate_c's members of those names and take them.
       The four static *KuppaMsgBgm members time sub sequence 0x24, which
       the ROM's sound_data.sdat names NCS_BGM_KUPPAMSG: the music Bowser's
       locked-door and castle-entry messages play over. */
    int St_CharIntro_Main(int p);                   /* state 021488a4 execute */
    int St_Wait_Main(int a1);                       /* state 02148924 execute */
    int St_CharChange_Main(daPly_c *pl);            /* state 02148904 execute */
    void St_CharChange_Init(daPly_c *r1);           /* state 02148904 enter */
    int St_OpenClose_Main(daPly_c *player);         /* states 021488f4/02148914 execute */
    int St_OpenClose_InitNearEnd();                 /* state 02148914 enter */
    int St_OpenClose_Init(daPly_c *pl, int unused); /* state 021488f4 enter */
    int St_UnlockingWithKey_Main(daPly_c *a2);      /* state 021488e4 execute */
    int St_UnlockingWithKey_Init(daPly_c *p);       /* state 021488e4 enter */
    int St_UnlockingWithStar_Main(daPly_c *a2);     /* state 021488d4 execute */
    int St_UnlockingWithStar_Init();                /* state 021488d4 enter */
    int St_TalkingToPlayer_Main(daPly_c *r1);       /* state 021488c4 execute */
    int St_TalkingToPlayer_Init();                  /* state 021488c4 enter */
    int St_StayClosed_Main(daPly_c *b);             /* state 021488b4 execute */
    static int IsKuppaMsgBgmOver();                 /* message music done, volumes back */
    static int FadeOutKuppaMsgBgm();                /* end the message music */
    static int UpdateKuppaMsgBgm();                 /* keep it playing while timed */
    static void StartKuppaMsgBgm(int v);            /* time it for v frames */
    int UpdateCharIntro(daPly_c *player);           /* the exit timing */
    void PlacePlayer(daPly_c *pl, Vector3 *a, Vector3 *b); /* place the player */
    int TryOpenDoor(void *r5, daPly_c *r4);                /* send the player through */
    int IsInFrontOfPlayer(daPly_c *r1);                    /* player inside the door's box */
    daPly_c *CalculateRelativePlayerPos();                 /* the current player */
    int SetState(void *p, int a2);                         /* the state installer */
};

/* Holds the chain to the size daDoor_c_classInit's operator new(0x148) call
   evidences. A silently-added member anywhere fails this. */
typedef char daDoor_c_size_must_be_0x148[sizeof(daDoor_c) == 0x148 ? 1 : -1];

#endif /* DADOOR_C_H */
