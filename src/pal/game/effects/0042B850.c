/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Moby;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 func_0046CE70(Moby *, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern vu0_q func_004784B8(f32);
extern void func_00495F30(vu0_q *, void *, s32, u8, f32, f32);
extern s32 D_L00_00222390;

/* Five effects for each shape that func_0046CE70 lists: round the first point if its w is 0, else at a random place between the two points. */
void func_0042B850(Moby *moby)
{
    f32 light = collision_ground_height(moby->f10, 0, 0, 0.5f, 32.0f);
    s32 count = func_0046CE70(moby, 0);
    s32 i, j;

    for (i = 0; i < 5; i++) {
        if (count != 0) {
            vu0_q *p = (vu0_q *)0x70000000;

            for (j = 0; j < count; j++, p += 2) {
                f32 size = vec_w(p[0]);
                vu0_q a, b, shift;

                if (size == 0.0f) {
                    Vec4 position, offset;
                    f32 scale;

                    position.q = p[0];
                    a = vu0_set_w(position.q, vu0_unit_r());
                    position.q = a;
                    func_00473078(&offset.q, 0.0f, size);
                    b = vu0_add_xyz(position.q, offset.q);
                    position.q = b;
                    scale = func_00472EB8(0.7f, 1.0f) * size;
                    func_00495F30(&position.q, &D_L00_00222390, 0x7D, func_00472E40(2), scale, light);
                } else {
                    Vec4 position;
                    f32 scale, amount;

                    a = vu0_set_w(p[0], vu0_unit_r());
                    b = p[1];
                    amount = func_00472EB8(0.0f, 1.0f);
                    b = vu0_set_w(b, vu0_unit_r());
                    position.q = vu0_lerp_xyz(a, b, vu0_float_x(amount));
                    shift = func_004784B8(size * 0.4f);
                    position.q = vu0_add_xyz(position.q, shift);
                    scale = func_00472EB8(0.7f, 1.0f) * size;
                    func_00495F30(&position.q, &D_L00_00222390, 0x7D, func_00472E40(2), scale, light);
                }
            }
        }
    }
}
