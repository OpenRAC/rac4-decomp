/* cflags: @divpad */
/* PAL version of func_L01_004E2FD8: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s64 cannon_boss_is_destroyed_ntsc(u8 *object);
extern s32 cannon_boss_update_has_target(u8 *);
extern void boss_moby_reset(void *arg0);
extern void cannon_boss_update_targeting_ntsc(void *object);
extern void cannon_boss_scale_damage_ntsc(void *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern s32 moby_handle_hit(void *p);
extern void moby_update_tint(void *, s32);
extern void func_L00_0065B788(f32);
extern s32 timer_tick_pal(void *p);
extern s32 rand_below_pal(s32);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_L01_00591BD8(u8 *object, u8 new_state, s32 param);
extern void moby_set_anim(void *, s32, s32, f32);
extern void recent_weapons_try_add_level(void *, s32, s32);
extern void frame_queue_push(s32 arg0);
extern void moby_damage_sphere(void *, vu0_q, s32, f32, f32, f32, s32, s32, s32);
extern s32 D_L01_0021E8A4;
extern s32 coop_campaign_active_l01;
extern u8 *D_L01_003660F8[];
extern s32 *hero_count_ptr;

typedef struct {
    u8 pad0[0x144];
    u8 *owner;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} CameraSlot;

extern CameraSlot cameras_short[];

/* Per-frame work of the boss before its state code: skips it once destroyed, else reacts to hits
   and the hero, now and then requests a taunt line, changes phase below 75% and 30% health, dies
   at 0 and takes over the camera slots. */
void cannon_boss_pre_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 f20;
    s32 a1;
    s32 i;
    if (cannon_boss_is_destroyed_ntsc(moby)) {
        if (vars[0x458] != 0) {
            if (cannon_boss_update_has_target(moby) != 0) {
                boss_moby_reset(moby);
            }
        }
        return;
    }
    f20 = 0.0f;
    cannon_boss_scale_damage_ntsc(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, f20);
    a1 = 1;
    if (*(f32 *)(D_L01_003660F8[0] + 0x2E20) <= f20) {
        s32 b;
        if (D_L01_0021E8A4 != 0) {
            a1 = 0;
        } else {
            b = coop_campaign_active_l01;
            if (b == 1 && *(f32 *)(D_L01_003660F8[1] + 0x2E20) <= f20) a1 = 0;
            else if (D_L01_0021E8A4 != 0 || b != 1) a1 = 0;
        }
    }
    if (a1) {
        moby_handle_hit(moby);
    }
    moby_update_tint(moby, 0);
    func_L00_0065B788(*(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284));
    f20 = *(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284);
    if (f20 > 0.25f) {
        if (timer_tick_pal(vars + 0x544)) {
            *(s32 *)(vars + 0x544) = 0x8CA;
            switch (rand_below_pal(4)) {
            case 0:
                message_request_pal(0x2AE6, 0x43A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 1:
                message_request_pal(0x2AE7, 0x43B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 2:
                message_request_pal(0x2AE8, 0x43C, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 3:
                message_request_pal(0x2AEC, 0x440, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            }
        }
    }
    if (*(s32 *)(vars + 0x54C) == 0) {
        if (f20 < 0.75f) {
            *(s32 *)(vars + 0x54C) = 1;
            func_L01_00591BD8(moby, 0xE, -1);
            if (moby[0x54] != 0x23) {
                moby_set_anim(moby, 0x23, 7, 0.0f);
            }
        }
    }
    if (*(s32 *)(vars + 0x54C) == 1) {
        if (f20 < 0.3f) {
            *(s32 *)(vars + 0x54C) = 2;
            func_L01_00591BD8(moby, 0xE, -1);
            if (moby[0x54] != 0x23) {
                moby_set_anim(moby, 0x23, 7, 0.0f);
            }
        }
    }
    if (*(f32 *)(vars + 0x280) <= 0.0f) {
        if (moby[0x54] != 0x21) {
            moby_set_anim(moby, 0x21, 8, 0.0f);
        }
        func_L01_00591BD8(moby, 0x17, -1);
        return;
    }
    recent_weapons_try_add_level(moby, 5, -1);
    cannon_boss_update_targeting_ntsc(moby);
    frame_queue_push((s32)moby);
    for (i = 0; i < *hero_count_ptr; i++) {
        CameraSlot *e = &cameras_short[i];
        if (e->owner == NULL) {
            e->owner = moby;
            e->x148 = 0;
        }
    }
    moby_damage_sphere(moby, *(vu0_q *)(moby + 0x10), 0x400000, 3.0f, 1.0f, 1.0f, 0, 1, 0);
    vars[0x482] = 0;
}
