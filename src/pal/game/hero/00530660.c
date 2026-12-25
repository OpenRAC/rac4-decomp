/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 p0[0x10];
    vu0_q q10;
    u8 p20[3];
    u8 b23;
    u8 p24[0xC];
    u8 b30;
    u8 b31;
    u16 h32;
    u16 h34;
    u16 h36;
    u8 p38[0xB8];
    vu0_q qF0;
} Effect;
typedef struct {
    u8 p0[0xA0];
    vu0_q qA0;
    vu0_q qB0;
    u8 pC0[0x70];
    vu0_q velocity;
    u8 p140[0x1B14];
    Effect *obj;
    u8 p1C58[0x96C];
    f32 f25C4;
    u8 p25C8[0x928];
    Effect *src;
} Hero;

extern f32 frame_time_scale;
extern Effect *func_0046C1F0(s32, s32);
extern void moby_update_bounds(void *);
extern s32 func_004E2EF0(s32, s32, void *);
extern vu0_q func_004FF098(vu0_q, f32);
extern void hero_update_float_height(Hero *);

/* The length of a vector on the ground plane. */
static __inline__ f32 root_of(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Hero state handler: spawns a class 0x52A effect moby once and fades it in while it follows the
   source moby, damps the hero's horizontal speed and then runs the height update. */
void func_00530660(Hero *hero)
{
    f32 speed;

    if (hero->obj == 0) {
        hero->obj = func_0046C1F0(0x52A, 1);
        if (hero->obj != 0) {
            hero->obj->q10 = hero->qA0;
            hero->obj->qF0 = hero->qB0;
            hero->obj->h32 = 0x40;
            hero->obj->b31 = 1;
            hero->obj->b30 = 0;
            hero->obj->b23 = 0;
            hero->obj->h34 |= 0x800;
            hero->obj->h36 &= 0xFFF7;
            moby_update_bounds(hero->obj);
            func_004E2EF0(0, 0, hero->obj);
        }
    }
    if (hero->obj != 0) {
        hero->obj->b23 += (s32)(frame_time_scale * 5.0f * hero->f25C4);
        hero->obj->b23 = hero->obj->b23 > 0x80 ? 0x80 : hero->obj->b23;
        hero->obj->q10 = hero->src->q10;
        hero->obj->qF0 = hero->src->qF0;
        moby_update_bounds(hero->obj);
    }
    hero->velocity = vu0_set_z(hero->velocity, vu0_lit_x(0.0f));
    speed = root_of(vu0_sum_xy(vu0_square(hero->velocity)));
    hero->velocity = func_004FF098(hero->velocity, speed * 0.90400004f);
    hero_update_float_height(hero);
}
