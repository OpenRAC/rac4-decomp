/* cflags: -mvu0-use-vf0-vf6 -ffast-math @divpad -Wa,-mips4 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct { u8 f0; } TypeL;
typedef struct { char (*f0)[0x80]; } TypeH;
typedef struct { s32 f0; } TypeI;
typedef struct { f32 f0; } TypeJ;
typedef struct Moby Moby;
typedef union { vu0_q q; f32 f[4]; } Vec;
typedef struct {
    u8 pad0[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*get_player_index)(Hero *);
    s32 (*f50)(Hero *);
} HeroMethods;
typedef struct { u8 pad0[0x74]; s32 f74; } TypeAnim;
struct Moby {
    u8 pad0[0x23];
    u8 alpha;
    TypeAnim *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[6];
    u8 f3C;
    u8 pad3D[7];
    f32 anim_frame;
    s32 f48;
    u8 pad4C[8];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x66];
    s16 class_id;
    u8 fBE;
};
typedef struct { u8 pad0[0x1A0]; s32 held_buttons; s32 pressed_buttons; u8 pad1A8[0x18]; s32 f1C0; s32 f1C4; u8 pad1C8[0xC]; s32 f1D4; } HeroPad;
typedef struct {
    Moby *moby;
    Moby *second_moby;
    u8 pad8[8];
    s32 button_mask;
    u8 pad14[5];
    s8 f19;
    u8 f1A;
    u8 pad1B;
    u8 f1C;
    u8 pad1D[7];
    s32 f24;
    s32 item_id;
    u8 pad2C[0x24];
} HeroGadgetSlot;
typedef struct { s32 f0; s32 f4; f32 f8; s32 fC; } Type5;
typedef struct { s32 anim; s32 f4; s32 f8; s32 fC; s32 f10; s32 chain_start_frame; s32 f18; s32 f1C[4]; } HeroAttackTiming;
typedef struct { vu0_q position; vu0_q rotation; } RespawnPoint;
typedef struct { u8 pad0[0x18]; f32 f18; } Type8;
typedef struct { s32 pad0; struct { u8 pad0[0x44]; f32 f44; } *f4; } Type9;

/* vu0_ones, written here: the vector lives on the stack in the disc, behind three addresses that gcse saves with it. gcse
 * numbers them by a hash of the asm's text, file and line, and vu0.h's own line comes in front of the three. The spaces and
 * the line (62 to 98) keep the place. */
static __inline__ vu0_q ones_here(void) {
    vu0_q v;
    __asm__("vmaxw     %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

typedef struct { s32 f0; u8 pad4[0x18]; } TypeA;
typedef struct { u8 pad0[0xC]; f32 fC; u8 pad10[8]; f32 f18; } TypeB;
typedef struct { u8 pad0[0xA8]; u8 fA8[0x100]; } TypeC;
typedef struct { u8 pad0[0x30]; s16 f30; } TypeD;
typedef struct { u8 pad0[0x24]; s8 f24; } TypeE;
typedef struct { u8 pad0[0x18]; s32 f18; } TypeF;
typedef struct { u8 pad0[0x11]; u8 f11; } TypeG;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x8];
    vu0_q f20;
    u8 pad30[0x10];
    vu0_q f40;
    u8 pad50[0x50];
    Vec position;
    Vec rotation;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0x30];
    Vec velocity;
    u8 pad140[0x10];
    Vec f150;
    u8 pad160[0x40];
    vu0_q f1A0;
    f32 speed;
    f32 f1B4;
    u8 pad1B8[0x60];
    f32 wall_distance;
    u8 pad21C[0xA];
    u8 f226;
    u8 pad227[0xA5];
    f32 ground_distance;
    u8 pad2D0[0x14];
    f32 f2E4;
    s32 f2E8;
    s32 f2EC;
    s32 f2F0;
    u8 pad2F4[0x4];
    s16 f2F8;
    s16 f2FA;
    s16 f2FC;
    s16 airborne_frames;
    u8 pad300[0x70];
    s32 state_frames;
    u8 pad374[0x4];
    s32 f378;
    s32 f37C;
    u8 pad380[0x8];
    s16 ledge_grab_cooldown;
    s16 f38A;
    u8 pad38C[0x10];
    s16 f39C;
    u8 pad39E[0x14];
    s16 respawn_timer;
    u8 pad3B4[0x6];
    s16 input_lock_timer;
    s16 f3BC;
    u8 pad3BE[0x2];
    s16 airborne_stuck_frames;
    u8 pad3C2[0x2];
    s16 f3C4;
    u8 pad3C6[0x4];
    s16 idle_event_cooldown;
    u8 pad3CC[0x10];
    s16 f3DC;
    u8 pad3DE[0x1A];
    s16 f3F8;
    u8 pad3FA[0x2];
    s16 f3FC;
    s16 f3FE;
    u8 pad400[0x32];
    u8 f432;
    u8 pad433[0x2];
    u8 death_surface;
    u8 pad436[0x2];
    u8 f438;
    u8 pad439[0x2];
    u8 footstep_surface;
    u8 pad43C[0x4];
    Vec rail_position;
    u8 pad450[0x30];
    vu0_q next_rail_position;
    vu0_q rail_jump_target;
    s32 rail;
    s32 rail_point;
    f32 rail_t;
    s32 rail_found;
    s32 rail_off_frames;
    u8 pad4B4[0x8];
    f32 rail_yaw;
    f32 rail_pitch;
    s32 rail_loops;
    f32 rail_yaw_offset;
    u8 pad4CC[0x4];
    s32 is_switching_rail;
    s32 next_rail;
    s32 next_rail_point;
    f32 next_rail_t;
    s32 next_rail_loops;
    u8 pad4E4[0x4];
    s32 rail_switch_frames;
    u8 pad4EC[0xC];
    s32 f4F8;
    s16 f4FC;
    s16 rail_hit_pending;
    s32 rail_jump_queued;
    s32 rail_jump_targeted;
    f32 f508;
    u8 pad50C[0x2C];
    s32 rail_falling_frames;
    s16 rail_turn_direction;
    u8 pad53E[0x2E];
    s32 f56C;
    u8 pad570[0x84];
    s16 strafe_timer;
    s8 strafe_anim_enabled;
    u8 strafe_side;
    u8 pad5F8[0x48];
    f32 anim_speed;
    u8 pad644[0x4];
    s32 anim_flags;
    s32 f64C;
    u8 pad650[0x8];
    f32 anim_frame;
    u8 pad65C[0x36C];
    f32 f9C8;
    u8 pad9CC[0xA8];
    f32 fA74;
    f32 fA78;
    u8 padA7C[0xD04];
    f32 target_speed;
    f32 move_speed;
    u8 pad1788[0x18];
    f32 stick_angle;
    u8 pad17A4[0x4];
    f32 turn_angle;
    u8 pad17AC[0xA0];
    s16 attack_index;
    u8 pad184E[0x2];
    f32 leap_falling;
    u8 pad1854[0x11C];
    u8 camera_axes[0x10];
    u8 pad1980[0x160];
    s32 view_mode;
    u8 pad1AE4[0x18];
    f32 camera_height;
    u8 pad1B00[0x110];
    Vec scripted_walk_target;
    u8 pad1C20[0x10];
    s32 scripted_walk_kind;
    s32 teleport_pending;
    u8 pad1C38[0x10];
    s32 float_idle_delay;
    u8 pad1C4C[0x42];
    u8 walk_keep_gait;
    u8 pad1C8F[0x1];
    s32 walk_heading_held;
    u8 pad1C94[0xC];
    s32 jump_curve_start_frame;
    s32 jump_curve_end_frame;
    f32 jump_curve_start_anim_frame;
    u8 pad1CAC[0x4];
    s32 jump_curve_anim_end_frame;
    u8 pad1CB4[0x58];
    u8 jump_landed_frames;
    u8 jump_curve_active;
    u8 jump_falling;
    u8 jump_blocks_air_moves;
    u8 pad1D10[0x8];
    f32 jump_height;
    s16 takeoff_frames;
    s16 jump_frames_to_land;
    u8 pad1D20[0x18];
    f32 jump_rise_anim_frame;
    f32 jump_land_anim_frame;
    f32 jump_recover_anim_frame;
    u8 pad1D44[0x34];
    f32 jump_height_min;
    f32 jump_height_max;
    f32 jump_fall_height;
    f32 jump_anim_rate_scale;
    u8 pad1D88[0x2];
    s16 jump_max_frames;
    u8 pad1D8C[0x4];
    f32 jump_gravity;
    u8 pad1D94[0x2];
    s16 jump_glide_delay_frames;
    u8 pad1D98[0x2];
    s16 jump_fall_min_frames;
    u8 pad1D9C[0x2];
    u8 f1D9E;
    u8 jump_can_double;
    u8 pad1DA0[0x28];
    s32 ledge_found;
    u8 pad1DCC[0x38];
    s32 f1E04;
    u8 pad1E08[0x58];
    vu0_q push_velocity;
    u8 pad1E70[0x10];
    f32 fall_gravity;
    f32 coast_deceleration;
    u8 pad1E88[0x18];
    f32 grapple_pull_speed;
    u8 pad1EA4[0x8];
    f32 grapple_arrive_frames;
    u8 pad1EB0[0x60];
    Moby *gadget_target;
    u8 pad1F14[0x8];
    s32 f1F1C;
    u8 pad1F20[0x50];
    s32 f1F70;
    u8 pad1F74[0x37C];
    HeroGadgetSlot gadgets[6];
    u8 pad24D0[0xF4];
    f32 time_scale;
    u8 pad25C8[0x4];
    u32 state;
    s32 sub_state;
    s32 state_type;
    s32 previous_state;
    s32 previous_state_type;
    u8 pad25E0[0x78];
    u8 f2658;
    u8 pad2659[0x1];
    u8 is_firing;
    u8 pad265B[0x1];
    s32 f265C;
    u8 weapon_lowered;
    u8 is_wading;
    u8 f2662;
    s8 weapons_disabled;
    u8 item_switch_blocked;
    u8 pad2665[0x1];
    u8 wrench_forced;
    u8 death_anim_done;
    u8 pad2668[0x4];
    u8 stowed_for_hook;
    u8 is_local;
    u8 f266E;
    u8 pad266F[0x39];
    s32 saved_offhand_item;
    u8 pad26AC[0x14];
    s32 offhand_restore_requested;
    u8 pad26C4[0x60C];
    vu0_q view_camera_position;
    u8 pad2CE0[0x8];
    f32 view_camera_yaw;
    u8 pad2CEC[0x8C];
    Type5 f2D78[5];
    u8 pad2DC8[0x8];
    s32 idle_event_index;
    s32 fire_anim_id;
    s32 anim_layer_item_id;
    s32 f2DDC;
    u8 pad2DE0[0x10];
    s32 f2DF0;
    u8 pad2DF4[0x14];
    f32 stick_magnitude;
    u8 pad2E0C[0x8];
    f32 f2E14;
    u8 pad2E18[0x8];
    f32 health;
    u8 pad2E24[0x8];
    s16 f2E2C;
    u8 pad2E2E[0x13];
    s8 f2E41;
    u8 pad2E42[0x8B];
    u8 crouched;
    u8 crouch_throwing;
    u8 pad2ECF[0x1];
    u8 crouch_kept;
    u8 pad2ED1[0x4];
    s8 attacker_team;
    u8 pad2ED6[0x2];
    s32 f2ED8;
    u8 pad2EDC[0x4];
    s32 f2EE0;
    u8 pad2EE4[0x4];
    s32 carried_moby;
    u8 pad2EEC[0x4];
    Moby *moby;
    u8 pad2EF4[0x8];
    Type8 *view_camera;
    HeroPad *pad;
    u8 pad2F04[0xC];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x10];
    Type9 *net_player;
    u8 pad2F2C[0x44];
    vu0_q spawn_position;
    vu0_q spawn_rotation;
    u8 pad2F90[0xC];
    s32 crouch_delay;
    u8 pad2FA0[0x20];
    f32 speed_scale;
    u8 pad2FC4[0x7];
    s8 pushed;
    u8 pad2FCC[0x201];
    u8 packet_number;
    u8 pad31CE[0x12];
    Moby *f31E0;
};

extern TypeI is_online_game;
extern s32 D_0021EDD8, current_level, game_state_frame_count, D_0021EE28, D_0021EE2C, current_challenge_index, D_0021F19C, challenge_death_count, game_state;
extern s32 D_00354694[];
extern u8 D_0021DE3C;
extern f32 level_death_height;
extern TypeJ seconds_per_frame, seconds_per_frame_squared;
extern TypeE *match_rules;
extern char hero_countdown_text_format[], hero_empty_hint_text[], hero_countdown_texts[][0x80];
extern s32 D_00220BC0[2];
extern s32 D_00220BC4;
extern u8 D_0047EBC0[], D_0047EC08[];
extern TypeA prompt_slots[];
extern HeroAttackTiming hero_attack_timings[];
extern TypeB hero_gait_speed_bands;
extern TypeC game_settings;
extern TypeF D_00339290;
extern TypeG level_asset_load;
extern Hero *hero_list[];
extern Moby *coll_hit_moby[];
extern s8 D_003D7478[];

