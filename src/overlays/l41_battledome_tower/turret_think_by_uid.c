/* cflags: -mvu0-use-vf0-vf2 -ffast-math -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hit { u8 pad0[0x20]; u8 *source_moby; } Hit;
typedef struct Vt { u8 pad0[0x1C]; s32 (*f1C)(void *, s32); } Vt;
typedef struct Owner { u8 pad0[0x14]; Vt *vt; } Owner;
typedef struct Target { s32 w0; s32 w4; } Target;
typedef struct Slot { u8 pad0[0x3C]; u8 *owner; } Slot;

extern s32 game_frame_count;
extern s32 null_guber_uid;
extern s32 level_game_time[];
extern vu0_q zero_vector;
extern Slot damage_queue[];

extern s32 rand_below(s32);
extern s32 capture_point_event0_pending(u8 *);
extern s32 obj_name_get_digest(u8 *);
extern s32 turret_find_enemy_uid(u8 *, s32);
extern void weapon_pickup_send_taken(u8 *, s32);
extern void gfx_put_draw_env_level(u8 *, void *);
extern Hit *moby_damage_get(u8 *, s32, s32);
extern void moby_resolve_hit_damage(u8 *, void *, Hit *);
extern Owner *moby_resolve_from_parents(void *);
extern void moby_flash_hit_tint(u8 *, void *);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 explosion_spawn(vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_break_into_pieces(u8 *, s32, vu0_q, f32, f32, f32, f32, u8, s32, f32, f32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, u8 *);
extern s32 sound_set_offset(s16, const vu0_q *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 capture_point_event1_pending(u8 *);
extern void turret_event_send_destroyed(u8 *);

/* Turret think: now and then picks or re-checks a target, applies pending damage and explodes at zero health. */
s32 turret_think_by_uid(u8 *moby, s32 skip) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 next;
    Hit *hit;
    f32 damage[4];
    Target *target = (Target *)(vars + 0x200);

    if (skip == 0) {
        if (target->w4 != 0) return 0;
        if (game_frame_count > *(s32 *)(vars + 0x210) && (game_frame_count & 7) == (((s32)moby >> 8) & 7)) {
            next = rand_below(0xF) + 0x1E;
            *(s32 *)(vars + 0x210) = game_frame_count + next;
            if (capture_point_event0_pending(moby) == 0) {
                if (*(s32 *)(vars + 0x200) != null_guber_uid) {
                    next = obj_name_get_digest(moby);
                    if (next != *(s32 *)(vars + 0x200)) weapon_pickup_send_taken(moby, next);
                } else {
                    next = turret_find_enemy_uid(moby, 0);
                    if (next != *(s32 *)(vars + 0x200)) weapon_pickup_send_taken(moby, next);
                }
            }
        }
        if (moby[0x20] == 0) return 0;
        gfx_put_draw_env_level(moby, vars + 0x1F0);
        if (moby[0x2C] == 0xFF || ((Slot *)damage_queue + moby[0x2C])->owner != moby) hit = 0;
        else hit = moby_damage_get(moby, 0x800, 0);
        moby_resolve_hit_damage(moby, damage, hit);
        if (hit == 0) return 0;
        if (hit->source_moby != 0) {
            if (*(f32 *)(vars + 0x50) != 0.0f) {
                Owner *h = moby_resolve_from_parents(hit->source_moby);
                if (h != 0 && *(s32 *)(vars + 0x21C) != -2 && h->vt->f1C(h, *(s32 *)(vars + 0x21C)) == 0) {
                    f32 f = *(f32 *)(vars + 0x50) - damage[0];
                    *(f32 *)(vars + 0x50) = f > 0.0f ? f : 0.0f;
                    moby_flash_hit_tint(moby, vars + 0x1F0);
                }
            }
            if (hit->source_moby != 0 && *(f32 *)(vars + 0x50) == 0.0f) {
                if (camera_test_sphere(vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_w_const(0x4060)), (f32)moby[0x30], 0) != -1) {
                    vu0_q offset;
                    s16 sound;
                    explosion_spawn(*(vu0_q *)(moby + 0x10), 1.0f, 0.0f, 0.0f, 2.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2,
                                  0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, zero_vector);
                    moby_break_into_pieces(moby, 0x7FF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, -1.0f, -1.0f, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
                    sound = sound_play_moby(5, 0, moby);
                    offset = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
                    sound_set_offset(sound, &offset);
                }
                moby_set_state(moby, 7, -1);
                *(s32 *)(vars + 0x240) = level_game_time[0];
                if (capture_point_event1_pending(moby) == 0) turret_event_send_destroyed(moby);
            }
        }
        moby[0x2C] = 0xFF;
    }
    return 0;
}
