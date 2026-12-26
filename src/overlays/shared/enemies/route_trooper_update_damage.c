#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x3C];
    u8 *target;
    u8 pad40[0];
} HitRecord;
extern HitRecord hit_records[];
extern s32 route_trooper_is_destroyed(void *);
extern s32 route_trooper_update_has_target(void *);
extern s32 route_trooper_reset(void *);
extern void route_trooper_spawn_bone_effect(void *);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 moby_handle_hit(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_update_tint(u8 *, u8 *);
extern void moby_break_into_pieces(u8 *, s32, u128, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern u8 moby_get_jump_state(void *);
extern void moby_set_state(void *, s32, s32);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern void target_list_update(void *);
extern void frame_queue_push(void *);
extern void route_trooper_try_route(void *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern s32 timer_tick_short(s16 *);

/* Updates one object each frame: deaths, hits, the two low-health warning effects and its timers. */
void route_trooper_update_damage(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    u8 *target;
    u8 *hit;
    f32 before;
    s32 same;

    if (route_trooper_is_destroyed(obj)) {
        if (vars[0x458] && vars[0x45A] && route_trooper_update_has_target(obj)) {
            route_trooper_reset(obj);
            route_trooper_spawn_bone_effect(obj);
        }
        return;
    }
    target = *(u8 **)(vars + 0x674);
    if (target && (target[0x20] == 0xFE ? 1 : target[0x20] == 0xFD)) {
        *(u8 **)(vars + 0x674) = 0;
    }
    if (obj[0x2C] == 0xFF || (&hit_records[0] + obj[0x2C])->target != obj) {
        hit = 0;
    } else {
        hit = moby_damage_get(obj, 0x0FFFFFFF, 0);
    }
    before = *(f32 *)(vars + 0x280);
    moby_handle_hit(obj);
    if (before != *(f32 *)(vars + 0x280) && *(f32 *)(vars + 0x280) > 0.0f) {
        same = 0;
        if (hit && hit[0x28] == 9 && *(s32 *)(hit + 0x20)) {
            same = *(s32 *)(vars + 0x674) == *(s32 *)(hit + 0x20);
            *(s32 *)(vars + 0x674) = *(s32 *)(hit + 0x20);
        } else {
            *(s32 *)(vars + 0x674) = 0;
        }
        if (!same) {
            sound_play_moby(0x19, 0, obj);
            sound_play_moby(0x23, 0, obj);
        }
    }
    moby_update_tint(obj, NULL);
    if (*(f32 *)(vars + 0x280) < *(s32 *)(vars + 0x284) * 0.5f && (*(u16 *)(obj + 0x74) & 3)) {
        /* FAKEMATCH: one variable for the new flags and then for the kind of the effect; the block below has the plain form. It makes
         * the 3 depend on the store of the flags, so sched1 keeps that store in front of it, as on the disc. */
        s32 value;

        *(u16 *)(obj + 0x74) &= ~3;
        value = *(u16 *)(obj + 0x74) | 0x18;
        *(u16 *)(obj + 0x74) = value;
        value = 3;
        moby_break_into_pieces(obj, value, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
    }
    if (*(f32 *)(vars + 0x280) < *(s32 *)(vars + 0x284) * 0.25f && (*(u16 *)(obj + 0x74) & 4)) {
        *(u16 *)(obj + 0x74) &= ~4;
        *(u16 *)(obj + 0x74) |= 0x20;
        moby_break_into_pieces(obj, 4, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
    }
    if ((u32)(obj[0x69] - 7) > 1 && moby_get_jump_state(obj)) {
        *(s32 *)(vars + 0x50) &= ~0x40;
        moby_set_state(obj, 0x19, 7);
    }
    recent_weapons_try_add_level(obj, 5, -1);
    target_list_update(obj);
    frame_queue_push(obj);
    route_trooper_try_route(obj);
    vars[0x482] = 0;
    moby_set_far_drawing(obj, 32.0f, -1.0f, 0.0f);
    if (!vars[0x682] && *(s32 *)(vars + 0x140)) {
        *(vu0_q *)(vars + 0x610) = *(vu0_q *)(obj + 0x10);
        vars[0x682] = 1;
    }
    timer_tick_short((s16 *)(vars + 0x67C));
}