s32 libc_sprintf(char *, const char *, ...);
void random_seed_set(s32);
s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
s32 coll_sphere_push(vu0_q *, f32, s32, s32);
void screen_fade_to_black(s32, s32);
s32 timer_tick(void *);
s32 timer_tick_short(s16 *);
f32 angle_add(f32, f32);
f32 angle_sub(f32, f32);
f32 angle_distance(f32, f32);
void camera_place_at_heading(void *, vu0_q *, f32, f32);
void message_request_once(s32, s32, s32);
char *text_get(s32);
RespawnPoint *respawn_point_get(void *);
void *class_vtable_get(s32, s32, s32);
s32 rand_int(s32, s32);
f32 rand_angle(void);
void moby_set_anim(void *, s32, s32, f32);
f32 ballistic_descent_height(vu0_q, vu0_q, s32, f32);
f32 ballistic_launch_speed(vu0_q, vu0_q, s32, f32, f32);
f32 math_approach(f32 *, f32, f32);
Moby *moby_get_damage_vars(void *);
s32 moby_anim_passed_frame(void *, f32);
s32 match_get_team_lives_left(s32);
s32 pad_buttons_latest(HeroPad *);
s32 pad_pressed_within(s32, s32, void *, HeroPad *);
s32 pad_button_remap_for_player(s32, s32);
s32 path_step_point_by_distance(s32, vu0_q *, s32 *, f32 *, f32, s32);
s32 path_project_point(s32, void *, void *, void *, void *, s32, f32, f32, f32);
s32 ui_player_get_layout_forward(s32);
void ui_player_set_lock(s32, s32);
s32 ui_player_get_mode_forward(s32);
void hud_popup_show_message_forward(s32, char *);
void hud_popup_show_time_forward(s32, char *, s32);
void map_selection_begin_forward(s32, s32, void *, void *, s32, s32);
void map_show_hint_text_forward(s32, char *);
void map_show_title_text_forward(s32, char *);
void map_selection_cancel_forward(s32);
s32 map_selection_is_active_forward(s32);
s32 func_00496E58(s32);
void ui_play_sound(s32);
void hud_popup_message_set_timer(s32, f32);
vu0_q vector_limit_length(vu0_q, f32);
Hero *local_hero_get(s32);
s32 hero_get_weapon_anim(void *, s32);
void hero_take_damage(void *, f32);
void hero_play_surface_step_effect(void *);
void hero_play_footstep_sound(void *, s32, s32, s32, s32);
void hero_stop_moby_loop_sounds(void *);
void hero_set_anim_speed_to_frame(void *, f32, f32, f32, f32);
void hero_spawn_splash(void *, s32, s32, s32);
s32 hero_check_obstacle_ahead(void *, f32 *, f32, f32);
s32 hero_find_ledge(void *, void *, void *, s32);
s32 hero_find_rail(void *, vu0_q, s32 *, void *, s32 *, s32 *, s32 *, s32, s32, s32);
s32 func_00515718(void *);
void hero_cancel_weapon_action(void *);
s32 hero_handle_hit(void *, s32);
void hero_kill(void *, s32);
void hero_respawn(void *);
void hero_release_attachment(void *);
s32 hero_turn_exceeds_angle(void *, f32);
s32 hero_anim_passed_frame(void *, f32);
void hero_read_stick_movement(void *, s32, f32);
void hero_scale_velocities(void *, f32);
s32 hero_play_sound(void *, s32, s32);
void hero_stop_sound(void *, s32);
void hero_teleport(void *, void *, void *, s32, s32, s32, s32, s32);
void hero_throw_held_item(void *);
s32 hero_get_step_offset_from_direction(void *);
s32 hero_get_stick_direction(void *);
s32 hero_try_start_jump(void *, s32, s32);
void hero_update_walk_anim(void *);
s32 hero_roll_random_event(void *, s32 *);
void hero_check_start_walking(void *);
s32 hero_try_jump_after_delay(void *);
s32 hero_is_moving_toward_ground(void *);
s32 hero_end_weapon_action(void *);
void hero_update_target(void *);
void hero_restore_current_weapon(void *, s32);
void hero_play_slot3_anim_pair(void *);
void hero_set_anim(void *, s32, s32, f32, s32);
void hero_snap_anim(void *, s32, s32);
f32 hero_ticks_until_landing(void *, f32, f32, f32);
void func_00523B00(void *, s32, s32, s32, s32, f32, f32);
f32 hero_get_point_height(void *, void *);
void hero_set_point_height(void *, void *, void *, f32);
void hero_predict_rise_peak(void *, void *, void *, s32 *, f32);
void hero_queue_next_help_message(void *);
void hero_count_nearby_downed_enemies(void *);
void hero_check_hold_for_action_1(void *);
s32 hero_check_attack_input(void *);
s32 hero_check_water_entry(void *);
s32 hero_leave_state_type_11_above_height(void *);
TypeD *weapon_def_get(s32, s32);

TypeH hero_countdown_text_buffer = { hero_countdown_texts };

/* Returns 1 when the hero is not in state 0x9B and the object at +0x2F28 has something at +4;
   probably whether he is riding. */
static __inline__ s64 riding(Hero *hero) {
    s64 r = 0;
    if (hero != NULL && hero->state != 0x9B && hero->net_player != NULL) {
        { s32 b = hero->net_player->f4 != NULL; r = b; }
    }
    return r & 0xFF;
}

/* Returns 1 in states 1 and 0x1D or when either of the flags at +0x2ECE and +0x2ED0 is set. */
static __inline__ s64 strafing(Hero *hero) {
    s64 r = 0;
    if (hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing != 0 || hero->crouch_kept != 0) {
        r = 1;
    }
    return r & 0xFF;
}

/* Returns 1 when pos is under the level's death height, the hero is more than 2 units above
   ground and none of a few excluded states is active. */
static __inline__ s64 below_floor(Hero *hero, vu0_q pos) {
    s64 r = 0;
    if (vec_z(pos) < level_death_height && hero->ground_distance > 2.0f && hero->f266E == 0 && hero->state != 0x76 && hero->state != 0x99 && hero->state != 0x7E && hero->state != 0x7A) {
        { s32 b = hero->state != 0x31; r = b; }
    }
    return r & 0xFF;
}

/* Returns 1 when both flags at +0x265A and +0x2658 are set and the hero's animation is the one
   stored at +0x2DD4. */
static __inline__ s32 firing(Hero *hero) {
    s32 r = 0;
    if (hero->is_firing != 0 && hero->f2658 != 0) {
        { s32 b = hero->moby->anim_id == hero->fire_anim_id; r = b; }
    }
    return r;
}

/* Returns x times k. */
static __inline__ f32 times(f32 x, f32 k) {
    return x * k;
}

/* Returns the length of the x and y parts of v. */
static __inline__ f32 len_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the length of the x, y and z parts of v. */
static __inline__ f32 len_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q one = ones_here();
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), one, acc), saved));
}

/* Returns the distance between two points in x, y and z. */
static __inline__ f32 dist_xyz(vu0_q *p, vu0_q *q) {
    vu0_q saved[5];
    vu0_q b = *q;
    vu0_q one = ones_here();
    vu0_q v = vu0_sub_xyz(*p, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_scheduled_xyz(vu0_mul(v, v), one), saved));
}

/* Returns v with its z raised to at least the x of low. */
static __inline__ vu0_q max_z(vu0_q v, vu0_q low) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(low));
    return v;
}

/* A row of three floats and a zero. */
static __inline__ vu0_q row(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    vu0_q xy = vu0_quad_floats(x, y);
    return vu0_join(xy, zw);
}

/* v turned by the angles around y and z, into out. */
static __inline__ void turn_yz(vu0_q *out, vu0_q v, f32 y, f32 z) {
    Vec ang;
    f32 cs[2];
    vu0_q m[3];
    Vec *a = &ang;
    s32 vf15;
    f32 s0, c0, s1, c1, s2, c2;
    ang.q = 0;
    ang.f[1] = y;
    ang.f[2] = z;
    vu0_sin_cos(a->f[0], cs, vf15);
    s0 = cs[0];
    c0 = cs[1];
    vu0_sin_cos(a->f[1], cs, vf15);
    s1 = cs[0];
    c1 = cs[1];
    vu0_sin_cos(a->f[2], cs, vf15);
    s2 = cs[0];
    c2 = cs[1];
    m[0] = row(c1 * c2, c1 * s2, -s1);
    m[1] = row(c2 * (s0 * s1) - c0 * s2, c0 * c2 + s0 * s1 * s2, c1 * s0);
    m[2] = row(c0 * s1 * c2 + s0 * s2, -c2 * s0 + c0 * s1 * s2, c0 * c1);
    *out = v;
    *out = vu0_turn(*out, m);
}

/* Returns v with the x and y of d added. */
static __inline__ vu0_q add_xy(vu0_q v, vu0_q d) {
    __asm__("vadd.xy %0, %0, %1" : "+j"(v) : "j"(d));
    return v;
}

/* Returns a minus b in x, y and z. */
static __inline__ vu0_q between(vu0_q b, vu0_q a) {
    return vu0_sub_xyz(a, b);
}

/* Moves the point p by distance r in the direction angle in the xy plane. */
static __inline__ void add_polar(vu0_q *point, f32 angle, f32 distance) {
    f32 cs[2];
    s32 vf15;
    vu0_q q = vu0_call_c60(angle, vf15);
    cs[0] = vec_x(q);
    cs[1] = vec_x(__builtin_prot3w(q));
    *point = add_xy(*point, pcpyld_asm(0, vu0_quad_xy(cs[1] * distance, cs[0] * distance)));
}

/* Returns 1 when the hero moved less than three quarters as far as the velocity asked, or a
   collision probe reports a hit. */
static __inline__ s32 blocked(Hero *hero) {
    s32 r = 0;
    f32 moved = len_xyz(hero->f150.q);
    if (moved < len_xyz(hero->velocity.q) * 0.75f || hero_check_obstacle_ahead(hero, NULL, 1.0f, 1.25f) != 0) {
        r = 1;
    }
    return r & 0xFF;
}

/* Returns 1 when, in state 0xA or 0x10 and close to a surface, the hero moves less than half as
   fast as its velocity asks. */
static __inline__ s64 stalled(Hero *hero) {
    s64 r = 0;
    if (hero->jump_landed_frames == 0 && (hero->state == 0xA || hero->state == 0x10) && hero->wall_distance < 0.9f && hero->f226 != 0 && len_xyz(hero->velocity.q) > 0.116666675f
        && len_xyz(hero->f150.q) < len_xyz(hero->velocity.q) * 0.5f && hero->ledge_found == 0 && hero->ground_distance < 2.0f) {
        r = 1;
    }
    return r & 0xFF;
}

/* Returns 1 when the hero is more than 1.2 units under the height at +0x2E4 or has been in the
   state for at least frames. */
static __inline__ s64 fell(Hero *hero, s32 frames) {
    s64 r = 0;
    if (vu0_lane_z(hero->position.q) < hero->f2E4 - 1.2f || hero->state_frames >= frames) {
        r = 1;
    }
    return r & 0xFF;
}

/* Returns 1 when pos is more than 1.2 units under the height at +0x2E4 or the hero has been in
   the state for at least frames. */
static __inline__ s64 sank(Hero *hero, vu0_q pos, s32 frames) {
    s64 r = 0;
    if (vec_z(pos) < hero->f2E4 - 1.2f || hero->state_frames >= frames) {
        r = 1;
    }
    return r & 0xFF;
}

/* A rate of the game for one frame, scaled by the hero's own. */
static __inline__ f32 scaled(f32 rate, f32 value, f32 step) {
    return rate * value * step;
}

/* vu0_resize_copy with this file's ones. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q weight = ones_here();
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, state;

    vu0_resize_start(v, length, weight, r, sum, state);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* vu0_normalize with this file's ones. */
