//cpp
/* The 2-vector library (arm9 0x0203d388..0x0203d738): the members of Vector2
   (include/Vector2.h) the cartridge links as one translation unit.

   Source order is the reverse of the ROM's: mwccarm emits one .text section
   per function in reverse definition order, so SetSum tops this file and
   Rotate ends it.

   The TU also owns the one static it defines, data_020a0ec8, and the
   initializer mwccarm builds for it: __sinit stores both zero words and
   registers ~Vector2() with __register_global_object. ~Vector2() is emitted
   here, between Normalize and SetNormalized, because Normalize's local
   Vector2 is the first user of the inline destructor. Vector2's empty
   constructor is inline and nothing in this TU takes its address, so no
   constructor copy is emitted here (the array-constructor callback at
   0x0203d738 belongs to the TU that follows). */
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_cp.h"
#include "cstd.h"
#include "Vector2.h"

void Vector2::SetSum(Vector2 *a, Vector2 *b) {
    int ax = a->x, bx = b->x, ay = a->y, by = b->y;
    x = ax + bx;
    y = ay + by;
}

void Vector2::SetDiff(Vector2 *a, Vector2 *b) {
    int ax = a->x, bx = b->x, ay = a->y, by = b->y;
    x = ax - bx;
    y = ay - by;
}

void Vector2::SetScaled(const Vector2 *v, fx32 k) {
    int rx = FX_MUL(v->x, k);
    int ry = FX_MUL(v->y, k);
    x = rx;
    y = ry;
}

void Vector2::Scale(fx32 k) {
    x = FX_MUL(x, k);
    y = FX_MUL(y, k);
}

fx32 Vector2::Len() const {
    long long sq = (long long)x * x;
    sq += (long long)y * y;
    return cstd::sqrt(sq);
}

fx32 Vector2::Dist(const Vector2 *b) const {
    fx32 dx = x - b->x;
    fx32 dy = y - b->y;
    long long sq = (long long)dx * dx;
    sq += (long long)dy * dy;
    return cstd::sqrt((u64)sq);
}

long long Vector2::LenSq() {
    long long s = (long long)x * x;
    s += (long long)y * y;
    return s >> 12;
}

int Vector2::Dot(const Vector2 *b) const {
    return FX_MUL(x, b->x) + FX_MUL(y, b->y);
}

int Vector2::Cross(const Vector2 *b) const {
    return FX_MUL(x, b->y) - FX_MUL(y, b->x);
}

int func_0203d4d0(void *p, int *a, int *b) {
    int t1 = FX_MUL(a[0], b[1]);
    int t2 = FX_MUL(a[1], b[0]);
    return t1 - t2;
}

void Vector2::SetNormalized(Vector2 *v) {
    fx32 mag;
    mag = v->Len();
    v->x = FX_Div(v->x, mag);
    v->y = FX_Div(v->y, mag);
    x = v->x;
    y = v->y;
}

int Vector2::Normalize() {
    Vector2 out;
    if (x == 0 && y == 0)
        return 0;
    out.SetNormalized(this);
    return 1;
}

void Vector2::Rotate(s16 angle) {
    int s = FX_SinIdx((unsigned short)angle >> 4);
    int c = FX_CosIdx((unsigned short)angle >> 4);
    int px = x;
    int py = y;
    x = FX_MUL(c, px) - FX_MUL(s, py);
    y = FX_MUL(s, px) + FX_MUL(c, py);
}

Vector2 data_020a0ec8(0, 0);
