/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
} ObjVt;

typedef struct {
    u8 pad0[0x14];
    ObjVt *f14;
} Obj510;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x23 - 0x20];
    u8 alpha;
    MobyClass *class_data;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u16 f74;
    u8 pad76[0xB8 - 0x76];
    Moby *parent;
    s16 class_id;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
    u8 pad1A4[0x1D4 - 0x1A4];
    s32 f1D4;
} HeroPad;

typedef struct {
    s32 w;
    u8 pad4[0xC];
} Timer16;

struct Hero {
    u8 pad0[0x14];
    HeroMethods * methods;
    u8 pad18[0x8];
    vu0_q basis[4];
    u8 pad60[0x40];
    vu0_q position;
    u8 padB0[0x30];
    vu0_q fE0;
    vu0_q fF0;
    u8 pad100[0x10];
    vu0_q f110;
    u8 pad120[0x10];
    vu0_q velocity;
    u8 pad140[0x10];
    vu0_q motion;
    u8 pad160[0x50];
    f32 speed;
    u8 pad1B4[0x10];
    f32 f1C4;
    u8 pad1C8[0x18];
    vu0_q hit_position;
    u8 pad1F0[0x1C];
    Moby * hit_moby;
    u8 pad210[0x70];
    vu0_q ground_position;
    u8 pad290[0x3C];
    f32 height_above_ground;
    u8 pad2D0[0x1C];
    Moby * f2EC;
    s32 f2F0;
    u8 pad2F4[0xA];
    s16 airborne_frames;
    u8 pad300[0x70];
    s32 state_frames;
    s32 f374;
    s32 f378;
    s32 f37C;
    s32 f380;
    s32 stick_idle_frames;
    s16 ledge_grab_cooldown;
    s16 f38A;
    s32 anim_layer_frames;
    s32 size_change_timer;
    s32 f394;
    s32 f398;
    s16 f39C;
    s16 piece_collision_skip_timer;
    s16 no_collision_timer;
    s16 f3A2;
    u8 pad3A4[0x2];
    s16 f3A6;
    s16 f3A8;
    s16 swingshot_block_timer;
    s16 f3AC;
    s16 f3AE;
    s16 f3B0;
    u8 pad3B2[0x2];
    s32 frames_since_aim;
    s16 item_switch_cooldown;
    s16 input_lock_timer;
    s16 f3BC;
    s16 rumble_hold_timer;
    s16 airborne_stuck_frames;
    s16 swing_cooldown;
    s16 f3C4;
    s16 f3C6;
    s16 f3C8;
    s16 idle_event_cooldown;
    s16 f3CC;
    s16 f3CE;
    s16 edge_guard_timer;
    s16 f3D2;
    s16 f3D4;
    s16 f3D6;
    s16 f3D8;
    s16 hit_pause_timer;
    u8 pad3DC[0x4];
    s16 f3E0;
    s16 platform_turn_block_timer;
    u8 pad3E4[0x4];
    s32 vehicle_hit_cooldown;
    f32 weapon_cooldown;
    s32 alive_frames;
    s32 f3F4;
    u8 pad3F8[0x6];
    s16 f3FE;
    u8 pad400[0x2];
    s16 f402;
    s16 f404;
    s16 f406;
    s16 shield_timer;
    s16 damage_boost_timer;
    u8 pad40C[0x4];
    s16 reveal_timer;
    s16 burn_timer;
    u8 pad414[0x4];
    s16 f418;
    u8 pad41A[0x2];
    s16 f41C;
    s16 explode_timer;
    s16 invulnerable_timer;
    s16 hit_immunity_timer;
    u8 pad424[0x1D0];
    s16 strafe_held;
    u8 pad5F6[0x14EA];
    s32 view_mode;
    u8 pad1AE4[0xAE0];
    f32 time_step;
    u8 pad25C8[0x4];
    s32 state;
    u8 pad25D0[0x4];
    s32 state_type;
    u8 pad25D8[0x81];
    u8 gravity_mode;
    u8 anim_layer_active;
    u8 pad265B[0x8];
    u8 weapons_disabled;
    u8 pad2664[0x9];
    u8 is_local;
    u8 pad266E[0x4];
    u8 probes_disabled;
    u8 pad2673[0x7D];
    vu0_q position_history[32];
    u8 pad28F0[0x388];
    s32 position_history_index;
    s32 position_history_count;
    u8 pad2C80[0x104];
    Timer16 idle_event_cooldowns[4];
    u8 pad2DC4[0x5C];
    f32 health;
    f32 pickup_radius;
    f32 pickup_height;
    u8 pad2E2C[0x28];
    s16 dash_cooldown;
    u8 pad2E56[0x80];
    u8 f2ED6;
    u8 pad2ED7[0x9];
    s32 f2EE0;
    u8 pad2EE4[0xC];
    Moby * moby;
    u8 pad2EF4[0xC];
    HeroPad * pad;
    u8 pad2F04[0xC];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x34];
    Moby * last_vehicle_moby;
    u8 pad2F50[0x60];
    f32 damage_multiplier;
    s32 f2FB4;
    u8 f2FB8;
    u8 pad2FB9[0x7];
    f32 speed_scale;
    u8 f2FC4;
    u8 pad2FC5[0x4];
    u8 f2FC9;
    u8 f2FCA;
};

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x1E - 0x14];
    u8 multiplier_level;
} PlayerProgress;

