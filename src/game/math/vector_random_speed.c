/* cflags: -G0 -mno-split-addresses */
#include "common.h"
#include "names/game.h"
/* Combines two `rand_angle` results with `rand_range` of the float arguments, passes them to `vector_from_angles` with D_222010, and stores the 128-bit result through the pointer argument. */
typedef int u128 __attribute__((mode(TI)));
extern f32 rand_range(f32 a0, f32 a1);
extern f32 rand_angle();
extern u128 vector_from_angles(void *, f32, f32, f32);
extern u8 D_222010[];

/* Stores a vector of random direction and a length between min and max. */
void vector_random_speed(u128 *out, f32 min, f32 max) {
    f32 temp_f23;
    f32 temp_f22;
    f32 temp_f0;

    temp_f23 = rand_angle();
    temp_f22 = rand_angle();
    temp_f0 = rand_range(min, max);
    *out = vector_from_angles(D_222010, temp_f0, temp_f23, temp_f22);
}
