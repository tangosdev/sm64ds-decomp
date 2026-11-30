#ifndef VECTOR2_H
#define VECTOR2_H

#include "types.h"

/* A 2D fx32 vector, the 8-byte sibling of types.h's Vector3. The name is
   coined (Vector3's pattern; the SM64DS hacking headers spell it the same).

   THE ARM9 2-VECTOR LIBRARY IS WHERE ITS STRUCTORS LIVE. 0x0203d388..0x0203d738
   is one translation unit (src/Vector2.cpp) of {x, y} fx32 members: Rotate by
   an angle (0x0203d388), Normalize (0x0203d434) and SetNormalized
   (0x0203d480), Cross (0x0203d524), Dot (0x0203d570), LenSq (0x0203d5bc),
   Dist (0x0203d5dc), Len (0x0203d614), Scale (0x0203d630), SetScaled
   (0x0203d680), SetDiff (0x0203d6d0) and SetSum (0x0203d704). The member
   names are coined; the ROM records none. What the bytes do establish is
   that each takes the vector as its first (this) argument and that this
   run is one unit: it owns the one 8-byte static, data_020a0ec8, built by
   an initializer that registers ~Vector2() with __register_global_object,
   and it emits that destructor itself, 0x0203d47c, inside the run, right
   after Normalize (whose local Vector2 is the first user of the inline
   destructor). func_0203d4d0 sits between SetNormalized and Cross but is
   not a member: it takes an unused first argument and two int[2] arrays.

   The empty constructor callback the ROM passes for arrays of an 8-byte
   element, func_0203d738, is the vague-linkage copy of Vector2's inline
   constructor from a TU after this one (the three empty bodies at
   0x0203d738..0x0203d744 are one run). Vector3's pair has the same shape:
   func_0203d384, the constructor copy, ends the run before this one.

   Every array of this element the ROM builds or tears down holds fx32
   positions or velocities (dScMgBSC_c's card positions, read back `>> 12`
   for the meter; the amida, cup, smartball and snowball scenes'
   position/velocity arrays). Each one goes through __cxa_vec_ctor(...,
   func_0203d738, Vector2::~Vector2) and __cxa_vec_cleanup(...,
   Vector2::~Vector2), and global ones register Vector2::~Vector2 with
   __register_global_object.

   BOTH STRUCTORS ARE EMPTY AND INLINE, as Vector3's are. Across every module's
   relocations the two addresses are only ever loaded (37 relocations, all
   address loads; Vector3's pair shows the same), never called: the static
   initializers that register a
   global of this type call no constructor first, so the constructor cannot
   be out of line. A declared, empty constructor is still what makes mwccarm
   pass a callback to __cxa_vec_ctor, and a declared destructor is what makes
   an array of it need __cxa_vec_cleanup at all.

   Each TU that builds an array emits its own vague-linkage copies,
   _ZN7Vector2C1Ev and _ZN7Vector2D1Ev. They are the cartridge's arm9 bodies
   at 0x0203d738 and 0x0203d47c (the destructor's symbol is now the real
   _ZN7Vector2D1Ev), so the TU's manifest discards them as deadstrip-duplicate
   rows against those two addresses (as daDpLift_c's does for
   _ZN7Vector3C1Ev). */
typedef struct Vector2 {
    fx32 x, y;
#ifdef __cplusplus
    Vector2() {}
    /* Statics initialised with a value spell it `Vector2(x, y)`, as Vector3's
       do: the inline member ctor gives the retail shape, two stores and then
       the ~Vector2() registration (unit020b2c84's banner effect origins). */
    Vector2(fx32 x_, fx32 y_) : x(x_), y(y_) {}
    ~Vector2() {}

    /* src/Vector2.cpp. Every spelling here is coined, and the bytes cannot
       prove the const qualifiers or the parameter types (a reference mangles
       differently and generates the same ARM). */
    void Rotate(s16);
    /* 0 for the zero vector, else 1 after normalizing *this. */
    int Normalize();
    /* The argument is normalized, then copied here. */
    void SetNormalized(Vector2 *);
    /* x * b.y - y * b.x */
    int Cross(const Vector2 *) const;
    int Dot(const Vector2 *) const;
    /* (x * x + y * y) >> 12 */
    long long LenSq();
    fx32 Dist(const Vector2 *) const;
    fx32 Len() const;
    void Scale(fx32);
    void SetScaled(const Vector2 *, fx32);
    /* *this = a - b */
    void SetDiff(Vector2 *, Vector2 *);
    /* *this = a + b */
    void SetSum(Vector2 *, Vector2 *);
#endif
} Vector2;

#ifdef __cplusplus
/* Between SetNormalized and Cross in src/Vector2.cpp; its first argument is
   unused (dScMgSmartball_c passes a Vector2 anyway) and a and b are int[2]. */
int func_0203d4d0(void *, int *, int *);

typedef char Vector2_size_must_be_0x8[sizeof(Vector2) == 8 ? 1 : -1];
#endif

#endif
