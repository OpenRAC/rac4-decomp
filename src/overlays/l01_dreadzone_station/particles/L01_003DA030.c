/* cflags: @divpad */
#include "common.h"

#include "vu0.h"
#include "names/resident_data.h"
extern void func_L01_003DA310(vu0_q, f32);
extern void func_L01_003DA480(vu0_q, f32);
extern void func_L01_003DA5D8(vu0_q, f32);
extern f32 D_222A60[2];
extern s32 game_frame_count;
typedef struct { u8 pad[0x80]; s32 teleport_timer; } Type1;

/* Runs a hero's teleport sparks while the moby's timer at pvars +0x80 is not 0: a negative timer
   (probably arriving) spawns falling sparks and a positive one rising sparks, with orbiting
   specks, and the view's screen value is set or faded. */
void func_L01_003DA030(u8 *moby, u8 *hero) {
    Type1 *vars = *(Type1 **)(moby + 0xAC);
    s32 view = -1;
    s32 arriving;
    s32 i;
    s32 timer;
    if (hero[0x266D] != 0) {
        u8 *f14 = *(u8 **)(hero + 0x14);
        view = (*(s32 (**)(u8 *))(f14 + 0x4C))(hero);
    }
    if (view != -1) {
        f32 *p = &D_222A60[view];
        if (*p > 0.0f) {
            *p -= 0.05f;
            if (*p < 0.0f) *p = 0.0f;
        }
    }
    arriving = 0;
    if (vars->teleport_timer == 0) return;
    if (vars->teleport_timer < 0) {
        vars->teleport_timer = -vars->teleport_timer;
        arriving = 1;
    }
    if (game_frame_count % 10 == 0) {
        if (arriving) {
            i = 99;
            do {
                --i;
                func_L01_003DA310(*(vu0_q *)(hero + 0xA0), 1.0f);
            } while (i >= 0);
        } else {
            i = 99;
            do {
                --i;
                func_L01_003DA480(*(vu0_q *)(hero + 0xA0), 1.0f);
            } while (i >= 0);
        }
    }
    i = 0;
    timer = vars->teleport_timer;
    while ((f32)i < (f32)((90 - timer) / 6) * 0.5f) {
        i++;
        func_L01_003DA5D8(*(vu0_q *)(hero + 0xA0), 1.0f - ((60.0f - (f32)timer) / 60.0f) * 0.75f);
        timer = vars->teleport_timer;
    }
    if (vars->teleport_timer == 0 && view != -1 && !arriving)
        D_222A60[view] = 0.6f;
    if (arriving) {
        if (vars->teleport_timer == 55 && view != -1)
            D_222A60[view] = 0.6f;
    }
    if (arriving) vars->teleport_timer = -vars->teleport_timer;
}