static __inline__ void make_unit(vu0_q *unit) {
    vu0_q saved[2], sum;
    s32 bits, acc, q;
    sum = vu0_sum_acc(vu0_mul(*unit, *unit), ones_here(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/* v made one unit long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;
    make_unit(&r);
    return r;
}

/* v times the float whose IEEE word is given. The quadword is built and used
 * in one variable. */
static __inline__ vu0_q scale_word(vu0_q v, s32 w) {
    vu0_q x;
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(w));
    x = vu0_scale(v, x);
    return x;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q u = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(u, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, scale_word(quat, 0x3FB504F3 /* the square root of 2 */));
}

/* Returns the hero's local-player flag. */
static __inline__ u8 is_mine(Hero *hero) {
    return hero->is_local;
}

/* Copies the vector s into d. */
static __inline__ void copy_to(vu0_q *d, const vu0_q *s) {
    *d = *s;
}

/* Stores the x, y and z sum of a and b in d. */
static __inline__ void add_to(vu0_q *d, const vu0_q *a, const vu0_q *b) {
    *d = vu0_add_xyz(*a, *b);
}

/* The step of length r in the direction of angle, in x and y. */
static __inline__ vu0_q polar(f32 angle, f32 r) {
    f32 cs[2];
    s32 vf15;
    vu0_q q = vu0_call_c60(angle, vf15);
    cs[0] = vec_x(q);
    cs[1] = vec_x(__builtin_prot3w(q));
    return pcpyld_asm(0, vu0_quad_xy(cs[1] * r, cs[0] * r));
}

/* Stores in d the xy step of length r in the direction angle. */
static __inline__ void polar_to(vu0_q *d, f32 angle, f32 r) {
    *d = polar(angle, r);
}

/* Stores a with the x and y of b added in d. */
static __inline__ void add_xy_to(vu0_q *d, const vu0_q *a, const vu0_q *b) {
    __asm__("vadd.xy %0, %1, %2" : "=j"(*d) : "0"(*a), "j"(*b));
}

/* p moved by r in the direction of angle. */
static __inline__ void move_polar(vu0_q *p, f32 angle, f32 r) {
    vu0_q d, step, sum;
    polar_to(&d, angle, r);
    copy_to(&step, &d);
    add_xy_to(&sum, p, &step);
    copy_to(p, &sum);
}

/* Advances a position along a path through `path_step_point_by_distance` and returns 1 when it succeeds. */
static __inline__ s32 rail_step(s32 path, vu0_q *p, s32 *idx, f32 *t, f32 step, s32 wrap) {
    return path_step_point_by_distance(path, p, idx, t, step, wrap) != 0;
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void hero_update_state_transitions(Hero *o) __attribute__((register_precision(s2, 128)));

/* The hero's per-frame state transitions: checks the ways out of the current movement state
   (input, timers, animation end, falling, death) and changes to the next state. */
void hero_update_state_transitions(Hero *hero) {
    Moby *hero_moby;
    s32 previous_state_type;
    s32 previous_sub_state;
    s32 previous_anim;

    hero_moby = hero->moby;
    previous_state_type = hero->state_type;
    previous_sub_state = hero->sub_state;
    previous_anim = hero_moby->anim_id;
    if (hero_handle_hit(hero, 1) != 0) {
        goto end;
    }
    hero_update_target(hero);
    if (hero->health <= 0.0f) {
        if (hero->is_local != 0 || !riding(hero) || hero->net_player->f4->f44 <= 0.0f) {
            if (hero->state < 3 || hero->state == 0x7D || hero->state == 0x37 || hero->state == 0x1D || hero->state == 7 || hero->state == 0xB || hero->state == 0x11 || hero->state == 0x12 || hero->state == 0x17 || hero->state == 0x18 || hero->state == 0x13 || hero->state == 0x91 || hero->state == 0x95 || hero->state == 0x96 || hero->state == 0x97 || hero->state == 0x2B) {
                hero->methods->set_state(hero, 0x39, 1, 0, 1);
                goto end;
            }
        }
    }
    if (hero_check_attack_input(hero) != 0) {
        goto end;
    }
    if (is_online_game.f0 != 1) {
        if (hero_check_water_entry(hero) != 0) {
            goto end;
        }
        if (hero_leave_state_type_11_above_height(hero) != 0) {
            goto end;
        }
    }
    if ((hero->pad->pressed_buttons & pad_button_remap_for_player(0x10, 0)) || (hero->pad->f1C4 & pad_button_remap_for_player(0x10, 0))) {
        if (hero->gadgets[0].f1C != 2 && prompt_slots[hero->player_index].f0 == 0 && game_state_frame_count >= 8 && !strafing(hero) && hero->state_type != 0x14 && hero->stowed_for_hook == 0
            && (hero->item_switch_blocked == 0 || hero->f38A != 0) && (hero->wrench_forced == 0 || hero->f38A != 0)) {
            hero->f2ED8 = 0x168;
        }
    }
    if (below_floor(hero, hero->position.q)) {
        if (current_level % 20 == 5) {
            hero->methods->set_state(hero, 0x7A, 1, 0, 1);
        } else {
            hero->methods->set_state(hero, 0x76, 1, 0, 1);
        }
        goto end;
    }
    switch (hero->state) {
    case 0x0: {
        s32 loose;
        s32 now;
        s32 go;
        s32 turned;

        if (hero->f2EE0 == 0) {
            hero_check_hold_for_action_1(hero);
        }
        loose = 1;
        hero->strafe_anim_enabled = 0;
        if (hero->gadgets[3].f24 == 2) {
            if (hero->gadgets[3].moby != NULL && (hero->gadgets[3].moby->anim_flags & 2) && hero->gadgets[3].moby->anim_id != 1) {
                moby_set_anim(hero->gadgets[3].moby, 1, 7, 0.0f);
            }
            if (hero->gadgets[3].second_moby != NULL && (hero->gadgets[3].second_moby->anim_flags & 2) && hero->gadgets[3].second_moby->anim_id != 1) {
                moby_set_anim(hero->gadgets[3].second_moby, 1, 7, 0.0f);
            }
        }
        if (hero->gadgets[0].item_id == 5) {
            loose = 0;
        }
        now = hero_moby->anim_id;
        if (now == hero_get_weapon_anim(hero, 0) && loose) {
            s32 pick;
            if (hero_roll_random_event(hero, &pick) != 0) {
                Type5 *row;
                hero->idle_event_cooldown = 0x78;
                hero->idle_event_index = pick;
                row = &hero->f2D78[pick];
                row->fC = row->f8 * 60.0f;
                hero_set_anim(hero, row->f0, 0, 12.0f, 0);
            }
        } else if (hero->anim_flags & 2) {
            if (!firing(hero)) {
                hero->is_firing = 0;
                if (hero->moby->anim_id == hero->fire_anim_id) {
                    if (hero->gadgets[0].item_id == 3) {
                        hero_set_anim(hero, 0x3E, 0, -2.0f, 0);
                        moby_set_anim(hero->gadgets[0].moby, 4, -2, 0.0f);
                    } else {
                        hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, -2.0f, 0);
                    }
                } else {
                    hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, -2.0f, 0);
                }
            }
        }
        if (hero->state_frames >= 0xB) {
            Moby *item = hero->gadgets[3].second_moby;
            if (item != NULL && item->anim_id == 1 && timer_tick(&hero->f265C) != 0 && hero->fA78 < 0.55850536f && hero->fA74 < 0.34906584f && hero->gadgets[3].f24 == 2) {
                hero->f265C = rand_int(0x6E, 0x10E);
                hero_play_slot3_anim_pair(hero);
            }
        }
        if (hero->is_firing != 0 && hero->f64C == 0 && hero->f2658 != 0 && hero->weapon_lowered == 0) {
            s32 item = -1;
            if (hero->gadgets[0].f24 == 2) {
                item = hero->gadgets[0].item_id;
            }
            if (item != hero->anim_layer_item_id) {
                hero_cancel_weapon_action(hero);
            } else {
                s16 a = weapon_def_get(item, 0)->f30;
                if (hero->moby->anim_id != a) {
                    hero->fire_anim_id = a;
                    hero_set_anim(hero, a, 0, -4.0f, 0);
                }
            }
        }
        hero_read_stick_movement(hero, 0, 1.0f);
        if (hero->f438 != 0 && hero->f2FC == 0) {
            hero->methods->set_state(hero, 0x78, 1, 0, 1);
            break;
        }
        if (hero->airborne_frames >= 5 && hero->ground_distance > 0.4f) {
            if (hero->previous_state != 8 || hero->state_frames >= 0xF) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            }
            break;
        }
        if (hero->input_lock_timer != 0) {
            break;
        }
        if (is_online_game.f0 == 1) {
            s32 mask = game_settings.fA8[hero->player_index] != 0 ? 1 : 4;
            if ((pad_buttons_latest(hero->pad) & mask) && hero->state != 1 && hero->state != 0x1D) {
                if (pad_buttons_latest(hero->pad) & 0x20) {
                    if (hero->f2EE0 == 0) {
                        hero_count_nearby_downed_enemies(hero);
                    }
                    hero->f2EE0 = 5;
                    if (hero->is_local != 0) {
                        ui_player_set_lock(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x95, 1, 0, 1);
                    break;
                }
                if (pad_buttons_latest(hero->pad) & 0x10) {
                    if (hero->f2EE0 == 0) {
                        hero_count_nearby_downed_enemies(hero);
                    }
                    hero->f2EE0 = 5;
                    if (hero->is_local != 0) {
                        ui_player_set_lock(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x96, 1, 0, 1);
                    break;
                }
                if (pad_buttons_latest(hero->pad) & 0x40) {
                    if (hero->f2EE0 == 0) {
                        hero_count_nearby_downed_enemies(hero);
                    }
                    hero->f2EE0 = 5;
                    if (hero->is_local != 0) {
                        ui_player_set_lock(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        {
            s32 ok = 1;
            if (hero->previous_state == 1 || hero->previous_state == 0x1D) {
                if (hero->state_frames <= 4) {
                    ok = 0;
                }
            }
            if (ok && hero->f2F8 != 1) {
                if (hero_try_start_jump(hero, hero->f3BC != 0 ? 1 : 7, 0) != 0) {
                    break;
                }
            }
        }
        if (hero->f2F8 == 1 && D_0021EE2C == 0 && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x70, 1, 0, 1);
            break;
        }
        pad_button_remap_for_player(8, hero->player_index);
        if (hero->rail_found != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        go = 1;
        if ((hero->previous_state == 1 || hero->previous_state == 0x1D) && hero->state_frames < 0x18 && hero->f2F8 != 1) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (angle_distance(hero->stick_angle, hero->view_camera_yaw) > 1.2217305f && dist_xyz(&hero->position.q, &hero->view_camera_position) < 2.5f) {
                go = 0;
            }
        }
        turned = hero_turn_exceeds_angle(hero, 0.17453292f);
        if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
            u8 side = hero->footstep_surface;
            hero_play_footstep_sound(hero, side, 0, 0, 0x1E);
            hero_play_footstep_sound(hero, side, 1, 0, 0x1E);
            hero->methods->set_state(hero, 2, 1, 0, 1);
            break;
        }
        break;
    }
    case 0x95:
    case 0x96:
    case 0x97: {
        s32 go;
        s32 turned;

        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        if (hero->airborne_frames >= 5 && hero->ground_distance > 0.4f) {
            if (hero->previous_state != 8 || hero->state_frames >= 0xF) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            }
            break;
        }
        go = 1;
        if ((hero->previous_state == 1 || hero->previous_state == 0x1D) && hero->state_frames < 0x18 && hero->f2F8 != 1) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (angle_distance(hero->stick_angle, hero->view_camera_yaw) > 1.2217305f && dist_xyz(&hero->position.q, &hero->view_camera_position) < 2.5f) {
                go = 0;
            }
        }
        turned = hero_turn_exceeds_angle(hero, 0.17453292f);
        if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
            u8 side = hero->footstep_surface;
            hero_play_footstep_sound(hero, side, 0, 0, 0x1E);
            hero_play_footstep_sound(hero, side, 1, 0, 0x1E);
            hero->methods->set_state(hero, 2, 1, 0, 1);
            break;
        }
        {
            s32 mask = game_settings.fA8[hero->player_index] == 0 ? 4 : 1;
            if ((pad_buttons_latest(hero->pad) & mask) && hero->state != 1 && hero->state != 0x1D) {
                if (pad_buttons_latest(hero->pad) & 0x20) {
                    hero->f2EE0 = 5;
                    if (hero->is_local != 0) {
                        ui_player_set_lock(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x95, 1, 0, 1);
                    break;
                }
                if (pad_buttons_latest(hero->pad) & 0x10) {
                    hero->f2EE0 = 5;
                    if (hero->is_local != 0) {
                        ui_player_set_lock(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x96, 1, 0, 1);
                    break;
                }
                if (pad_buttons_latest(hero->pad) & 0x40) {
                    hero->f2EE0 = 5;
                    if (hero->is_local != 0) {
                        ui_player_set_lock(hero->methods->get_player_index(hero), 2);
                    }
                    hero->methods->set_state(hero, 0x97, 1, 0, 1);
                    break;
                }
            }
        }
        go = 1;
        if ((hero->previous_state == 1 || hero->previous_state == 0x1D) && hero->state_frames < 0x18 && hero->f2F8 != 1) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (angle_distance(hero->stick_angle, hero->view_camera_yaw) > 1.2217305f && dist_xyz(&hero->position.q, &hero->view_camera_position) < 2.5f) {
                go = 0;
            }
        }
        turned = hero_turn_exceeds_angle(hero, 0.17453292f);
        if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
            u8 side = hero->footstep_surface;
            hero_play_footstep_sound(hero, side, 0, 0, 0x1E);
            hero_play_footstep_sound(hero, side, 1, 0, 0x1E);
            hero->methods->set_state(hero, 2, 1, 0, 1);
            break;
        }
        break;
    }
    case 0x39:
    case 0x6A:
    case 0x7F:
    case 0x81:
    case 0x94: {
        s32 kind = hero->state != 0x39 && hero->state != 0x94;
        if ((hero->anim_flags & 2) || hero->death_anim_done != 0) {
            s32 wait = 0x50;
            if (is_online_game.f0 == 1) {
                wait = 1;
            }
            if (hero->f3DC != 0) {
                hero->anim_speed = 0.0f;
                hero->death_anim_done = 1;
                timer_tick_short(&hero->f3DC);
                return;
            }
            if (hero->state_frames > wait) {
                hero_kill(hero, kind);
            }
            return;
        }
        if (timer_tick(&hero->f3F8) == 2) {
            hero_kill(hero, kind);
        }
        break;
    }
    case 0x99: {
        s64 mine = is_mine(hero);

        if (is_mine(hero) == 0) {
            if (hero->anim_flags & 2) {
                hero->anim_speed = 0.0f;
            }
            return;
        }
        if (is_online_game.f0 == 1 && (D_00354694[0] != 0 || hero->respawn_timer < 0 || match_rules->f24 < 0) && (u8)mine) {
            if (map_selection_is_active_forward(hero->methods->get_player_index(hero)) != 0) {
                map_selection_cancel_forward(hero->methods->get_player_index(hero));
            }
            return;
        }
        if (is_online_game.f0 != 0 || D_0021EDD8 != 1) {
            if (hero->respawn_timer != 0) {
                if (is_online_game.f0 == 1 && hero->is_local != 0 && hero->respawn_timer % 60 == 0) {
                    ui_play_sound(0x1C);
                }
                timer_tick_short(&hero->respawn_timer);
                if (is_online_game.f0 == 1 && hero->is_local != 0) {
                    s32 who;
                    s32 secs;
                    s32 cents;
                    f32 rate;
                    s32 lives;
                    s32 last;

                    who = hero->methods->get_player_index(hero);
                    hero_countdown_text_buffer.f0 = hero_countdown_texts;
                    if (hero->respawn_timer == 0) {
                        ui_play_sound(0x1C);
                    }
                    if (ui_player_get_layout_forward(who) == 3 || ui_player_get_layout_forward(who) == 4) {
                        hero_countdown_text_buffer.f0 = &hero_countdown_texts[who];
                    }
                    secs = hero->respawn_timer / 60;
                    rate = 60.0f;
                    cents = (s32)(hero->respawn_timer / rate * 100.0f) % 100;
                    libc_sprintf(*hero_countdown_text_buffer.f0, hero_countdown_text_format, text_get(0x25FB), secs, cents);
                    lives = match_get_team_lives_left(who);
                    if (map_selection_is_active_forward(who) != 0 && lives <= 0) {
                        map_selection_cancel_forward(who);
                    }
                    if (map_selection_is_active_forward(who) != 0) {
                        map_show_title_text_forward(who, *hero_countdown_text_buffer.f0);
                        last = lives < 2;
                        map_show_hint_text_forward(who, last ? hero_empty_hint_text : text_get(0x25FA));
                        if (!last) {
                            message_request_once(0x333D, 0x788, 2);
                        }
                    } else {
                        Hero *p;
                        s32 shown = 0;
                        p = local_hero_get(who);
                        if (p->f31E0 != NULL && p->f31E0->class_id == 0x2075) {
                            s32 (**cb)(Moby *) = class_vtable_get(0x2075, 0, 0x24);
                            if (cb != NULL && *cb != NULL && p->team != (*cb)(p->f31E0)) {
                                p->f31E0 = NULL;
                                if (lives > 0) {
                                    map_show_title_text_forward(who, *hero_countdown_text_buffer.f0);
                                    map_show_hint_text_forward(who, lives < 2 ? hero_empty_hint_text : text_get(0x25FA));
                                    shown = 1;
                                    map_selection_begin_forward(who, 0x10, D_0047EBC0, D_0047EC08, 3, 0);
                                }
                            }
                        }
                        if (!shown) {
                            hud_popup_show_message_forward(who, *hero_countdown_text_buffer.f0);
                        }
                    }
                    hud_popup_message_set_timer(who, 2.0f);
                }
            } else if (is_online_game.f0 == 1 && hero->is_local != 0) {
                s32 who;
                who = hero->methods->get_player_index(hero);
                if (map_selection_is_active_forward(who) != 0 && match_get_team_lives_left(who) <= 0) {
                    map_selection_cancel_forward(who);
                }
                if (map_selection_is_active_forward(who) != 0) {
                    map_show_title_text_forward(who, text_get(0x12A5));
                } else {
                    Hero *p = local_hero_get(who);
                    if (p != NULL && p->f31E0 == NULL) {
                        hud_popup_show_message_forward(who, text_get(0x12A5));
                    }
                }
            }
            if (is_mine(hero) != 0) {
                s32 again = 0;
                s32 who = hero->methods->get_player_index(hero);
                s32 mode;
                if (ui_player_get_mode_forward(who) != 2) {
                    again = (hero->pad->pressed_buttons >> 6) & 1;
                }
                mode = is_online_game.f0;
                if (mode == 1) {
                    Hero *p = local_hero_get(who);
                    if (p != NULL && p->f31E0 != NULL) {
                        again = 1;
                    }
                }
                if (hero->respawn_timer == 0 && again) {
                    if (map_selection_is_active_forward(who) != 0) {
                        if (func_00496E58(who) == 0) {
                            map_selection_cancel_forward(who);
                        }
                    } else {
                        hero_queue_next_help_message(hero);
                        hero_respawn(hero);
                    }
                }
            }
        } else {
            if (hero->respawn_timer != 0) {
                timer_tick_short(&hero->respawn_timer);
                if (current_level != 0x1E || current_challenge_index != 4) {
                    hud_popup_show_time_forward(hero->player_index, text_get(0x25FB), hero->respawn_timer);
                } else {
                    hero->respawn_timer = 0x64;
                    D_0021F19C = 2;
                }
                {
                    s32 i;
                    Hero *other;
                    for (i = 0, other = hero_list[0]; i < 10; i++, other = hero_list[i]) {
                        if (other != NULL && other != hero && other->state == 0x99) {
                            challenge_death_count = challenge_death_count + 1;
                            screen_fade_to_black(0x10, 0);
                            D_00339290.f18 = 1;
                            level_asset_load.f11 = 1;
                        }
                    }
                }
            } else {
                hero_queue_next_help_message(hero);
                hero_respawn(hero);
                hero->f39C = 0x2F;
            }
        }
        return;
    }
    case 0x36:
        if (hero->f3C4 == 0 && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 8, 0, hero->pad) != 0 && hero->state_frames >= 0xB) {
            hero->methods->set_state(hero, 0x12, 1, 0, 1);
            break;
        }
        hero->wrench_forced = 1;
        if (hero->is_wading != 0 && hero->f2E14 < 0.4f && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
            hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, 18.0f, 0);
        }
        if (hero->stick_magnitude > 0.2f && hero->state_frames >= 0xB) {
            hero->methods->set_state(hero, 0x35, 1, 0, 1);
        }
        break;
    case 0x35: {
        s32 a;
        vu0_q zero;

        if (hero->f3C4 == 0 && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 8, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x12, 1, 0, 1);
            break;
        }
        if (hero->is_wading != 0 && hero->f2E14 < 0.7f) {
            hero->methods->set_state(hero, 0x72, 0, 0, 1);
            a = 0xB;
            if (hero->moby->class_data->f74 == 0) {
                a = 6;
            }
            hero_set_anim(hero, a, 0, 17.0f, 0);
            zero = vu0_const_x(0);
            hero->velocity.q = vu0_set_z(hero->velocity.q, zero);
            hero->f150.q = vu0_set_z(hero->f150.q, zero);
        }
        if (hero->stick_magnitude < 0.1f && hero->move_speed == 0.0f && hero->float_idle_delay == 0) {
            hero->methods->set_state(hero, 0x36, 1, 0, 1);
        }
        break;
    }
    case 0x74:
        if (hero->state_frames >= 0x33) {
            hero->methods->set_state(hero, 0x36, 0, 0, 1);
        }
        break;
    case 0x14: {
        HeroAttackTiming *row;
        s32 early;

        if (hero->state == 0x14) {
            s32 n = hero_ticks_until_landing(hero, 60.0f, scaled(seconds_per_frame_squared.f0, 130.0f, hero->time_scale), -1.0f);
            s32 k = 0x1A;
            if (hero->airborne_frames != 0 && n >= 0x10) {
                hero->anim_speed = 0.01f;
            } else if (hero->leap_falling == 0.0f) {
                hero->anim_speed = 0.33f;
            } else if (hero->leap_falling != 0.0f && hero->airborne_frames != 0 && n != 0 && k - hero->anim_frame > 1.0f) {
                hero_set_anim_speed_to_frame(hero, k, n, 0.5f, -1.0f);
                if (hero->ground_distance < 0.7f) {
                    hero->anim_speed = (hero->anim_speed > 0.75f ? hero->anim_speed : 0.75f);
                }
            } else if (hero->airborne_frames == 0 && hero->anim_frame < k) {
                hero->anim_speed = 2.0f;
            } else {
                hero->anim_speed = 1.0f;
            }
        }
        row = &hero_attack_timings[hero->attack_index];
        early = ((s32)hero->anim_frame - row->fC) * 2;
        if (hero->f2F0 != 0 && row->chain_start_frame < hero->anim_frame && hero->f64C == 0 && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), early, 0, hero->pad) != 0) {
            pad_button_remap_for_player(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->f64C == 0 && row->f18 < hero->anim_frame) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    }
    case 0x91:
        if (hero->gadgets[0].item_id != 0xF) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
    case 0x13:
    case 0x15: {
        HeroAttackTiming *row = &hero_attack_timings[hero->attack_index];
        s32 early = ((s32)hero->anim_frame - row->fC) * 2;

        if (hero->state == 0x15) {
            early = 8;
        }
        if (hero->f2F0 != 0 && hero->crouch_throwing == 0 && row->chain_start_frame < hero->anim_frame && hero->f64C == 0 && !(hero->state == 0x15 && hero->f2F8 == 1)
            && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), early, 0, hero->pad) != 0) {
            pad_button_remap_for_player(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->f64C == 0 && hero->anim_frame > 34.0f) {
            if (hero->crouch_throwing != 0) {
                hero->methods->set_state(hero, 1, 1, 0, 1);
                break;
            }
            if (hero->stick_magnitude > 0.9f) {
                hero->methods->set_state(hero, 2, 0, 0, 1);
                if (hero->state == 2) {
                    hero_set_anim(hero, 6, D_00220BC0[hero->sub_state], 13.0f, 0);
                }
                break;
            }
        }
        if (hero->f64C == 0 && row->f18 < hero->anim_frame) {
            if (hero->stick_magnitude > 0.8f) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                break;
            }
            if (row->f18 + 5 < hero->anim_frame || (hero->anim_flags & 2)) {
                hero->methods->set_state(hero, 0, 0, 0, 1);
            }
            break;
        }
        if (hero->state == 0x15) {
            if (hero->gadgets[0].item_id != 1) {
                hero->methods->set_state(hero, 0, 1, 0, 1);
                break;
            }
            if (hero->gadgets[0].f1A == 0 && hero->anim_frame < 59.0f && hero->anim_frame > 2.5f && hero->state_frames >= 0xA) {
                hero_snap_anim(hero, 0x2D, 8);
            }
        }
        break;
    }
    case 0x85:
        if (hero->anim_frame > 37.0f && hero->f64C == 0 && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
            pad_button_remap_for_player(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->f64C == 0 && hero->anim_frame > 37.0f) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
            hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, 15.0f, 0);
            break;
        }
        if (hero->state == 0x15 && hero->state_frames >= 0x43 && hero->anim_frame < 80.0f) {
            break;
        }
    case 0x79:
        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x72: {
        s32 frames;

        if (is_online_game.f0 != 1) {
            hero_check_hold_for_action_1(hero);
        }
        if (hero->walk_keep_gait != 0) {
            hero->walk_keep_gait = 0;
        }
        if (hero->f438 != 0 && hero->f2FC == 0) {
            hero->methods->set_state(hero, 0x78, 1, 0, 1);
            break;
        }
        if (hero->airborne_frames >= 7 && !(hero->previous_state_type == 0x12 && hero->is_wading != 0) && hero->ground_distance > 1.35f && hero_is_moving_toward_ground(hero) == 0) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        frames = hero->f3BC != 0 ? 1 : 9;
        if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), frames, 0, hero->pad) != 0 && (hero->airborne_frames < 8 || hero->airborne_stuck_frames != 0)) {
            hero_read_stick_movement(hero, 0, 1.0f);
            if (hero_try_start_jump(hero, frames, 1) == 0) {
                if (hero->stick_magnitude > 0.85f) {
                    s32 kind;
                    if (hero->strafe_timer != 0 || ((kind = hero->view_mode) == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0 && func_00515718(hero) != kind && func_00515718(hero) != 0xF)) {
                        if (hero->state != 0x10) {
                            hero->methods->set_state(hero, 7, 1, 0, 1);
                            break;
                        }
                    }
                    hero->methods->set_state(hero, 9, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 7, 1, 0, 1);
                }
                break;
            }
            break;
        }
        if (hero->airborne_frames != 0) {
            break;
        }
        pad_button_remap_for_player(8, hero->player_index);
        if (hero->state == 2) {
            if (hero->is_wading != 0) {
                hero->methods->set_state(hero, 0x72, 1, 0, 1);
            }
        } else if (hero->state == 0x72 && hero->is_wading == 0) {
            hero->methods->set_state(hero, 2, 1, 0, 1);
        }
        if (hero->rail_found != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        {
            s32 turned = hero_turn_exceeds_angle(hero, 0.034906585f);
            if (hero->state == 2) {
                if ((hero->stick_magnitude < 0.17f || hero->input_lock_timer != 0) && turned == 0 && (hero->walk_heading_held == 0 || __builtin_fabsf(hero->turn_angle) < 0.017453292f)) {
                    if (hero_end_weapon_action(hero) != 0) {
                        break;
                    }
                    if (hero->is_firing == 0 || hero->gadgets[0].item_id == 2 || hero->gadgets[0].item_id == 0xD || hero->gadgets[0].item_id == 0xB) {
                        if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                            s32 a;
                            hero->f1A0 = vector_limit_length(hero->f1A0, 0.025000002f);
                            hero->move_speed = (hero->move_speed < 0.025000002f ? hero->move_speed : 0.025000002f);
                            a = hero_get_weapon_anim(hero, 0);
                            if (hero->gadgets[0].item_id == 5 && hero->strafe_side < 2) {
                                hero_set_anim(hero, a, 0, 16.0f, 0);
                            } else {
                                hero_set_anim(hero, a, 0, -1.0f, 0);
                            }
                        }
                    } else {
                        hero_update_walk_anim(hero);
                    }
                } else {
                    hero_update_walk_anim(hero);
                }
            } else if (hero->state == 0x72) {
                if (hero->pad->f1D4 != 0) {
                    s32 slow = len_xy(hero->velocity.q) < scaled(seconds_per_frame.f0, 3.2f, hero->time_scale);
                    if ((slow & 0xFF) && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                        hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, 17.0f, 0);
                    }
                }
                hero->anim_speed = ((hero->speed * 35.0f > 0.6f ? hero->speed * 35.0f : 0.6f) < 1.05f ? (hero->speed * 35.0f > 0.6f ? hero->speed * 35.0f : 0.6f) : 1.05f);
            }
        }
        if (hero->f2F8 == 0 && hero->gadgets[1].item_id == 0x12 && hero->saved_offhand_item != 0) {
            hero->offhand_restore_requested = 1;
        }
        break;
    }
    case 0x7D: {
        s32 done;

        done = 0;
        if (hero->f2F8 != 0) {
            done = 1;
        }
        if (hero->state_frames >= 0x3D) {
            done = 1;
        }
        if (hero->is_firing != 0) {
            done = 1;
        }
        if (done) {
            if (hero->saved_offhand_item != 0) {
                hero->offhand_restore_requested = 1;
            }
            if (game_settings.fA8[hero->player_index] == 1) {
                vu0_q dir;
                dir = resized(hero->f40, hero->camera_height);
                dir = vu0_add_xyz(dir, hero->position.q);
                camera_place_at_heading(&hero->camera_axes, &dir, hero->rotation.f[2], 0.0f);
            }
            hero_play_sound(hero, 9, 0);
            hero->input_lock_timer = 0x1E;
            hero->methods->set_state(hero, 3, 0, 0, 1);
            hero_set_anim(hero, 0xA, 4, 11.0f, 0);
            break;
        }
        if (hero->f1E04 != 0) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
            hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, -2.0f, 0);
            break;
        }
        if (hero->f226 != 0 && blocked(hero)) {
            if (game_settings.fA8[hero->player_index] == 1) {
                vu0_q dir;
                dir = resized(hero->f40, hero->camera_height);
                dir = vu0_add_xyz(dir, hero->position.q);
                camera_place_at_heading(&hero->camera_axes, &dir, hero->rotation.f[2], 0.0f);
            }
            hero->methods->set_state(hero, 0x79, 1, 0, 1);
        }
        break;
    }
    case 0x64:
        if (D_0021EE28 != 0) {
            if (len_xyz(between(hero->scripted_walk_target.q, hero->position.q)) < 0.4f) {
                if (hero->speed < scaled(seconds_per_frame.f0, 2.7f, hero->time_scale)) {
                    hero->methods->set_state(hero, 0x66, 1, 0, 1);
                }
                break;
            }
        } else {
            if (len_xy(between(hero->scripted_walk_target.q, hero->position.q)) < 0.3f) {
                if (hero->speed < scaled(seconds_per_frame.f0, 2.7f, hero->time_scale) && angle_distance(hero->rotation.f[2], vu0_lane_w(hero->scripted_walk_target.q)) < 0.034906585f) {
                    hero->methods->set_state(hero, 0x66, 1, 0, 1);
                }
                break;
            }
        }
        hero_update_walk_anim(hero);
        break;
    case 0x65:
        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0x64, 1, 0, 1);
        }
        break;
    case 0x66:
        if (D_0021DE3C != 0) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
        if (hero->teleport_pending == 0 && ((hero->anim_flags & 2) || hero->scripted_walk_kind != 0)) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        if (hero->teleport_pending == 0 && len_xy(between(hero->scripted_walk_target.q, hero->position.q)) > 0.2f) {
            hero->methods->set_state(hero, 0x64, 1, 0, 1);
        }
        break;
    case 0x68: {
        if (hero->f1F70 < 3 && hero->state_frames > hero->f1F70 * 7 + 0xA) {
            vu0_q info;
            if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 7, &info, hero->pad) != 0) {
                hero->methods->set_state(hero, 0x69, 1, 0, 1);
            }
        }
        if (fell(hero, 0xAB)) {
            hero->health = 0.0f;
            if (is_online_game.f0 == 1) {
                hero_play_sound(hero, 0x3E, 0);
            } else {
                hero_play_sound(hero, 0x2B, 0);
            }
            hero_kill(hero, 0);
            return;
        }
        break;
    }
    case 0x7A:
        if (sank(hero, hero->position.q, 0x97)) {
            hero->health = 0.0f;
            hero_kill(hero, 1);
            return;
        }
        break;
    case 0x7B:
        if (sank(hero, hero->position.q, 0x65)) {
            hero->health = 0.0f;
            hero_kill(hero, 1);
            return;
        }
        break;
    case 0x92:
        if (is_online_game.f0 == 0) {
            RespawnPoint *spot;
            Moby *part;
            s32 i;

            if (hero->respawn_timer != 0) {
                timer_tick_short(&hero->respawn_timer);
                return;
            }
            hero->f2662 = 0;
            hero->attacker_team = -1;
            hero->moby->mode_flags &= 0x7FFF;
            hero->f266E = 0;
            hero_release_attachment(hero);
            hero->f2DF0 = 0;
            part = moby_get_damage_vars(hero->moby);
            if (part != NULL) {
                part->f3C = 1;
            }
            spot = respawn_point_get(hero);
            if (spot != NULL) {
                hero_teleport(hero, &spot->position, &spot->rotation, hero->respawn_timer != 0 ? 0 : 0x93, 1, 1, 1, 1);
            } else {
                hero_teleport(hero, &hero->spawn_position, &hero->spawn_rotation, hero->respawn_timer != 0 ? 0 : 0x93, 1, 1, 1, 1);
            }
            if (hero->respawn_timer == 0) {
                hero->respawn_timer = 0x14;
                hero->f2662 = 1;
            } else {
                hero->moby->alpha = 0x80;
                for (i = 0; i < 6; i++) {
                    Hero *p = (Hero *)((u8 *)hero + i * 0x50);
                    if (p->gadgets[0].moby != NULL) {
                        p->gadgets[0].moby->alpha = 0x80;
                    }
                    if (p->gadgets[0].second_moby != NULL) {
                        p->gadgets[0].second_moby->alpha = 0x80;
                    }
                }
            }
            if (is_online_game.f0 != 1) {
                hero_play_sound(hero, 0x2A, 0x10);
            } else {
                hero_play_sound(hero, 0x3B, 0x10);
            }
        }
        return;
    case 0x93:
        if (timer_tick_short(&hero->respawn_timer) != 0 || game_state == 2) {
            hero->methods->set_state(hero, 0, 1, 1, 1);
            hero->f39C = 0x2F;
        }
        break;
    case 0x6F:
        if (hero_attack_timings[hero->attack_index].f18 < hero->anim_frame) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        break;
    case 0x3:
        hero_check_hold_for_action_1(hero);
        if (hero->input_lock_timer == 0 && (hero->pad->pressed_buttons & pad_button_remap_for_player(0x40, hero->player_index))) {
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->input_lock_timer == 0) {
            pad_button_remap_for_player(8, hero->player_index);
        }
        if (hero->airborne_frames >= 9 && hero->ground_distance > 0.3f) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (hero->anim_flags & 2) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
        if (hero->rail_found != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        if (hero->stick_magnitude > 0.2f && hero->input_lock_timer == 0) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    case 0x4:
        if (hero->input_lock_timer == 0 && (hero->pad->held_buttons & pad_button_remap_for_player(4, hero->player_index)) && timer_tick(&hero->crouch_delay) != 0 && hero->state_frames > 0
            && (game_settings.fA8[hero->player_index] != 2 || hero->gadgets[0].item_id == 5) && hero->state_type != 0x14 && hero->methods->f50(hero) == 0) {
            hero->methods->set_state(hero, 1, 0, 0, 1);
            break;
        }
        if (!(hero->pad->held_buttons & pad_button_remap_for_player(4, hero->player_index)) && game_settings.fA8[hero->player_index] != 0) {
            hero->crouch_delay = 0xA;
        }
        if (hero->f438 != 0 && hero->f2FC == 0) {
            hero->methods->set_state(hero, 0x78, 1, 0, 1);
            break;
        }
        if (hero_try_jump_after_delay(hero) != 0) {
            break;
        }
        if (pad_pressed_within(0x80, 0xF, 0, hero->pad) != 0 && hero->gadgets[0].f1A == 0 && hero->gadgets[0].item_id == 1) {
            if (hero->carried_moby != 0) {
                hero_restore_current_weapon(hero, 0);
            } else {
                hero->methods->set_state(hero, 0x15, 1, 0, 1);
            }
        }
        if (hero->airborne_frames >= 9 && (hero->previous_state != 8 || hero->state_frames >= 0xF)) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
        }
        break;
    case 0x8C:
        if (hero->gadgets[0].item_id != 0xE) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
            break;
        }
        if (hero->f1F1C != 0) {
            if (hero->gadget_target != NULL) {
                hero->gadget_target->fBE |= 4;
            }
            hero->methods->set_state(hero, 0x8D, 1, 0, 1);
        }
        break;
    case 0x8D:
        if (hero->state_frames >= 0x5B) {
            hero->methods->set_state(hero, 0, 1, 0, 1);
        }
        break;
    case 0x23:
        if (moby_anim_passed_frame(hero->moby, 8.0f) != 0) {
            hero->methods->set_state(hero, 0x24, 1, 0, 1);
        }
        break;
    case 0x24: {
        s32 near;

        hero_set_anim_speed_to_frame(hero, 10.0f, hero->grapple_arrive_frames, 0.5f, -1.0f);
        if (hero->grapple_arrive_frames < 22.0f && hero->grapple_arrive_frames < 30.0f) {
            hero_set_anim(hero, 0x14, 0, 16.0f, 0);
        }
        near = 0;
        if (hero->sub_state == 1 && hero->grapple_pull_speed < 0.06666667f) {
            near = 1;
        }
        if (near) {
            hero->move_speed = (hero->grapple_pull_speed < 0.116666675f ? hero->grapple_pull_speed : 0.116666675f);
            if (hero->ground_distance < 0.3f) {
                hero->methods->set_state(hero, 0, 0, 0, 1);
                hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, 30.0f, 0);
                break;
            }
            if (hero->moby->anim_id == 0x14) {
                hero->methods->set_state(hero, 6, 0, 0, 1);
            } else {
                hero->methods->set_state(hero, 6, 0, 0, 1);
                hero_set_anim(hero, 0x14, 0, 17.0f, 0);
            }
            hero->coast_deceleration = scaled(seconds_per_frame_squared.f0, 42.0f, hero->time_scale);
            hero->f2DDC = 0;
            hero->fall_gravity = scaled(seconds_per_frame_squared.f0, 29.0f, hero->time_scale);
        }
        break;
    }
    case 0x25:
        if (!(hero->pad->held_buttons & hero->gadgets[0].button_mask)) {
            hero->move_speed = (hero->grapple_pull_speed < 0.116666675f ? hero->grapple_pull_speed : 0.116666675f);
            if (hero->ground_distance < 0.4f) {
                hero->methods->set_state(hero, 0, 1, 0, 1);
                break;
            }
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->f2DDC = 0;
        }
        break;
    case 0x2B:
        if (!(hero->pad->held_buttons & hero->gadgets[0].button_mask) && hero->state_frames >= 0xB) {
            hero->methods->set_state(hero, 0x2C, 1, 0, 1);
            hero->coast_deceleration = scaled(seconds_per_frame_squared.f0, 7.0f, hero->time_scale);
            hero->fall_gravity = scaled(seconds_per_frame_squared.f0, 27.0f, hero->time_scale);
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
    case 0x3F:
        if (hero->state == 0x3E) {
            hero->rail_hit_pending = 0;
        }
        if (hero->state == 0x2A) {
            hero->gadgets[0].f19 = 2;
        }
        if (hero->state != 0x3E) {
            s64 hit = 0;
            if (hero->f226 != 0) {
                f32 radius = 0.5f;
                f32 up = 0.02f;
                vu0_q probe;
                if (hero->state - 0x28 < 2) {
                    up = 0.45f;
                }
                turn_yz(&probe, vu0_join(vu0_pair_const_q(0x3E800000, 0), vu0_z_and_zero(up + radius)), -hero->rail_pitch, hero->rail_yaw);
                probe = vu0_add_xyz(probe, hero->position.q);
                if (coll_sphere_push(&probe, radius, 2, 0) != 0) {
                    if (coll_hit_moby[0] != NULL && coll_hit_moby[0]->class_id == 0x1212) {
                        coll_hit_moby[0]->fBE |= 4;
                    }
                    hit = 1;
                }
            }
            if (hit || hero->rail_hit_pending != 0) {
                hero->rail_hit_pending = 0;
                hero->methods->set_state(hero, 0x3E, 1, 0, 1);
                break;
            }
        }
        if (hero->state == 0x27) {
            if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
                if (hero->f4F8 != 0) {
                    hero->rail_jump_queued = 1;
                } else if (is_online_game.f0 != 1) {
                    hero->methods->set_state(hero, 0x28, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 7, 1, 0, 1);
                }
                break;
            }
            if (hero->rail_off_frames >= 6 || hero->rail_falling_frames >= 6) {
                if (hero->ground_distance > 8.0f) {
                    hero->input_lock_timer = 0x46;
                }
                hero->ledge_grab_cooldown = 0x46;
                hero->methods->set_state(hero, 6, 1, 0, 1);
                hero->ledge_grab_cooldown = 0x46;
                hero->f3FE = 8;
                break;
            }
            angle_distance(hero->view_camera->f18, angle_add(hero->rail_yaw, hero->rail_yaw_offset));
            if (angle_distance(hero->view_camera->f18, angle_add(hero->rail_yaw, hero->rail_yaw_offset)) > 2.0943952f) {
                if (angle_sub(hero->stick_angle, angle_add(hero->rotation.f[2], hero->f9C8)) > 0.0f) {
                    hero->rail_turn_direction = -1;
                } else {
                    hero->rail_turn_direction = 1;
                }
                hero->rail_yaw_offset = angle_add(hero->rail_yaw_offset, 3.1415927f);
                hero->methods->set_state(hero, 0x3F, 1, 0, 1);
                break;
            }
            if (hero->rail_off_frames == 0 && hero->rail_falling_frames == 0) {
                pad_pressed_within(0x80, 0xA, 0, hero->pad);
            }
            if (hero->f4FC != 0) {
                if (hero->rail_jump_queued != 0) {
                    f32 y;
                    hero->methods->set_state(hero, 0x28, 1, 0, 1);
                    hero->rail_jump_targeted = 1;
                    y = ballistic_launch_speed(hero->position.q, hero->rail_jump_target, 0, hero->f1B4, -hero->jump_gravity);
                    {
                        y = ballistic_descent_height(0, vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(y)), 0, hero->jump_gravity);
                    }
                    hero->jump_height_min = y;
                    hero->jump_gravity = hero->f508;
                    hero->jump_height = y;
                    hero->jump_height_max = y + 0.05f;
                }
            }
            hero->f4F8 = 0;
            hero->f4FC = 0;
        } else if (hero->state == 0x2A) {
            if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 5, 0, hero->pad) != 0 && hero_attack_timings[hero->attack_index].chain_start_frame <= hero->anim_frame) {
                hero->methods->set_state(hero, 0x28, 1, 0, 1);
                break;
            }
            if (hero->rail_off_frames == 0 && hero->rail_falling_frames == 0) {
                pad_pressed_within(0x80, 0xA, 0, hero->pad);
            }
            if (hero_attack_timings[hero->attack_index].f18 < hero->anim_frame) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
                break;
            }
            if (hero->rail_off_frames >= 6 || hero->rail_falling_frames >= 6) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
                hero->f3FE = 8;
                hero->ledge_grab_cooldown = 0x46;
            }
        } else if (hero->state - 0x28 < 2 || hero->state == 0x3F) {
            if ((hero->rail_off_frames >= 6 || hero->rail_jump_targeted != 0) && hero->rail_found != 0 && vu0_lane_z(hero->position.q) - vu0_lane_z(hero->rail_position.q) < 0.35f) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
                break;
            }
            if (hero->rail_off_frames >= 6) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
                break;
            }
            if (hero->state == 0x28 && hero->state_frames < 0xA && hero->jump_falling == 0 && hero->stick_magnitude > 0.5f && hero->is_switching_rail == 0) {
                hero_read_stick_movement(hero, 0, 1.0f);
                if (angle_distance(angle_distance(hero->stick_angle, hero->rail_yaw), 1.5707964f) < 1.2217305f) {
                    f32 side = angle_add(hero->rail_yaw, 1.5707964f);
                    f32 r;
                    f32 lim;
                    if (angle_distance(hero->stick_angle, side) > 1.5707964f) {
                        side = angle_add(hero->rail_yaw, -1.5707964f);
                    }
                    lim = 4.5f;
                    for (r = 2.0f; r <= lim; r += 0.75f) {
                        vu0_q p;
                        s32 idx;
                        f32 t;
                        f32 none;
                        f32 unused;
                        s32 path;
                        vu0_q cross;
                        s32 e0;
                        s32 e4;
                        s32 e8;

                        copy_to(&p, &hero->position.q);
                        idx = hero->rail_point;
                        t = hero->rail_t;
                        /* FAKEMATCH: none is 0.0f. The disc multiplies by it, but -ffast-math makes GCC fold f1B0 * 0.0f in
                         * three passes, and loop.c moves a plain 0.0f in front of the loop. An empty asm with two outputs
                         * hides the value from both: the first alternative is taken, and loads it; the second one is never
                         * chosen ("!"), but keeps the 0.0f in the operand. */
                        __asm__("" : "=f,!r"(none), "=f,f"(unused) : "0,F"(0.0f));
                        if (rail_step(hero->rail, &p, &idx, &t, hero->speed * none, hero->rail_loops) != 0) {
                            vu0_q ahead = vu0_scale_xyz(hero->f150.q, vu0_lit_x(48.0f));
                            add_to(&p, &hero->position.q, &ahead);
                        }
                        move_polar(&p, side, r);
                        if (hero_find_rail(hero, p, &path, &cross, &e0, &e4, &e8, hero->rail, 0, 1) != 0) {
                            hero->next_rail_point = hero->rail_point;
                            hero->next_rail = hero->rail;
                            hero->next_rail_t = hero->rail_t;
                            hero->next_rail_loops = hero->rail_loops;
                            hero->next_rail_position = hero->rail_position.q;
                            hero->rail = path;
                            hero->rail_loops = e8;
                            path_project_point(path, &hero->position, &hero->rail_position, &hero->rail_point, &hero->rail_t, e8, 999.0f, 2.0f, none);
                            hero->is_switching_rail = 1;
                            hero->rail_switch_frames = 0;
                            hero->methods->set_state(hero, 0x29, 1, 0, 1);
                            break;
                        }
                    }
                }
            }
            if (hero->takeoff_frames < hero->state_frames && hero_get_point_height(hero, &hero->velocity) < 0.001f) {
                hero->jump_falling = 1;
            }
            if (hero->state_frames >= hero->takeoff_frames + 1 && hero->state_frames < hero->takeoff_frames + 9 && hero->jump_falling == 0 && hero->f64C == 0) {
                s32 span;
                hero_predict_rise_peak(hero, &hero->position, &hero->velocity, &span, hero->jump_gravity);
                hero_set_anim_speed_to_frame(hero, hero->jump_rise_anim_frame, span, 0.5f, 0.25f);
                if (hero->is_switching_rail != 0) {
                    hero->anim_speed = ((hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) > 0.5f ? (hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) : 0.5f);
                }
            } else if (hero->jump_falling != 0 && hero->jump_landed_frames == 0) {
                hero->jump_frames_to_land = 0x1E;
                if (hero->rail_off_frames == 0) {
                    hero->jump_frames_to_land = hero_ticks_until_landing(hero, 60.0f, hero->jump_gravity, vu0_lane_z(hero->rail_position.q));
                }
                if (hero->jump_frames_to_land != 0) {
                    hero_set_anim_speed_to_frame(hero, hero->jump_land_anim_frame, hero->jump_frames_to_land, 0.5f, 0.25f);
                }
                if (hero->is_switching_rail != 0) {
                    hero->anim_speed = ((hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) > 0.5f ? (hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) : 0.5f);
                }
                if (hero->rail_off_frames == 0 && hero->rail_falling_frames == 0 && hero->ground_distance < 0.5f) {
                    f32 z = vu0_lane_z(hero->position.q);
                    f32 next = z + vec_z(hero->velocity.q);
                    f32 floor = vu0_lane_z(hero->rail_position.q);
                    s32 landed = next < floor;
                    if (landed & 0xFF) {
                        hero->anim_speed = 1.0f;
                        hero->jump_landed_frames = 1;
                        hero->velocity.q = vu0_set_z(hero->velocity.q, vu0_float_x(floor - z));
                    }
                }
                if (vu0_lane_z(hero->position.q) - vu0_lane_z(hero->rail_position.q) < -2.5f) {
                    hero->methods->set_state(hero, 6, 1, 0, 1);
                    hero->input_lock_timer = 0x46;
                    hero->f3FE = 8;
                    hero->ledge_grab_cooldown = 0x46;
                    break;
                }
            }
            if (hero->f56C != 0) {
                hero->methods->set_state(hero, 0x73, 1, 0, 1);
                break;
            }
            if (hero->jump_landed_frames != 0) {
                hero->state = 0x27;
                hero->jump_landed_frames = hero->jump_landed_frames + hero->time_scale;
                hero_set_anim(hero, 0x6B, 0, 10.0f, 0);
            } else if (hero->rail_off_frames != 0 && hero->airborne_frames == 0 && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                hero_set_anim(hero, 0x15, 4, 6.0f, 0);
            }
        } else if (hero->state == 0x3E) {
            s32 near;
            if (vu0_lane_z(hero->velocity.q) > 0.0f) {
                s32 span;
                f32 rate = scaled(seconds_per_frame_squared.f0, 23.0f, hero->time_scale);
                hero_predict_rise_peak(hero, &hero->position, &hero->velocity, &span, rate);
                hero_set_anim_speed_to_frame(hero, 9.0f, span, 0.5f, -1.0f);
            }
            if (hero->rail_off_frames != 0 && hero->f2F0 != 0) {
                if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0x15, 4, 6.0f, 0);
                }
                break;
            }
            if (hero->anim_flags & 2) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
                break;
            }
            near = 0;
            if (hero->state_frames >= 0xB && vu0_lane_z(hero->velocity.q) < 0.0f && __builtin_fabsf(vu0_lane_z(hero->position.q) - vu0_lane_z(hero->rail_position.q)) < 0.3f) {
                near = 1;
            }
            if (near & 0xFF) {
                hero->methods->set_state(hero, 0x27, 1, 0, 1);
            }
        }
        break;
    case 0x17:
        if (hero->anim_frame > 12.0f) {
            hero->methods->set_state(hero, 0x18, 0, 0, 1);
        }
        break;
    case 0x18: {
        if ((hero->anim_flags & 2) && hero->moby->anim_id == 0x46) {
            hero_set_anim(hero, 0x47, 0, 5.0f, 0);
        }
        hero_read_stick_movement(hero, 0, 1.0f);
        if (hero_find_ledge(hero, &hero->position, &hero->rotation, 0) == 0) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->ledge_grab_cooldown = 0x1E;
            break;
        }
        if ((hero->stick_magnitude > 0.5f && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 9, 0, hero->pad) != 0 && angle_distance(hero->stick_angle, hero->rotation.f[2]) > 2.3561945f) || (hero->pad->pressed_buttons & pad_button_remap_for_player(8, hero->player_index))) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->weapons_disabled = 1;
            hero->ledge_grab_cooldown = 0xA;
            break;
        }
        if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 0x11, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x1B, 1, 0, 1);
            break;
        }
        if (hero->stick_magnitude > 0.5f && angle_distance(hero->stick_angle, angle_add(hero->rotation.f[2], 1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = hero->position.q;
            add_polar(q, angle_add(hero->rotation.f[2], 1.5707964f), 0.3f);
            if (hero_find_ledge(hero, q, &hero->rotation, 0) != 0) {
                hero->methods->set_state(hero, 0x19, 1, 0, 1);
            }
        } else if (hero->stick_magnitude > 0.5f && angle_distance(hero->stick_angle, angle_add(hero->rotation.f[2], -1.5707964f)) < 0.7853982f) {
            vu0_q p;
            vu0_q *q = &p;
            p = hero->position.q;
            add_polar(q, angle_add(hero->rotation.f[2], -1.5707964f), 0.3f);
            if (hero_find_ledge(hero, q, &hero->rotation, 0) != 0) {
                hero->methods->set_state(hero, 0x1A, 1, 0, 1);
            }
        }
        break;
    }
    case 0x19:
    case 0x1A: {
        f32 side = 1.5707964f;
        vu0_q p;
        vu0_q *q = &p;

        p = hero->position.q;
        if (hero->state == 0x1A) {
            side = -1.5707964f;
        }
        add_polar(q, angle_add(hero->rotation.f[2], side), 0.3f);
        hero_read_stick_movement(hero, 0, 1.0f);
        if ((hero->stick_magnitude < 0.5f || angle_distance(hero->stick_angle, angle_add(hero->rotation.f[2], side)) > 0.7853982f || hero_find_ledge(hero, q, &hero->rotation, 0) == 0)
            && (hero->anim_flags & 2)) {
            hero->methods->set_state(hero, 0x18, 1, 0, 1);
            break;
        }
        if (hero->stick_magnitude > 0.5f && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 9, 0, hero->pad) != 0 && angle_distance(hero->stick_angle, hero->rotation.f[2]) > 2.3561945f) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            hero->weapons_disabled = 1;
            hero->ledge_grab_cooldown = 0x28;
            break;
        }
        if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 9, 0, hero->pad) != 0) {
            hero->methods->set_state(hero, 0x1B, 1, 0, 1);
        }
        break;
    }
    case 0x78:
        if (hero->is_local != 0 && hero->state_frames >= 0x12D) {
            hero_take_damage(hero, 50.0f);
            hero->methods->set_state(hero, 0x76, 0, 0, 0);
            hero_kill(hero, 1);
        }
        if (hero->f438 == 0) {
            if (hero->airborne_frames != 0) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            } else {
                hero->methods->set_state(hero, 0, 1, 0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if (hero->sub_state == 0 && (hero->state_frames >= 0x12 || hero->ground_distance > 1.75f)) {
            hero_set_anim(hero, 0x14, 0, 16.0f, 0);
            hero->sub_state = 1;
            if (hero->state == 0x2C) {
                hero->f2DDC = 7;
            } else {
                hero->f2DDC = 0;
            }
        }
        if (hero->airborne_frames == 0) {
            s32 hard;
            vu0_q low;

            hero_play_surface_step_effect(hero);
            low = vu0_const_x(0xBE19999A);
            hero->f150.q = max_z(hero->f150.q, low);
            hero->velocity.q = max_z(hero->velocity.q, low);
            if (hero->health <= 0.0f) {
                hero->methods->set_state(hero, 0x39, 1, 0, 1);
                break;
            }
            hard = 1;
            if (hero->f2EC != 0) {
                hard = 0;
            }
            if (hero->state_frames >= 0x5A) {
                if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0x15, 4, 6.0f, 0);
                }
                if (hard) {
                    hero->input_lock_timer = 0x16;
                }
                func_00523B00(hero, 0xA, 4, 0, 1, 0.022f, 0.004f);
                break;
            }
            if (hero->sub_state == 1) {
                if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0x15, 9, -1.0f, 0);
                }
                hero_set_point_height(hero, &hero->f1A0, &hero->f1A0, 0.0f);
                hero->f1A0 = vector_limit_length(hero->f1A0, 0.116666675f);
                hero->input_lock_timer = 7;
                if (hero->previous_state == 0x2C) {
                    hero->input_lock_timer = 0xA;
                }
                if (hard && hero->state_frames >= 0x33) {
                    hero->input_lock_timer = 0x12;
                }
                func_00523B00(hero, 0xA, 2, 0, 1, 0.019f, 0.002f);
                break;
            }
            if (hero->stick_magnitude > 0.5f && hero->input_lock_timer == 0) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                func_00523B00(hero, 7, 2, 0, 1, 0.016f, 0.002f);
                break;
            }
            if (hero->f1B4 > 0.050000004f) {
                if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 0xA, 0, 12.0f, 0);
                    hero->f1A0 = vector_limit_length(hero->f1A0, 0.12833333f);
                }
                break;
            }
            hero->methods->set_state(hero, 0, 1, 0, 1);
            func_00523B00(hero, 5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if (hero->health <= 0.0f) {
            break;
        }
        if ((hero->pad->held_buttons & pad_button_remap_for_player(0x40, hero->player_index)) && hero->f2E2C == 0 && hero->input_lock_timer == 0 && hero->ground_distance > 0.6f) {
            hero->methods->set_state(hero, 8, 1, 0, 1);
            break;
        }
        if (hero->airborne_stuck_frames >= 0x15) {
            if (hero_try_start_jump(hero, hero->f3BC != 0 ? 1 : 6, 0) != 0) {
                break;
            }
            if (hero->is_local != 0) {
                s32 i;
                for (i = 0; i < 10; i++) {
                    vu0_q dir;
                    vu0_q out;
                    f32 a;
                    random_seed_set(hero->packet_number);
                    if (i < 4) {
                        a = i * 1.5707964f;
                    } else {
                        a = rand_angle();
                    }
                    turn_about(&dir, hero->f20, hero->f40, a);
                    dir = resized(dir, 0.3f);
                    out = resized(dir, 0.75f);
                    out = vu0_add_xyz(out, hero->fF0);
                    if (coll_test_line(&hero->fF0, &out, 2, 0, 0) == 0) {
                        hero->pushed = 1;
                        dir = vu0_scale_xyz(dir, vu0_const_x(0xBF800000));
                        hero->push_velocity = dir;
                        break;
                    }
                }
            }
        }
        if (hero->ledge_found != 0) {
            hero->methods->set_state(hero, 0x17, 1, 0, 1);
            break;
        }
        if (hero->rail_found != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
        }
        break;
    case 0x76:
    case 0x7E:
        if (hero->state_frames >= 0x79) {
            hero->health = 0.0f;
            hero_kill(hero, 1);
            return;
        }
        break;
    case 0x8F:
        if (hero->ground_distance < 3.0f) {
            hero->methods->set_state(hero, 8, 1, 0, 1);
        }
        break;
    case 0x8:
        if (hero->state_frames >= 0x1F && hero->f3FC == 0 && !(hero->pad->held_buttons & pad_button_remap_for_player(0x40, hero->player_index)) && !(hero->pad->f1C0 & pad_button_remap_for_player(0x40, hero->player_index))) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (hero->ledge_found != 0) {
            hero->methods->set_state(hero, 0x17, 1, 0, 1);
            break;
        }
        if (hero->airborne_frames != 0) {
            if (hero->ground_distance < 0.4f) {
            } else {
                break;
            }
        }
        if (hero->state_frames < 0xA) {
            hero->f3BC = 0xC - hero->state_frames;
        }
        hero_read_stick_movement(hero, 0, 1.0f);
        if (hero->previous_state == 0x10 && hero->state_frames < 4) {
            if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
                hero_set_anim(hero, 9, 0, -1.0f, 0);
                hero->input_lock_timer = 0x22;
            }
            break;
        }
        if (hero_gait_speed_bands.fC * hero->speed_scale < hero->target_speed && angle_distance(hero->stick_angle, hero->rotation.f[2]) < 1.5707964f) {
            if (hero->f432 != 0 || hero->is_wading != 0) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                break;
            }
            hero->methods->set_state(hero, 2, 0, 0, 1);
            if (hero->state == 2) {
                hero->sub_state = 1;
                hero_set_anim(hero, 7, 2, 8.0f, 0);
                hero->walk_keep_gait = 1;
            }
            func_00523B00(hero, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (hero_gait_speed_bands.fC * hero->speed_scale < hero->target_speed) {
            if (hero->f432 != 0 || hero->is_wading != 0) {
                hero->methods->set_state(hero, 2, 1, 0, 1);
                break;
            }
            hero->methods->set_state(hero, 2, 0, 0, 1);
            if (hero->state == 2) {
                hero->sub_state = 1;
                hero_set_anim(hero, 7, D_00220BC4, 12.0f, 0);
            }
            func_00523B00(hero, 5, 2, 1, 0, 0.016f, 0.002f);
            break;
        }
        if (hero->airborne_frames == 0) {
            if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
                hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, -2.0f, 0);
                func_00523B00(hero, 5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
            hero_set_anim(hero, 0xE, 0x17, 9.0f, 0);
            func_00523B00(hero, 5, 2, 0, 1, 0.016f, 0.002f);
        }
        break;
    case 0x7:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1B:
    case 0x38:
    case 0x69:
    case 0x70:
    case 0x83: {
        s32 slam;
        s32 kind;

        if (hero->f1D9E != 0) {
            s32 n = hero_get_step_offset_from_direction(hero);
            if (n > 0 && (hero->state_frames < n || hero->jump_landed_frames != 0) && hero->f2F0 != 0 && (hero->state != 0xB || pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 7, 0, hero->pad) != 0)) {
                s32 can = 1;
                if (hero->state == 0x1B || hero->jump_landed_frames != 0) {
                    can = pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 7, 0, hero->pad) == 0 ? 0 : can;
                }
                if (game_settings.fA8[hero->player_index] == 2) {
                    can = hero->strafe_side == 3 ? 0 : can;
                }
                if (hero->state == 0xB) {
                    can = hero->jump_landed_frames == 0 ? 0 : can;
                }
                if (can && pad_pressed_within(0x1F000, 5, 0, hero->pad) != 0) {
                    pad_button_remap_for_player(8, hero->player_index);
                }
            }
        }
        if (hero->state == 0x1B && hero->state_frames >= 0x15 && hero->wall_distance > 0.7f) {
            hero->weapons_disabled = 0;
            hero->item_switch_blocked = 0;
        }
        if (hero->state_frames < 7) {
            pad_pressed_within(pad_button_remap_for_player(8, hero->player_index), 2, 0, hero->pad);
        }
        if (hero->rail_found != 0) {
            hero->methods->set_state(hero, 0x27, 1, 0, 1);
            break;
        }
        if (hero->jump_max_frames < hero->state_frames && hero->jump_landed_frames == 0) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (stalled(hero)) {
            hero_stop_sound(hero, 0x19);
            hero->methods->set_state(hero, 0x79, 1, 0, 1);
            break;
        }
        slam = 0;
        if (hero->state == 0xE && hero->anim_frame < 30.0f) {
            slam = 1;
        }
        if (hero->state_frames <= hero->takeoff_frames) {
            break;
        }
        if (hero->state_frames == hero->takeoff_frames + 1) {
            if (hero->jump_curve_active != 0) {
                f32 span = hero->jump_curve_start_frame - hero->state_frames;
                if (span > 0.0f) {
                    hero_set_anim_speed_to_frame(hero, hero->jump_curve_start_anim_frame, span, hero->jump_anim_rate_scale, -1.0f);
                }
            } else if (hero->state != 0xE) {
                s32 n;
                hero_predict_rise_peak(hero, &hero->position, &hero->velocity, &n, hero->jump_gravity);
                hero_set_anim_speed_to_frame(hero, hero->jump_rise_anim_frame, n, hero->jump_anim_rate_scale, -1.0f);
                hero->anim_speed = (hero->anim_speed < 1.5f ? hero->anim_speed : 1.5f);
            }
            break;
        }
        if (hero->jump_curve_active != 0 && hero->state_frames >= hero->jump_curve_start_frame && hero->state_frames < hero->jump_curve_end_frame) {
            f32 span = hero->jump_curve_anim_end_frame - hero->jump_curve_start_frame;
            if (span > 0.0f) {
                hero_set_anim_speed_to_frame(hero, hero->jump_rise_anim_frame, span, hero->jump_anim_rate_scale, -1.0f);
            }
            break;
        }
        if (hero->f2E8 == 1) {
            hero_play_sound(hero, 0xC, 0);
            hero_spawn_splash(hero, 3, 0x18, 1);
        }
        if (hero->jump_landed_frames != 0) {
            hero->jump_landed_frames = hero->jump_landed_frames + hero->time_scale;
        } else if (hero->airborne_frames == 0 && hero->jump_falling != 0 && !slam) {
            hero_play_surface_step_effect(hero);
            hero->jump_landed_frames = 1;
            hero->f2E41 = 0;
            if (hero->stick_magnitude < 0.2f) {
                hero->move_speed = (hero->move_speed < 0.041666668f ? hero->move_speed : 0.041666668f);
            }
            func_00523B00(hero, 5, 2, 0, 1, 0.016f, 0.002f);
            {
                s32 frame = (s32)hero->jump_recover_anim_frame + 2;
                if (hero->anim_frame < hero->jump_land_anim_frame - 1.5f) {
                    hero_set_anim(hero, hero_moby->anim_id, frame, 7.0f, 0);
                }
            }
        }
        if (hero->jump_landed_frames != 0) {
            hero->anim_speed = 1.0f;
        } else {
            if (hero->jump_falling != 0) {
                if (hero_moby->anim_frame < hero->jump_recover_anim_frame) {
                    if (hero->state == 0xE && hero->anim_frame < 37.0f) {
                        math_approach(&hero->anim_speed, 1.0f, 0.15f);
                    } else {
                        hero->jump_frames_to_land = hero_ticks_until_landing(hero, 60.0f, hero->jump_gravity, -1.0f);
                        hero_set_anim_speed_to_frame(hero, hero->jump_land_anim_frame, hero->jump_frames_to_land, hero->jump_anim_rate_scale, 0.2f);
                    }
                    if (!slam) {
                        s32 frame = (s32)hero->jump_recover_anim_frame + 2;
                        if (hero->anim_speed > 1.8f) {
                            hero_set_anim(hero, hero_moby->anim_id, frame, hero->jump_frames_to_land + 3, 0);
                        }
                    }
                    hero->anim_speed = ((hero->anim_speed > 0.2f ? hero->anim_speed : 0.2f) < 2.7f ? (hero->anim_speed > 0.2f ? hero->anim_speed : 0.2f) : 2.7f);
                }
                if (hero->state == 9 && hero->jump_land_anim_frame - hero->anim_frame > 6.0f && (hero_moby->anim_id == 0xC ? 1 : hero_moby->anim_id == 0xD)
                    && hero->target_speed < times(times(hero_gait_speed_bands.f18, 0.016666668f), 0.1f) * hero->speed_scale && hero->f1B4 < 0.041666668f) {
                    f32 rate = 9.0f / hero->anim_speed;
                    hero_set_anim(hero, 0xE, ((s32)hero->anim_frame + 4) / 2, (rate < 10.0f ? rate : 10.0f), 0);
                    hero->state = 7;
                }
                if ((s32)hero->anim_frame == (s32)hero->jump_land_anim_frame) {
                    if (hero->ground_distance > 1.25f) {
                        hero->methods->set_state(hero, 6, 1, 0, 1);
                    } else {
                        hero->moby->f48 = 0;
                        hero->anim_speed = 0.0f;
                    }
                }
            }
        }
        if (hero->jump_landed_frames != 0) {
            if (hero->state == 0xA) {
                if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
                    hero_set_anim(hero, 9, 0, -2.0f, 0);
                    hero->f1A0 = vu0_scale_xyz(hero->f1A0, vu0_const_x(0x3F4CCCCD));
                }
                break;
            }
            if (hero->f438 == 0 && hero->input_lock_timer == 0 && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 8, 0, hero->pad) != 0 && hero->airborne_frames < 4) {
                if ((hero->strafe_timer != 0 || ((kind = hero->view_mode) == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0 && func_00515718(hero) != kind && func_00515718(hero) != 0xF)) && hero->state != 0x10 && hero->stick_magnitude > 0.9f && hero_get_stick_direction(hero) != 2 && (game_settings.fA8[hero->player_index] != 2 || hero->strafe_side != 3)) {
                    hero->methods->set_state(hero, 0xB, 1, 0, 1);
                } else if (hero_gait_speed_bands.fC * hero->speed_scale < hero->target_speed && angle_distance(hero->stick_angle, hero->rotation.f[2]) < 1.0471976f
                           && times(times(hero_gait_speed_bands.f18 * hero->speed_scale, 0.016666668f), 0.85f) < hero->f1B4) {
                    hero->methods->set_state(hero, 9, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 7, 1, 0, 1);
                }
                break;
            }
        }
        if (hero->jump_landed_frames >= 2 && hero->state != 0xA) {
            hero_check_start_walking(hero);
        } else if (hero->jump_falling != 0 && hero->state_frames >= hero->jump_fall_min_frames && hero->ground_distance > hero->jump_fall_height) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
        }
        if (hero->state == 0x10 && hero->state_frames >= 0x3D && hero->ground_distance > 1.5f) {
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if ((hero->state == 0xA || hero->state == 0x10) && hero->state_frames >= 0x1A && hero->f2FA != 0) {
            hero->jump_glide_delay_frames = 0x14;
        }
        {
            s32 wait = hero->state == 0x10 ? 8 : 0x14;
            s32 n;
            if (hero->state == 0xE && hero->ground_distance > 4.0f) {
                if (hero->jump_falling == 0 && hero->anim_speed < 1.3f) {
                    math_approach(&hero->anim_speed, 1.3f, 0.1f);
                }
                wait = 0x11;
                hero->jump_glide_delay_frames = 0x11;
            }
            n = hero->state_frames - 4;
            n = n < 2 ? 2 : n;
            n = n > 0x1E ? 0x1E : n;
            if (hero->jump_landed_frames == 0 && hero->jump_blocks_air_moves == 0) {
                if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), n, 0, hero->pad) != 0 || hero->state == 0xE || hero->state == 0xF || hero->state == 0xD) {
                if (hero->state != 0xE && (hero->f438 == 0 || (hero->ground_distance < 0.4f) == 0) && hero->jump_can_double != 0
                    && hero->state_frames >= 0xB && (hero->jump_falling == 0 || (hero->ground_distance > 0.7f && fabs_asm(hero_get_point_height(hero, &hero->velocity)) < 0.09666667f))) {
                    hero->methods->set_state(hero, 0xE, 1, 0, 1);
                } else if (hero->f2E2C == 0 && (hero->pad->held_buttons & pad_button_remap_for_player(0x40, hero->player_index)) && wait < hero->state_frames && hero->jump_glide_delay_frames < hero->state_frames) {
                    f32 h = 0.6f;
                    if (hero->state == 9 || hero->state == 7) {
                        h = 1.0f;
                    }
                    if (hero->state == 0xE) {
                        h = 1.5f;
                    }
                    if (h < hero->ground_distance) {
                        hero->methods->set_state(hero, 8, 1, 0, 1);
                    }
                }
                }
            }
        }
        if (hero->ledge_found != 0 && hero->state != 0xB) {
            hero->methods->set_state(hero, 0x17, 1, 0, 1);
        }
        break;
    }
    case 0x90:
        if (hero->state_frames >= 0x29) {
            if (hero->health <= 0.0f) {
                hero->methods->set_state(hero, 0x39, 1, 0, 1);
            } else {
                hero->methods->set_state(hero, 0, 1, 0, 1);
            }
        }
        break;
    case 0x16:
        if (hero->anim_frame > 16.0f && hero->airborne_frames != 0 && hero->ground_distance > 1.0f) {
            if (hero->previous_state == 0x8F) {
                if (hero->health <= 0.0f) {
                    hero->methods->set_state(hero, 0x76, 1, 0, 1);
                    break;
                }
                hero->methods->set_state(hero, 0x8F, 0, 0, 1);
                hero_set_anim(hero, 0x6F, 0, 11.0f, 0);
                break;
            }
            hero->methods->set_state(hero, 6, 1, 0, 1);
            break;
        }
        if (hero->state_frames >= 0x1C) {
            if (hero->health <= 0.0f) {
                if (hero->death_surface != 0) {
                    hero->methods->set_state(hero, 0x7B, 1, 0, 1);
                } else if (hero->previous_state == 0x8F) {
                    hero->methods->set_state(hero, 0x76, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 0x39, 1, 0, 1);
                }
                break;
            }
            if (hero->crouch_kept != 0) {
                hero->methods->set_state(hero, 0x1D, 1, 0, 1);
                break;
            }
            if (hero->previous_state == 0x8F) {
                hero->methods->set_state(hero, 0x8F, 1, 0, 1);
                break;
            }
            hero_scale_velocities(hero, 0.2f);
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    case 0x8E:
        if (hero->anim_flags & 2) {
            hero_set_anim(hero, 0x36, 0, 2.0f, 0);
        }
        if (hero->state_frames >= 0x3D || (hero->is_local == 0 && hero->state_frames >= 0x29)) {
            hero_kill(hero, 0);
        }
        break;
    case 0x1:
    case 0x1D: {
        s32 now;

        if (hero->airborne_frames >= 5 && hero->ground_distance > 0.4f) {
            if (hero->previous_state != 8 || hero->state_frames >= 0xF) {
                hero->methods->set_state(hero, 6, 1, 0, 1);
            }
            break;
        }
        if (hero->crouch_throwing != 0) {
            if (hero->anim_frame > 34.0f || hero->gadgets[0].item_id != 1) {
                hero->crouch_throwing = 0;
            }
            if (hero_anim_passed_frame(hero, 32.0f) != 0) {
                hero_throw_held_item(hero);
            }
            break;
        }
        now = hero_moby->anim_id;
        if (now != hero_get_weapon_anim(hero, 0) && (hero->anim_flags & 2) && !firing(hero)) {
            hero->is_firing = 0;
            hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, -2.0f, 0);
        }
        if (hero->f2658 == 0 || hero->f2662 != 0) {
            if (hero->crouched == 0) {
                pad_button_remap_for_player(8, hero->player_index);
            }
            if (!(hero->pad->held_buttons & pad_button_remap_for_player(8, hero->player_index)) && hero->moby->anim_id != 0 && hero->moby->anim_id != 6) {
                hero->crouched = 0;
            }
        }
        if (!(hero->pad->held_buttons & pad_button_remap_for_player(4, hero->player_index)) || (hero->is_local != 0 && map_selection_is_active_forward(hero->methods->get_player_index(hero)) != 0)) {
            s32 want;
            s32 frames;

            pad_button_remap_for_player(8, hero->player_index);
            if (game_settings.fA8[hero->player_index] != 0) {
                hero->crouch_delay = 0x14;
            }
            hero->methods->set_state(hero, 0, 0, 0, 1);
            want = hero_get_weapon_anim(hero, 1);
            if (hero->gadgets[0].item_id == 1) {
                want = hero->gadgets[0].f1A == 0 ? want : 0x2D;
            }
            frames = hero->moby->anim_id == 0x2D ? 0xC : 8;
            if (hero->moby->anim_id != want) {
                if (want == 0x2D) {
                    hero->methods->set_state(hero, 0x15, 1, 0, 1);
                    hero_set_anim(hero, 0x2D, 1, frames, 0);
                } else {
                    hero_set_anim(hero, want, 0, frames, 0);
                }
            }
            D_003D7478[0] = 0;
        }
        break;
    }
    case 0x1F:
        if (hero->gadgets[0].moby != NULL && hero->f64C == 0 && hero->anim_frame > 20.0f) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    case 0x22:
        if (hero->anim_frame > 19.0f && pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), 0xB, 0, hero->pad) != 0) {
            pad_button_remap_for_player(8, hero->player_index);
            hero->methods->set_state(hero, 7, 1, 0, 1);
            break;
        }
        if (hero->anim_frame >= 21.0f) {
            hero->methods->set_state(hero, 0, 0, 0, 1);
        }
        break;
    }
end:
    if (previous_state_type != hero->state_type) {
        hero_stop_moby_loop_sounds(hero);
    }
    if (previous_sub_state != hero->sub_state) {
        hero->f378 = 0;
    }
    if (previous_anim != hero_moby->anim_id) {
        hero->f37C = 0;
    }
}
