//cpp
/* Move a point toward another, in 3D and on the horizontal plane.
 *
 * Both take the game's Vector3 and call NitroSDK's VEC_Mag and VEC_Subtract
 * on it directly: a Vector3 is a VecFx32 with constructors, so its pointer
 * converts to the SDK's const VecFx32 * (issue #5207).
 */
#include "math/Approach.h"
#include "math/CalcLib.h"
#include "nitro/fx/fx_cp.h"
#include "Short2.h"

/* The TU's two Short2 statics come first: their registration is the first user
   of ~Short2(), so the destructor (0x0203b98c) is the first function mwccarm
   emits and the last in ROM order. data_020a0dbc is defined before
   data_020a0db8 because the initializer stores them in that order (and the
   .bss lays them out in reverse). */
Short2 data_020a0dbc(0, 0);
Short2 data_020a0db8(1, 1);

/* *this = a - b: the touch point less a menu item's position in
   dScMgBase_c::UpdateMenu, and a stroke's end less its start in
   unit020cd744.cpp. The 2D twin of Vec3_Sub. */
void Short2::SetDiff(const short *a, const short *b) {
    int ax = a[0], bx = b[0], ay = a[1], by = b[1];
    x = ax - bx;
    y = ay - by;
}

int ApproachLinear(Vector3 &dst, const Vector3 &target, int step) {
    Vector3 diff;
    Vector3 scaled;
    if (step != 0) {
        Vec3_Sub(&diff, &dst, &target);
        int len = VEC_Mag(&diff);
        if (len == 0 || len <= step) {
            dst = target;
            return 1;
        }
        Vec3_MulScalar(&scaled, &diff, FX_Div(step, len));
        VEC_Subtract(&dst, &scaled, &dst);
    } else if (Vec3_Equal(&dst, &target)) {
        return 1;
    }
    return 0;
}

int Vec3_ApproachHorz(Vector3 *out, Vector3 *a, int maxStep) {
    Vector3 diff;
    Vector3 scaled;
    int len;
    Vec3_Sub(&diff, out, a);
    diff.y = 0;
    len = Vec3_HorzLen(&diff);
    if (maxStep != 0) {
        if (len == 0 || len <= maxStep) {
            out->x = a->x;
            out->z = a->z;
            return 1;
        }
        {
            int s = FX_Div(maxStep, len);
            Vec3_MulScalar(&scaled, &diff, s);
            VEC_Subtract(out, &scaled, out);
        }
    } else {
        if (len == 0) return 1;
    }
    return 0;
}