typedef struct {
    u8 pad0[0x32];
    s8 f32;
    u8 pad33[1];
    s8 f34;
    s8 f35;
} MatchRules;

typedef struct {
    u8 pad0[0x2F00];
    s32 f2F00;
} Player343;

typedef struct {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[4];
    Hero *driver;
    u8 pad2BC[0x2F0 - 0x2BC];
    f32 speed;
} Vehicle;

typedef struct {
    s32 (*f0)(Moby *, Moby *, Hero *);
    u8 pad4[0x14 - 4];
    f32 f14;
    f32 f18;
    u8 pad1C[0x88 - 0x1C];
    Vehicle *(*f88)(Moby *);
} VehicleMethods;

extern s32 is_multiplayer;
extern s32 is_offline_arena_level;
extern s32 game_state_l00;
typedef struct { s32 v; } Word;
extern Word game_frame_count_l00;
typedef struct { f32 rate; } Rate;
extern Rate seconds_per_frame_l00;
extern MatchRules *match_rules_l00;
typedef struct { u8 pad0[4]; u8 f4; u8 pad5[3]; } Flags;
extern Flags D_L00_0021DEC0;
extern s32 streamed_bank_state_full_l00[];
extern PlayerProgress player_progress_l00;
typedef struct { u8 pad0[0xA8]; u8 fA8[8]; } GameSettings;
extern GameSettings game_settings_l00;
extern Player343 *hero_by_player[];
extern s32 D_221280;
extern s32 D_L00_00222390;
typedef struct { u16 v; } Bits;
Bits hero_moby_default_mode_bits = {0x1002};
Moby *D_L00_00220580 = 0;
s32 juggernaut_marker_sound_handle = -1;

