/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005BCFE8(f32, f32);
f32 func_L00_005BD030(f32, f32);

/* Moves an angle a fraction t of the way to a target angle. */
void angle_lerp(f32 from, f32 to, f32 t) {
    func_L00_005BCFE8(from, func_L00_005BD030(to, from) * t);
}
