#ifndef SHORT2_H
#define SHORT2_H

/* Standalone: src/Vec3_ApproachHorz.cpp keeps its own POD Vector3, which types.h would redefine. */

/* A pair of 16-bit screen coordinates, the 4-byte sibling of Vector2. The name
   is coined (Vector2's pattern); the ROM records none.

   WHERE IT SHOWS. src/Vec3_ApproachHorz.cpp owns the out-of-line half: the two
   statics data_020a0dbc = (0, 0) (the trampoline scenes' touch origin) and
   data_020a0db8 = (1, 1), the initializer that registers ~Short2() for each
   with __register_global_object, and the destructor itself, 0x0203b98c,
   emitted ahead of everything else the TU defines because the statics are its
   first use. SetDiff (0x0203b958) is its one member. Elsewhere it is a local:
   screen positions and offsets in dScEntry_c, dMgPsOpt_c, dScMgBase_c, the
   trampoline scenes and TrmpLine.

   THE DESTRUCTOR IS THE SHARED EMPTY ONE. Retail has a single 4-byte `bx lr`
   at 0x0203b98c and every other registration of a destructor-bearing pair of
   shorts points there too: dMgPsOpt_c's PsOptHalfSize and dScEntry_c's
   EntryPair (both a {short, short} with a declared, never defined
   destructor) alias it in their manifests. Those two are the same shape and
   very probably this type; their sources still spell local structs.

   The stylus samples the trampoline scenes keep (Vec2s in TrmpLine.h) and the
   menu item positions of dScMgBase_c are this shape as plain data. They stay
   as they are: a Short2 member needs the destructor the class constructors
   would then run, and TrmpLine.h's note on its patch arrays records what a
   declared destructor does to an array of them.

   SetDiff's pointer spellings are coined. Its callers hand it 2-short arrays
   and class fields (touchPos, &mMenuItem0X, p->mStart), which the bytes cannot
   tell from a Short2; const is likewise unprovable. */
struct Short2 {
    short x, y;

    Short2() {}
    Short2(short x_, short y_) : x(x_), y(y_) {}
    ~Short2() {}

    /* *this = a - b */
    void SetDiff(const short *a, const short *b);
};

typedef char Short2_size_must_be_0x4[sizeof(Short2) == 4 ? 1 : -1];

#endif
