/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
} Type1;

extern s32 D_00223AD0;
extern vu0_q sparkle_point_positions[25];
extern f32 rand_range(f32 low, f32 high);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* Fills a table of 24 points at random polar offsets from the object's position. */
void moby_scatter_points_fill(Type1 *obj)
{
    vu0_q *slot = sparkle_point_positions;
    s32 i;

    for (i = 24; i >= 0; i--) {
        f32 a = rand_range(0.01f, 7.0f);
        f32 b = rand_angle();
        f32 c = rand_range(0.0f, 3.1415927f);
        vu0_q dir = vector_from_angles_pal(&D_00223AD0, a, b, c);
        vu0_q pos;

        __asm__("qmtc2.ni %1, %0" : "=j"(pos) : "r"(dir));
        *slot = pos;
        __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(pos), "j"(obj->f10));
        *slot = pos;
        slot++;
    }
}
