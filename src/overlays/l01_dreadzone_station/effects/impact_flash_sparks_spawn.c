/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q direction;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 pad54[0x1C];
    s16 f70;
    u8 pad72[2];
    f32 f74;
    u8 pad78[8];
} FlashParams;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Obj;

typedef struct {
    u8 pad0[0x70];
    f32 f70;
} Spark;

extern FlashParams shot_trail_effect_defaults;
extern f32 rand_range(f32, f32);
extern void shatter_explosion_spawn_simple(FlashParams *, s32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern Spark *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Puts a flash at the object's position and throws two to six sparks along dir. The speeds along velocity and the
 * object's axes are worked out and written over, as on the disc. */
void impact_flash_sparks_spawn(Obj *moby, vu0_q velocity, vu0_q dir) {
    FlashParams flash = shot_trail_effect_defaults;
    vu0_q speed;
    s32 spark_count;
    s32 i;

    flash.f38 = rand_range(0.2f, 0.5f);
    flash.f34 = 1.0f;
    flash.f74 = 2.0f;
    flash.direction = dir;
    flash.f30 = 4.0f;
    flash.f42 = 35;
    flash.f40 = 45;
    flash.f70 = 1;
    flash.f4C = 0.45f;
    flash.f4A = 15;
    flash.f48 = 40;
    flash.f3E = 10;
    flash.f3C = 15;
    flash.f50 = 1.0f;
    flash.position = moby->pos;
    shatter_explosion_spawn_simple(&flash, 5);
    spark_count = rand_int(2, 6);
    for (i = 0; i < spark_count; i++) {
        u32 axes = (u32)moby->basis;
        vu0_q *v = &speed;
        vu0_q a;
        vu0_q b;
        s32 mode;
        Spark *spark;

        speed = vu0_scale_xyz(velocity, vu0_lit_x(0.002777778f));
        a = *(vu0_q *)(axes + 0x20);
        speed = vu0_scale_xyz(a, vu0_float_x(rand_range(3.0f, 7.0f) * 0.016666668f));
        b = *(vu0_q *)(axes + 0x10);
        speed = vu0_scale_xyz(b, vu0_float_x(rand_range(5.0f, -5.0f) * 0.016666668f));
        speed = vu0_scale_xyz(dir, vu0_lit_x(0.083333336f));
        mode = rand_below(3) ? 0 : 2;
        spark = func_00414308(&moby->pos, v, rand_int(0x78, 0x96), mode, 0, 1);
        if (spark != NULL) {
            spark->f70 *= rand_range(0.375f, 0.625f);
        }
    }
}
