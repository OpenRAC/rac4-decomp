/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x50];
    f32 x50;
    u8 pad54[0x1E4 - 0x54];
    s32 x1E4;
    s32 x1E8;
    u8 pad1EC[0x204 - 0x1EC];
    s32 x204;
    u8 pad208[0x260 - 0x208];
    f32 x260;
    u8 pad264[0x302 - 0x264];
    s16 x302;
    u8 pad304[0x32C - 0x304];
    f32 x32C;
} Vars;

typedef struct {
    u8 pad0[0x54];
    u8 anim_id;
    u8 pad55[0x6A - 0x55];
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    Vars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 xBE;
} Moby;

s16 control_boss_first_attack_done = 0;
extern u8 *hero_list[];

extern void func_L15_004DF1B8(Moby *, s32, f32);
extern void moby_set_anim(void *, s32, s32, f32);
extern void control_boss_switch_group(Moby *m, s32 a, s32 b);
extern void control_boss_say_form_two(Moby *m, s32 a);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void func_00474368(void *, s32, s32);

void control_boss_update_form_two(Moby *o)
{
    Vars *v = o->pvars;
    s32 t;
    s32 ok;
    s32 i;
    u8 *p;

    if (!(o->xBE & 2)) {
        o->xBE |= 2;
        t = 1;
    } else {
        t = 0;
    }
    if (t) {
        func_L15_004DF1B8(o, 3, 3.0f);
        if (o->anim_id != 11) {
            moby_set_anim(o, 11, 8, 0.0f);
        }
        control_boss_switch_group(o, 0, 0);
        control_boss_say_form_two(o, 0);
    }
    if (v->x302 == 1) {
        func_00476080(&v->x260, 1.0f, 0.0198675506f);
        ok = 1;
        i = 0;
        p = hero_list[0];
        do {
            if (p != NULL) {
                if (!cuboid_contains_point(p + 0xA0, v->x204, 0)) {
                    ok = 0;
                }
            }
            i++;
            p = hero_list[i];
        } while (i < 10);
        if (ok) {
            if (v->x1E4 == 0) {
                control_boss_switch_group(o, 1, 0);
            }
        } else if (v->x1E4 != 0) {
            control_boss_switch_group(o, 0, 0);
        }
        if (ok && v->x1E8 == 0 && v->x32C != 0.0f) {
            func_00474368(o, 0, 3);
            v->x50 = v->x50 > 100.0f ? v->x50 : 100.0f;
            control_boss_first_attack_done = 0;
            control_boss_say_form_two(o, 1);
        }
    }
    o->state_frames++;
}
