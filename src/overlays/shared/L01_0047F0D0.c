/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q f0, f10;
    s16 f20;
    s32 f24, f28;
    void *f2C;
    f32 f30;
} Vars;

typedef struct {
    vu0_q f0, f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Moby;

u8 D_00221A85 = 0;
Moby *D_00221A88 = NULL;
extern s32 game_frame_count;
extern s32 D_0021E824;
extern void func_001633C0(s32);
extern void moby_delete(Moby *);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_play_moby(s32, s32, Moby *);
extern void func_L01_00446AE0(void *, vu0_q, vu0_q, vu0_q, f32, f32, s32, s32);
extern void func_L01_0047E990(Moby *, vu0_q, vu0_q);
extern void func_L01_0047F050(Moby *);

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

/* A burst of pieces that fly off along a direction, after which the ground is marked and older bursts are cleared. */
void func_L01_0047F0D0(Moby *moby) {
    Vars *vars = moby->fAC;

    D_00221A85 = game_frame_count % 4;
    switch (moby->f20) {
    case 0:
        vars->f20 = 0x23;
        sound_play_moby(0, 0, moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        s32 count, i;
        vu0_q dir;

        if (D_0021E824 == 1) {
            func_001633C0(vars->f24);
        }
        count = D_0021E824 == 1 ? 6 : 10;
        for (i = 0; i < count; i++) {
            vu0_q offset, spread, aim;
            f32 speed, push;

            func_00472798(&offset, 0.0f, 0.25f);
            offset = vu0_add_xyz(offset, moby->f10);
            func_00472798(&spread, 0.0f, 0.9f);
            speed = rand_range(4.2f, 7.7999997f) * 0.016666668f;
            aim = spread;
            aim = vu0_add_xyz(aim, vars->f0);
            spread = vu0_resize_copy(aim, speed);
            push = rand_range(0.05f, 0.2f);
            spread = vu0_add_xyz(spread, vu0_scale_xyz(vars->f10, vu0_float_x(push)));
            func_L01_00446AE0(vars->f2C, offset, spread, up_axis(), rand_range(1.5f, 3.0f), vars->f30, vars->f28, 500);
        }
        dir = vars->f10;
        vu0_normalize(&dir);
        func_L01_0047E990(moby, dir, vars->f0);
        moby_set_state(moby, 3, -1);
        if (D_00221A88 != NULL && D_00221A88->f20 != 0xFE && D_00221A88->f20 != 0xFD && D_00221A88->fBC == 0x20B6) {
            break;
        }
        D_00221A88 = moby;
        moby_set_state(moby, 2, -1);
        /* fall through */
    }
    case 2:
        func_L01_0047F050(moby);
        break;
    case 3:
        moby_delete(moby);
        break;
    }
}
