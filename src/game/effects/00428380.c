/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

extern s32 D_00222010[2];
extern vu0_q D_00224D40[];

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);

// Fills the 25 entries of D_00224D40 with `vector_from_angles` points offset (xyz) by the vector at owner->f1C + 0xF0.
void func_00428380(Type1 *moby)
{
    vu0_q *out = D_00224D40;
    Type2 *vars = moby->fAC;
    s32 i;

    for (i = 0; i < 25; i++) {
        f32 a = rand_range(0.01f, 7.0f);
        f32 b = rand_angle();
        *out = vector_from_angles(D_00222010, a, b, rand_range(0.0f, 3.1415927f));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(*out) : "0"(*out), "j"(*(vu0_q *)(vars->f1C + 0xF0)));
        out++;
    }
}
