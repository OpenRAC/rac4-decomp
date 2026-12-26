/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
extern s64 cannon_boss_is_destroyed(u8 *object);
extern s32 cannon_boss_update_has_target(u8 *);
extern void boss_moby_reset(void *arg0);
extern void cannon_boss_update_targeting(void *object);
extern void cannon_boss_scale_damage(void *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern s32 moby_handle_hit(void *p);
extern void moby_update_tint(void *, s32);
extern void cheat_menu_change_value_level(f32);
extern s32 timer_tick(void *p);
extern s32 rand_below(s32);
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_set_state(u8 *object, u8 new_state, s32 param);
extern void moby_set_anim(void *, s32, s32, f32);
extern void recent_weapons_try_add_level(void *, s32, s32);
extern void frame_queue_push(s32 arg0);
extern void moby_damage_sphere(void *, u128, s32, f32, f32, f32, s32, s32, s32);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 *hero_pointers[];
extern s32 *hero_count_ptr;

typedef struct {
    u8 pad0[0x144];
    u8 *owner;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} CameraSlot;
extern CameraSlot cameras[];

/* Per-frame work of the boss before its state code: skips it once destroyed, else reacts to hits
   and the hero, now and then requests a taunt line, changes phase below 75% and 30% health, dies
   at 0 and takes over the camera slots. */
void cannon_boss_pre_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 f20;
    s32 a1;
    s32 i;
    if (cannon_boss_is_destroyed(moby)) {
        if (vars[0x458] != 0) {
            if (cannon_boss_update_has_target(moby) != 0) {
                boss_moby_reset(moby);
            }
        }
        return;
    }
    f20 = 0.0f;
    cannon_boss_scale_damage(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, f20);
    a1 = 1;
    if (*(f32 *)(hero_pointers[0] + 0x2E20) <= f20) {
        s32 b;
        if (multiplayer_match_mode != 0) {
            a1 = 0;
        } else {
            b = coop_campaign_active;
            if (b == 1 && *(f32 *)(hero_pointers[1] + 0x2E20) <= f20) a1 = 0;
            else if (multiplayer_match_mode != 0 || b != 1) a1 = 0;
        }
    }
    if (a1) {
        moby_handle_hit(moby);
    }
    moby_update_tint(moby, 0);
    cheat_menu_change_value_level(*(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284));
    f20 = *(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284);
    if (f20 > 0.25f) {
        if (timer_tick(vars + 0x544)) {
            *(s32 *)(vars + 0x544) = 0xA8C;
            switch (rand_below(4)) {
            case 0:
                message_request(0x2AE6, 0x43A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 1:
                message_request(0x2AE7, 0x43B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 2:
                message_request(0x2AE8, 0x43C, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 3:
                message_request(0x2AEC, 0x440, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            }
        }
    }
    if (*(s32 *)(vars + 0x54C) == 0) {
        if (f20 < 0.75f) {
            *(s32 *)(vars + 0x54C) = 1;
            moby_set_state(moby, 0xE, -1);
            if (moby[0x54] != 0x23) {
                moby_set_anim(moby, 0x23, 8, 0.0f);
            }
        }
    }
    if (*(s32 *)(vars + 0x54C) == 1) {
        if (f20 < 0.3f) {
            *(s32 *)(vars + 0x54C) = 2;
            moby_set_state(moby, 0xE, -1);
            if (moby[0x54] != 0x23) {
                moby_set_anim(moby, 0x23, 8, 0.0f);
            }
        }
    }
    if (*(f32 *)(vars + 0x280) <= 0.0f) {
        if (moby[0x54] != 0x21) {
            moby_set_anim(moby, 0x21, 10, 0.0f);
        }
        moby_set_state(moby, 0x17, -1);
        return;
    }
    recent_weapons_try_add_level(moby, 5, -1);
    cannon_boss_update_targeting(moby);
    frame_queue_push((s32)moby);
    for (i = 0; i < *hero_count_ptr; i++) {
        CameraSlot *e = &cameras[i];
        if (e->owner == NULL) {
            e->owner = moby;
            e->x148 = 0;
        }
    }
    moby_damage_sphere(moby, *(u128 *)(moby + 0x10), 0x400000, 3.0f, 1.0f, 1.0f, 0, 1, 0);
    vars[0x482] = 0;
}
