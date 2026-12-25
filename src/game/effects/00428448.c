/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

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

f32 D_0021E800 = 0.1375f;
f32 D_0021E804 = 0.0275f;
extern vu0_q D_00224D40[];
extern s32 rand_int(s32, s32);
extern u8 *func_004932F0(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);

/* Draws a two-layer sparkle of random alpha at each of 25 points and moves the point down as the hero stands. */
void func_00428448(Moby *moby) {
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
        alpha = rand_int(0, 0x6F) << 24;
        particle = func_004932F0(point, 0xC, D_0021E800 * 0.5f, D_0021E800, color1 | alpha, 0, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        particle = func_004932F0(point, 0xC, D_0021E804 * 0.5f, D_0021E804, color2 | alpha, 1, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        func_004EA1C8(&vars->hero->object->position, &fall, 0);
        fall = vu0_resize_copy(fall, -0.0027777778f);
        *point = vu0_add_xyz(*point, fall);
        point++;
    }
}
