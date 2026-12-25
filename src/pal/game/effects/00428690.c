/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Object;

typedef struct {
    u8 pad0[0x2EF0];
    Object *object;
} Hero;

typedef struct {
    u8 pad0[0x1C];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

f32 D_0021E880 = 0.1375f;
f32 D_0021E884 = 0.0275f;
extern vu0_q D_00224D40[];
extern s32 func_00472E70(s32, s32);
extern u8 *func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);

/* Draws a two-layer sparkle of random alpha at each of 25 points and moves the point down as the hero stands. */
void func_00428690(Moby *moby) {
    vu0_q zero;
    vu0_q fall;
    s32 color1;
    s32 color2;
    vu0_q *point;
    Vars *vars = moby->vars;
    s32 i;
    s32 alpha;
    u8 *particle;

    zero = vu0_zero_r();
    color1 = 0x7F2020;
    color2 = 0xFF4040;
    point = D_00224D40;
    for (i = 0; i < 25; i++) {
        alpha = func_00472E70(0, 0x6F) << 24;
        particle = func_00493E80(point, 0xA, D_0021E880 * 0.5f, D_0021E880, color1 | alpha, 0, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        particle = func_00493E80(point, 0xA, D_0021E884 * 0.5f, D_0021E884, color2 | alpha, 1, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        func_004EB0F8(&vars->hero->object->position, &fall, 0);
        fall = vu0_resize_copy(fall, -0.004f);
        *point = vu0_add_xyz(*point, fall);
        point++;
    }
}
