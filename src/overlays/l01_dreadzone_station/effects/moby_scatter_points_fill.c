/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern f32 func_L00_005E6118(f32, f32);
extern f32 func_L00_005E61D0(void);
extern vu0_q func_L00_00695D98(void *, f32, f32, f32);
extern u32 D_2239D0[1];
extern vu0_q sparkle_point_positions_short[];

/* Fills a table of 24 points at random polar offsets from the object's position. */
void moby_scatter_points_fill(u8 *moby)
{
    vu0_q *point = sparkle_point_positions_short;
    s32 remaining = 24;

    do {
        f32 a;
        f32 b;
        f32 c;
        vu0_q offset;

        --remaining;
        a = func_L00_005E6118(0.01f, 7.0f);
        b = func_L00_005E61D0();
        c = func_L00_005E6118(0.0f, 3.14159274f);
        offset = func_L00_00695D98(D_2239D0, a, b, c);

        __asm__(
            "qmtc2.ni %2, $vf2\n\t"
            "sqc2 $vf2, %0\n\t"
            "lqc2 $vf1, %1\n\t"
            "vadd.xyz $vf2, $vf2, $vf1\n\t"
            "sqc2 $vf2, %0"
            : "=m"(*point)
            : "m"(*(vu0_q *)(moby + 0x10)), "r"(offset)
            : "vf1", "vf2");
        do {
            ++point;
        } while (0);
    } while (remaining >= 0);
}
