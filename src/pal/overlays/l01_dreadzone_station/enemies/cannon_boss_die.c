/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_L01_004E3498: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern void ui_menu_enter_pending_page_level(s32, s32, s32);
extern void moby_delete_pal(void *);
extern void moby_joint_world_position_pal(void *, s32, void *);
extern void moby_destroy_reward(void *);
extern s32 big_blast_spawn(u8 *, vu0_q, vu0_q, s32, s32, f32);
extern s32 encounter_refund_reinforcement(u8 *);
extern void spawn_link_clear(void *);
extern s32 moby_pool_release(void *);
extern void func_L01_00591BD8(u8 *, s32, s32);
extern void moby_unit_disable(u8 *);
extern vu0_q D_L01_002302C0[];

typedef struct {
    u8 pad00[0x20];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} CameraShake;

extern CameraShake cameras_short[];

/* Blows the boss up: makes a large blast and camera shake, enters state 24, then returns it to
   the class pool or, when the pvars byte at +0x458 is set and the second argument is 0, deletes
   it. */
void cannon_boss_die(u8 *moby, s32 keep) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q f00, f10;
    encounter_refund_reinforcement(moby);
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    moby_joint_world_position_pal(moby, 0, &f00);
    ui_menu_enter_pending_page_level(0, 0x400, 0);
    __asm__("vsub.xyz %0, %1, %2"
            : "=j"(f10) : "0"(D_L01_002302C0[0]), "j"(f00));
    big_blast_spawn(moby, f00, f10, 1, 1, 5.0f);
    cameras_short[0].f40 = 0.05f;
    cameras_short[0].f48 = 25;
    cameras_short[0].shake_amplitude = 0.1f;
    cameras_short[0].shake_frames = 17;
    cameras_short[0].shake_elapsed = 0;
    moby_destroy_reward(moby);
    if (*(void **)(vars + 0x488) != 0) {
        moby_delete_pal(*(void **)(vars + 0x488));
        *(void **)(vars + 0x488) = 0;
    }
    func_L01_00591BD8(moby, 24, 2);
    if (vars[0x458] == 0)
        moby_pool_release(moby);
    else if (keep == 0)
        moby_delete_pal(moby);
}