extern void hero_update_tilt(Hero *);
extern void moby_set_skin_bits(Moby *, s32);
extern void hud_multiplier_set_level(s32, s32);
extern void streamed_texture_bank_switch(s32);
extern s32 pad_pressed_within(s32, s32, void *, s32);
extern void xp_bar_refresh(Hero *);
extern s32 pad_buttons_latest(s32);
extern void ui_player_set_lock_owner_default_mp_menu(s32, s32);
extern void ui_player_set_weapon_override_level(s32, s32);
extern s32 timer_tick_short(s16 *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_seconds(f32 *);
extern s32 pad_button_remap_for_player(s32, s32);
extern void sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern void hero_explode(Hero *);
extern void moby_emit_burn_effects(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern void hero_hide_weapons(Hero *);
extern void hero_show_weapons(Hero *);
extern void hero_queue_effects_draw(Hero *);
extern void hero_queue_overlay_draw(Hero *);
extern void hero_queue_name_tag_draw(Hero *);
extern void sound_keep_playing_on_moby(s32 *, Moby *, s32);
extern Obj510 *moby_resolve_from_parents(Moby *);
extern VehicleMethods *class_vtable_get_pal(s32, s32, s32);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern vu0_q moby_inverse_rotate_vector(Moby *, vu0_q, s32);
extern void hero_cancel_speed_along_line(Hero *, Moby *, f32);
extern void message_request_once_pal(s32, s32, s32);
extern s32 hero_get_held_weapon_id(Hero *);
extern f32 hero_get_point_height(Hero *, vu0_q *);
extern s32 func_L00_005A1078(void);
extern void hero_kill(Hero *, s32);
extern void hero_push_off_contact(Hero *);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);

typedef struct { u8 f; } Flag;

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ f32 scaled(f32 rate, f32 value, f32 step) {
    return rate * value * step;
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 times(f32 a, f32 b) {
    return a * b;
}

/* Length of a vector. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones, sum, root;

    ones = vu0_ones();
    sum = vu0_sum_xyz(vu0_square(v), ones);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* a - b, with b read first. */
static __inline__ vu0_q sub_from(vu0_q b, vu0_q a) {
    return vu0_sub_xyz(a, b);
}

/* Length of a vector, summed in its square. */
static __inline__ f32 length_sum(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones, sum, root;

    ones = vu0_ones();
    sum = vu0_reduce_xyz(vu0_square(v), ones);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* Whether the player on this machine drives the hero in a multiplayer game. */
static __inline__ s32 is_local(Hero *hero) {
    s32 r = 0;
    if (is_multiplayer == 1 && (u8)match_rules_l00->f32 != 0 && hero->team == 1) {
        r = 1;
    }
    return r;
}

/* Runs the hero's per-frame upkeep: counts down his timers, keeps his view and attachments up to date and watches for being stuck. */
void hero_update_upkeep(Hero *hero) {
    s32 press0;
    s32 press1;
    s32 i;

    if (hero->probes_disabled == 0) {
        hero_update_tilt(hero);
    }
    if (is_multiplayer != 1) {
        hero->moby->scale = hero->moby->class_data->scale * 1.2f;
        if (hero->f418 != 0) {
            hero->moby->f74 = 0;
            hero->moby->f74 |= 0xFFE;
        } else {
            hero->moby->f74 = 0;
            hero->moby->f74 |= hero_moby_default_mode_bits.v;
        }
        if (hero->player_index == 0) {
            hero->team = 1;
        }
        moby_set_skin_bits(hero->moby, hero->team);
        if (player_progress_l00.multiplier_level + 1 >= 2) {
            hud_multiplier_set_level(hero->methods->f4C(hero), player_progress_l00.multiplier_level + 1);
        }
        if (D_L00_0021DEC0.f4 != 0 && streamed_bank_state_full_l00[0] != 0x10) {
            streamed_texture_bank_switch(0x10);
            hero->f2FCA = 1;
        }
        if (D_L00_0021DEC0.f4 == 0 && streamed_bank_state_full_l00[0] == 0x10) {
            streamed_texture_bank_switch(player_progress_l00.f12);
            hero->f2FCA = 0;
        }
    }
    if (is_multiplayer == 0 && is_offline_arena_level == 1 && hero->f2FB8 != 0) {
        if (pad_pressed_within(0x200, 0x19, &press0, hero_by_player[0]->f2F00) != 0
            && pad_pressed_within(0x200, 0x19, &press1, hero_by_player[1]->f2F00) != 0) {
            hero->damage_boost_timer = 0x5DC;
            hero->damage_multiplier = 4.0f;
            xp_bar_refresh(hero);
        } else if (pad_pressed_within(0x400, 0x19, &press0, hero_by_player[0]->f2F00) != 0
            && pad_pressed_within(0x400, 0x19, &press1, hero_by_player[1]->f2F00) != 0) {
            hero->shield_timer = 0x5DC;
            hero->f2FB4 = 3;
            xp_bar_refresh(hero);
        }
    }
    hero->state_frames += hero->time_step;
    hero->f374 += hero->time_step;
    hero->f378 += hero->time_step;
    hero->f37C += hero->time_step;
    if (hero->f2EE0 != 0) {
        s32 bit = 1;
        if (game_settings_l00.fA8[hero->player_index] != 0) {
        } else {
            bit = 4;
        }
        if (!(pad_buttons_latest((s32)hero->pad) & bit) || hero->state == 2) {
            timer_tick_pal(&hero->f2EE0);
        } else if (hero->is_local != 0) {
            hero->f2EE0 = 4;
            ui_player_set_lock_owner_default_mp_menu(hero->methods->f4C(hero), 4);
        }
    }
    timer_tick_short(&hero->input_lock_timer);
    timer_tick_short(&hero->item_switch_cooldown);
    timer_tick_short(&hero->f39C);
    timer_tick_short(&hero->f38A);
    timer_tick_short(&hero->f3B0);
    timer_tick_short(&hero->f3C4);
    timer_tick_short(&hero->f3C6);
    timer_tick_pal(&hero->f398);
    timer_tick_short(&hero->f3A8);
    timer_tick_short(&hero->ledge_grab_cooldown);
    timer_tick_short(&hero->swing_cooldown);
    timer_tick_short(&hero->no_collision_timer);
    if (hero->weapon_cooldown < 0.015f) {
        hero->weapon_cooldown = 0.0f;
    }
    timer_tick_seconds(&hero->weapon_cooldown);
    timer_tick_short(&hero->f3BC);
    timer_tick_short(&hero->idle_event_cooldown);
    timer_tick_short(&hero->f3D2);
    timer_tick_short(&hero->f3A6);
    timer_tick_short(&hero->f3CC);
    timer_tick_short(&hero->edge_guard_timer);
    timer_tick_short(&hero->swingshot_block_timer);
    timer_tick_short(&hero->f3C8);
    timer_tick_short(&hero->f3A2);
    timer_tick_short(&hero->f3D4);
    timer_tick_short(&hero->rumble_hold_timer);
    timer_tick_short(&hero->f3D6);
    timer_tick_short(&hero->f3D8);
    timer_tick_short(&hero->hit_pause_timer);
    timer_tick_short(&hero->f3AE);
    timer_tick_short(&hero->piece_collision_skip_timer);
    timer_tick_short(&hero->f3E0);
    timer_tick_short(&hero->f3AC);
    timer_tick_short(&hero->platform_turn_block_timer);
    timer_tick_pal(&hero->f3F4);
    timer_tick_pal(&hero->vehicle_hit_cooldown);
    timer_tick_short(&hero->f3FE);
    timer_tick_short(&hero->f402);
    timer_tick_short(&hero->f404);
    timer_tick_short(&hero->f406);
    timer_tick_short(&hero->burn_timer);
    timer_tick_pal(&hero->size_change_timer);
    timer_tick_pal(&hero->f394);
    timer_tick_short(&hero->f418);
    timer_tick_short(&hero->dash_cooldown);
    timer_tick_short(&hero->f41C);
    if (hero->explode_timer != 0) {
        if (is_multiplayer == 1 && hero->explode_timer == 0x19) {
            sound_play_class_on_moby_pal(0x3C, 0, hero->moby, 0x251C);
        }
        if (timer_tick_short(&hero->explode_timer) != 0) {
            hero_explode(hero);
        }
    }
    timer_tick_short(&hero->invulnerable_timer);
    timer_tick_short(&hero->hit_immunity_timer);
    if (is_multiplayer == 1 && hero->anim_layer_active != 0 && hero->hit_immunity_timer != 0) {
        hero->hit_immunity_timer = 0;
    }
    if (hero->f2FC4 != 0 && hero->state_type != 0xF) {
        ui_player_set_weapon_override_level(hero->methods->f4C(hero), 0);
        hero->f2FC4 = 0;
    }
    if (hero->state == 0x66 || hero->state == 0x64) {
        hero->f404 = 0x15;
    }
    if (is_multiplayer == 0 && is_offline_arena_level == 0 && hero->size_change_timer == 0) {
        hero->speed_scale = 1.0f;
        if (D_L00_0021DEC0.f4 != 0) {
            hero->speed_scale = 1.2f;
        }
    }
    if (hero->burn_timer != 0) {
        moby_emit_burn_effects(&D_221280, hero->moby, *(vu0_q *)&D_L00_00222390, 0xFFFF, 1.0f, 0, 0);
    }
    if (timer_tick_short(&hero->shield_timer) != 0) {
        hero->f2FB4 = 0;
    }
    if (timer_tick_short(&hero->damage_boost_timer) != 0) {
        hero->damage_multiplier = 1.0f;
    }
    if (hero->state_type != 0x14 && hero->state != 0x7A) {
        hero->alive_frames += hero->time_step;
    } else {
        hero->alive_frames = 0;
    }
    if (game_state_l00 == 2) {
        hero_hide_weapons(hero);
        hero->f2FC9 = 1;
        hero->weapons_disabled = 1;
    }
    if (hero->f2FC9 != 0 && game_state_l00 != 2) {
        hero->f2FC9 = 0;
        hero->weapons_disabled = 0;
        hero_show_weapons(hero);
    }
    hero_queue_effects_draw(hero);
    if (is_multiplayer == 1) {
        Flag hit;

        hit.f = 0;
        if (hero->hit_moby != 0 && hero->hit_moby->class_id == 0x1099 && vu0_lane_z(hero->hit_moby->position) < vu0_lane_z(hero->position)) {
            hit.f = hero->state != 7;
        }
        if (hit.f) {
            hero->methods->f3C(hero, 7, 1, 0, 1);
        }
        if (match_rules_l00->f32 != 0) {
            if (hero->team == 1 && hero->f2ED6 == 0) {
                hero_queue_overlay_draw(hero);
                if (D_L00_00220580 != 0) {
                    D_L00_00220580->position = hero->moby->position;
                }
            }
            if (D_L00_00220580 != 0) {
                sound_keep_playing_on_moby(&juggernaut_marker_sound_handle, D_L00_00220580, 1);
            }
        }
        hero_queue_name_tag_draw(hero);
        if ((u8)match_rules_l00->f32 != 0 && hero->team == 1) {
            if (match_rules_l00->f34 != 0) {
                f32 speed;
                s32 floor;
                s32 minimum;
                s32 level;

                speed = ratio(length_xyz(hero->motion), 0.16000001f);
                floor = 0xF;
                minimum = 0;
                if (hero->is_local != 0) {
                    minimum = floor;
                }
                level = speed * speed * 64.0f;
                if (speed > 0.01f && match_rules_l00->f35 == 0) {
                    if (level <= 7) {
                        level = 8;
                    }
                } else {
                    level = minimum;
                }
                if (level >= 0x81) {
                    level = 0x80;
                }
                if (hero->moby->alpha < level) {
                    hero->moby->alpha = level;
                    hero->reveal_timer = (s32)times(level * 0.0078125f, 150.0f);
                } else {
                    timer_tick_short(&hero->reveal_timer);
                    level = ratio(hero->reveal_timer, 150.0f) * 128.0f;
                    if (speed > 0.01f && match_rules_l00->f35 == 0) {
                        if (level <= 7) {
                            level = 8;
                        }
                    } else {
                        if (level <= minimum) {
                            level = minimum;
                        }
                    }
                    if (level >= 0x81) {
                        level = 0x80;
                    }
                    hero->moby->alpha = level;
                }
            } else {
                hero->moby->alpha = 0x80;
            }
        }
    }
    if (hero->anim_layer_active != 0) {
        hero->anim_layer_frames += hero->time_step;
    } else {
        hero->anim_layer_frames = 0;
    }
    if (!(hero->pad->f1A0 & pad_button_remap_for_player(4, hero->player_index))) {
        hero->f3CE = 0;
    }
    if (hero->pad->f1D4 != 0) {
        hero->f380 = 0;
        hero->stick_idle_frames += hero->time_step;
    } else {
        hero->stick_idle_frames = 0;
        hero->f380 += hero->time_step;
    }
    if (hero->hit_moby != 0 && (hero->vehicle_hit_cooldown == 0 || hero->last_vehicle_moby != hero->hit_moby)) {
        if (hero->hit_moby->class_id == 0x205E) {
            Moby *target;
            Obj510 *obj;
            VehicleMethods *hook;

            if (hero->state == 0x37) {
                hero->methods->f3C(hero, 0x16, 1, 0, 1);
            }
            target = hero->hit_moby->parent;
            obj = moby_resolve_from_parents(target);
            if (is_multiplayer == 1 && (hero->vehicle_hit_cooldown == 0 || hero->last_vehicle_moby != target)
                && (obj == 0 || obj->f14->f1C(obj, hero->team) == 0)) {
                hook = class_vtable_get_pal(target->class_id, 0, 0x48);
                if (hook != 0 && hook->f0(target, hero->hit_moby, hero) != 0) {
                    Vehicle *veh;
                    Moby *what;
                    vu0_q dir;

                    dir = vu0_set_z(vu0_sub_xyz(hero->position, target->position), vu0_const_x(0));
                    dir = vu0_resize_at(&dir, scaled(seconds_per_frame_l00.rate, 10.0f, hero->time_step));
                    dir = vu0_set_z(dir, vu0_float_x(scaled(seconds_per_frame_l00.rate, 4.0f, hero->time_step)));
                    veh = class_vtable_get_pal(target->class_id, 6, 0xD0)->f88(target);
                    what = veh->moby;
                    if (veh->driver != 0) {
                        what = veh->driver->moby;
                    }
                    if (is_multiplayer == 1 && (u8)match_rules_l00->f32 != 0 && hero->team == is_multiplayer) {
                        moby_damage_queue_hit_pal(hero->moby, what, 50.0f, 1, hero->hit_position, dir);
                    } else if (hero->f2F0 >= 9 && hero->f2EC != hero->hit_moby && hero->f2EC != target) {
                        hero->no_collision_timer = 2;
                        moby_damage_queue_hit_pal(hero->moby, what, 1000.0f, 8, hero->hit_position, dir);
                    } else {
                        moby_damage_queue_hit_pal(hero->moby, what, 5.0f, 1, hero->hit_position, dir);
                    }
                }
            }
        } else {
            VehicleMethods *hook;
            Obj510 *obj;

            hook = class_vtable_get_pal(hero->hit_moby->class_id, 6, 0xD0);
            if (hook != 0) {
                if (hero->state == 0x37) {
                    hero->methods->f3C(hero, 0x16, 1, 0, 1);
                }
                obj = moby_resolve_from_parents(hero->hit_moby);
                if (is_multiplayer == 1 && (obj == 0 || obj->f14->f1C(obj, hero->team) == 0)) {
                    if (hook->f14 > 0.0f) {
                        Moby *target = hero->hit_moby;
                        Vehicle *veh = hook->f88(target);
                        f32 speed = veh != 0 ? fabs_asm(veh->speed) : 0.0f;
                        if (hook->f14 < speed) {
                            vu0_q side;
                            vu0_q dir;
                            Moby *what;
                            s32 mine;
                            f32 amount;

                            side = moby_inverse_rotate_vector(target, sub_from(target->position, hero->position), 0);
                            if (vec_y(side) < 0.0f) {
                                side = copy_xyz(side, vu0_pack(vu0_pair_const(0, 0xBF800000), vu0_pair_const(0, 0)));
                            } else {
                                side = copy_xyz(side, vu0_pack(vu0_pair_const(0, 0x3F800000), vu0_pair_const(0, 0)));
                            }
                            side = vu0_turn_self(side, target->basis);
                            side = vu0_resize_at(&side, scaled(seconds_per_frame_l00.rate, 10.0f, hero->time_step));
                            dir = side;
                            dir = vu0_set_z(dir, vu0_float_x(scaled(seconds_per_frame_l00.rate, 4.0f, hero->time_step)));
                            what = veh->moby;
                            if (veh->driver != 0) {
                                what = veh->driver->moby;
                            }
                            mine = is_local(hero);
                            if (mine == 0) {
                                if (hero->f2F0 >= 9 && hero->f2EC != target) {
                                    hero->no_collision_timer = 2;
                                    moby_damage_queue_hit_pal(hero->moby, what, 1000.0f, 8, hero->hit_position, dir);
                                } else {
                                    amount = MIN(speed / hook->f18, 1.0f) * 4.0f + 2.0f;
                                    moby_damage_queue_hit_pal(hero->moby, what, amount, 1, hero->hit_position, dir);
                                    if (amount < hero->health) {
                                        hero_cancel_speed_along_line(hero, hero->hit_moby, 1.01f);
                                    }
                                }
                            } else {
                                amount = MIN(speed / hook->f18, 1.0f) * 25.0f + 10.0f;
                                moby_damage_queue_hit_pal(hero->moby, what, amount, 1, hero->hit_position, dir);
                                hero_cancel_speed_along_line(hero, hero->hit_moby, 1.25f);
                            }
                        }
                    }
                } else if (obj != 0 && obj->f14->f1C(obj, hero->team) != 0) {
                    hero_cancel_speed_along_line(hero, hero->hit_moby, 1.01f);
                }
            }
        }
    }
    if (is_multiplayer == 1 && hero->is_local != 0 && hero->gravity_mode == is_multiplayer) {
        message_request_once_pal(0x2994, 0x30B, 2);
    }
    if (hero->gravity_mode != 0 && hero->state_type == 0 && hero->f2F0 != 0) {
        f32 limit = scaled(seconds_per_frame_l00.rate, 0.1f, hero->time_step);
        if (hero->speed < limit && hero->f1C4 < limit) {
            hero->position = hero->f110;
        }
    }
    if ((hero->strafe_held != 0
         || (hero->view_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)hero->pad) != 0
             && hero_get_held_weapon_id(hero) != 1 && hero_get_held_weapon_id(hero) != 0xF))
        && hero->state != 0x10) {
        hero->frames_since_aim = 0;
    } else {
        hero->frames_since_aim += hero->time_step;
    }
    for (i = 0; i < 4; i++) {
        timer_tick_pal(&hero->idle_event_cooldowns[i].w);
    }
    if (hero->state != 0x31 && hero->state != 0x18 && hero->state != 0x19 && hero->state != 0x1A
        && hero->airborne_frames != 0 && hero_get_point_height(hero, &hero->velocity) < -0.0001f) {
        if (hero->position_history_count == 0x20 && func_L00_005A1078() == 0) {
            vu0_q sum;
            vu0_q step;
            s32 count = 8;
            s32 j;
            s32 near;

            sum = vu0_zero();
            for (j = 0; j < count; j++) {
                s32 a = (hero->position_history_index - j + 31) % 32;
                s32 b = (hero->position_history_index - j + 30) % 32;
                step = sub_from(((vu0_q *)hero)[b + 0x26F], ((vu0_q *)hero)[a + 0x26F]);
                sum = vu0_add_xyz(sum, step);
            }
            sum = vu0_scale_xyz(sum, vu0_float_x(1.0f / count));
            near = length_sum(sum) < seconds_per_frame_l00.rate * hero->time_step;
            if ((u8)near) {
                hero->airborne_stuck_frames++;
            } else {
                hero->airborne_stuck_frames = 0;
            }
        }
    } else {
        hero->airborne_stuck_frames = 0;
    }
    if ((hero->state == 0x78 || hero->state_type == 2 || hero->state_type == 4) && hero->airborne_stuck_frames >= 0xC9 && hero->is_local != 0) {
        hero_kill(hero, 0);
    }
    hero_push_off_contact(hero);
    {
        vu0_q p[1];

        hero->fF0 = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F333333, 0));
        p[0] = vu0_turn4(hero->fF0, hero->basis);
        hero->fF0 = p[0];
        hero->fF0 = vu0_add_xyz(hero->fF0, hero->position);
    }
    if ((game_frame_count_l00.v & 3) == 0) {
        hero->pickup_radius = 10.625f;
        hero->pickup_height = 5.625f;
    }
    if (hero->f41C != 0) {
        hero->pickup_radius = 127.5f;
        hero->pickup_height = 67.5f;
    }
    if (hero->height_above_ground < 4.0f) {
        hero->fE0 = hero->ground_position;
        hero_apply_gravity(hero, &hero->fE0, &hero->fE0, -0.6f);
    } else {
        hero->fE0 = hero->fF0;
    }
    if (vu0_lane_z(hero->position) < 1.0f) {
        hero->methods->f3C(hero, 0x76, 1, 0, 1);
        hero_kill(hero, 0);
    }
}
