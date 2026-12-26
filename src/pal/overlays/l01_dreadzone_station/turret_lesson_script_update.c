/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* Numbers of the objects, places and players that take part, and what the lesson remembers. */
typedef struct {
    s32 hero_index;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24[3];
    s32 f30;
    u8 pad34[4];
    f32 f38;
    u8 f3C;
    u8 pad3D[0x42 - 0x3D];
    s16 line_delay;
    struct Moby *target;
    struct Player *hero;
    u8 *saved_pad;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
} TurretLessonVars;

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x69 - 0x36];
    u8 state_type;
    s16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    TurretLessonVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad000[0x100];
    f32 stick_x;
    f32 stick_y;
    u8 pad108[0x551 - 0x108];
    u8 f551;
} PadState;

typedef struct Player {
    u8 pad0000[0xA0];
    vu0_q position;
    u8 pad00B0[0x1A60 - 0xB0];
    vu0_q look_direction;
    u8 pad1A70[0x26E4 - 0x1A70];
    void *inventory;
    u8 pad26E8[0x2F00 - 0x26E8];
    PadState *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
} Player;

/* A place in the level. */
typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    u8 pad40[0x70 - 0x40];
    vu0_q f70;
} Place;

/* Handlers registered for a class of object. */
typedef struct {
    s32 (*f0)(Moby *);
    s32 (*f4)(Moby *);
    s32 (*f8)(Moby *);
} Handler;

typedef struct {
    u16 count;
    u16 pad2;
    u32 f4;
    u32 mask;
} Stat;

extern u8 game_settings[];
extern u8 D_00171E60[];
extern Stat message_records[];
extern u32 play_time_frames;
extern s32 game_state;
extern s32 current_level;
extern u8 D_0021DEA7;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 draw_callbacks[];
extern Moby *moby_array[1];
extern Place *level_cuboids[1];
extern s32 message_playback_state[];
extern s16 D_0024AE4C[];
extern Player *hero_pointers[];

extern void callback_list_append_pal(void *, void (*)(Moby *), void *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 message_request_once_pal(s16, s16, s32);
extern s32 message_request_once_per_level_pal(s16, s16, s32);
extern s32 message_request_after_delay(s16, s16, u32, s32);
extern void moby_delete_pal(void *);
extern Handler *class_vtable_get_pal(s32, s32, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 area_contains_point(vu0_q, s32);
extern void sound_stop_by_index(s32, void *);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern Player *local_hero_get_pal(s32);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern s32 alpha_mod_install(void *, s32, s32);
extern s32 alpha_mod_uninstall(void *, s32, s32, s32);
extern s32 help_message_show_with_cooldown(s16, s16, u32, s32);
extern void recent_weapons_try_add_level(void *, s32, s32);
extern void ui_menu_enter_pending_page_level(s32, s32, s32);
extern s32 lesson_init(Moby *);
extern void lesson_reset_player_controls(Moby *);
extern void lesson_clear_camera_invert(Moby *, s32, s32, s32);
extern void lesson_turret_filter_pad(Moby *);
extern void lesson_reset_step_timers(Moby *);
extern void lesson_restore_player_controls(Moby *);
extern s32 lesson_turn_player_view_to_target(Moby *, s32);
extern void lesson_draw_mount_glow(Moby *);
extern void lesson_target_knock_down(Moby *);
extern void lesson_target_activate(Moby *);
extern s32 lesson_target_is_down(Moby *);
extern s32 lesson_target_is_aimed_at(Player *, Moby *, s32);
extern void lesson_target_set_hittable(Moby *, s32);
extern void message_cancel_pal(s16, s32);
extern s32 func_L01_005DCBD0(s32);
extern s32 sound_voice_is_active(s32, Moby *);

/* The length of a vector in the plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Sets a flag; says whether it was clear before. */
static __inline__ s32 claim(u8 *flags, s32 mask) {
    if (!(*flags & mask)) {
        *flags |= mask;
        return 1;
    }
    return 0;
}

/* Sets the first flag; says whether it was clear before. */
static __inline__ s32 claim_first(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* The object with a number, if there is one. */
static __inline__ Moby *object(s32 n) {
    return n != -1 ? moby_array[0] + n : NULL;
}

/* Says whether the object this one waits for has not come as far yet. */
#define IS_AHEAD(moby, vars) ((vars)->f4 != -1 && D_00222E14[0][(vars)->f4].f20 < (moby)->f20)

/* Has a handler called with an object. */
static __inline__ void call_later(void (*handler)(Moby *), Moby *moby) {
    callback_list_append_pal(draw_callbacks, handler, moby);
}

/* Says whether no voice is speaking. */
#define IS_QUIET() (D_0024AE20[0] != 1 && D_0024AE4C[0] <= 0)

/* Notes the time of an event. */
static __inline__ void stamp(Stat *stat) {
    u32 now = play_time_frames;

    if (stat->f4 < now) {
        stat->f4 = now;
    }
}

/* Counts an event and notes its time. */
static __inline__ void record(s32 idx) {
    Stat *stat = &message_records[idx];

    if (stat->count <= 0xFFFE) {
        stat->count++;
    }
    stamp(stat);
    stat->mask = stat->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Forgets an event. */
static __inline__ void forget(s32 idx) {
    message_records[idx].count = 0;
    message_records[idx].f4 = 0;
}

/* Counts the skip key and repeats the hint about it after a minute. */
static __inline__ void hint(void) {
    if (func_L01_005DCBD0(0) & 8) {
        record(0x668);
    }
    if (message_records[0x668].f4 == 0) {
        u32 now = play_time_frames;

        if (message_records[0x668].f4 < now) {
            message_records[0x668].f4 = now;
        }
    } else if (play_time_frames - message_records[0x668].f4 > 0xBB8) {
        message_request_once_pal(0x2F92, 0x668, 2);
    }
}

/* Runs a lesson step by step: messages, targets to look at and to destroy, and a last fight. */
void turret_lesson_script_update(Moby *moby) {
    TurretLessonVars *vars = moby->pvars;

    if (lesson_init(moby)) {
        return;
    }
    if (vars->saved_pad != NULL) {
        vars->hero->f2F00->f551 = vars->saved_pad[0x551];
    }
    switch (moby->state_type) {
    case 0:
        if (vars->hero_index != 0 && (D_0021E8A4 != 0 || coop_campaign_active != 1)) {
            moby_delete_pal(moby);
            return;
        }
        if (claim(&moby->fBE, 2)) {
            break;
        }
        if (vars->f8 != -1) {
            Handler *handler = class_vtable_get_pal(0xF6E, 0x14, 8);

            if (handler != NULL && handler->f4 != NULL && !handler->f4(moby_array[0] + vars->f8)) {
                break;
            }
        }
        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL && i == vars->hero_index) {
                    if ((((D_0021DEA7 >> i) ^ 1) & 1) || vars->f10 == -1) {
                        vars->f3C = i;
                        vars->hero = player;
                        hero_teleport(player, &level_cuboids[0][vars->fC].f30, &level_cuboids[0][vars->fC].f70, -1, 1, 1, 0, 1);
                        lesson_reset_player_controls(moby);
                        ui_menu_enter_pending_page_level(0, 0x18, 0);
                        ui_menu_enter_pending_page_level(1, 0x18, 0);
                        if (game_settings[0xA8] == 0 || game_settings[0xA9] == 0) {
                            func_00474368(moby, 0xD, 4);
                        } else {
                            func_00474368(moby, 2, 1);
                        }
                    } else {
                        ui_menu_enter_pending_page_level(0, 8, 0);
                        ui_menu_enter_pending_page_level(1, 8, 0);
                        hero_teleport(player, &moby_array[0][vars->f10].position, &moby_array[0][vars->f10].fF0, -1, 1, 1, 0, 1);
                        vars->hero = player;
                        func_00474368(moby, 0x14, 6);
                    }
                    break;
                }
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
    case 6: {
        s32 looking = 0;
        s32 idle;

        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL) {
                    f32 angle = math_atan2_pal(length_xy(player->look_direction), vu0_lane_z_plain(player->look_direction));

                    if (angle_distance(0.0f, angle) > 1.2217305f) {
                        looking = 1;
                    }
                }
            }
        }
        if (looking) {
            vars->f5C++;
        } else {
            vars->f5C = 0;
        }
        if (vars->f5C > 400) {
            message_request_once_per_level_pal(0x3092, 0x6CC, 2);
            vars->f5C = 0;
        }
        idle = 0;
        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL && D_00171E60[player->player_index]) {
                    PadState *pad = player->f2F00;

                    if (fabs_asm(pad->stick_x) < 0.1f || fabs_asm(pad->stick_y) < 0.1f) {
                        idle = 1;
                    }
                }
            }
        }
        if (idle && game_state != 2) {
            vars->f60++;
        } else {
            vars->f60 = 0;
        }
        if (vars->f60 > 2000) {
            message_request_once_per_level_pal(0x296C, 0x2E3, 2);
            vars->f60 = 0;
        }
        break;
    }
    }
    if (moby->f20 < 0xE) {
        call_later(lesson_draw_mount_glow, moby);
        vars->f64 = 100;
        if (vars->hero != NULL && !sound_voice_is_active(0, moby)) {
            sound_play_class_at(0, 4, moby, &vars->hero->position, 0x2120);
        }
    }
    if (moby->f20 >= 0xE) {
        if (vars->hero != NULL && sound_voice_is_active(0, moby)) {
            sound_stop_by_index(0, moby);
        }
        if (vars->f64 != 0) {
            call_later(lesson_draw_mount_glow, moby);
            timer_tick_pal(&vars->f64);
        }
    }
    switch (moby->f20) {
    case 2:
        if (claim_first(&moby->fBE)) {
            lesson_target_activate(moby_array[0] + vars->f14);
            vars->line_delay = 0x21;
        }
        if (!message_request_once_pal(0x28EF, 0x267, 2) && timer_tick_short(&vars->line_delay) && IS_QUIET()) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->target = object(vars->f14);
            lesson_target_set_hittable(vars->target, 1);
            lesson_clear_camera_invert(moby, 1, 1, 0);
        }
        message_request_after_delay(0x28EF, 0x267, 500, 2);
        if (lesson_target_is_aimed_at(vars->hero, vars->target, 0)) {
            lesson_reset_step_timers(moby);
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        message_cancel_pal(0x28EF, 1);
        if (!lesson_turn_player_view_to_target(moby, 0)) {
            break;
        }
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            lesson_target_knock_down(vars->target);
            lesson_target_set_hittable(vars->target, 0);
            vars->target = NULL;
            lesson_target_activate(moby_array[0] + vars->f18);
        }
        if (IS_QUIET()) {
            func_00474368(moby, 5, 2);
        }
        break;
    case 5:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            alpha_mod_uninstall(local_hero_get_pal(0)->inventory, 2, 3, 1);
            vars->line_delay = 0x21;
        }
        if (!message_request_once_per_level_pal(0x28F5, 0x26D, 2) && timer_tick_short(&vars->line_delay) && IS_QUIET()) {
            func_00474368(moby, 6, -1);
        }
        break;
    case 6:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->target = object(vars->f18);
            lesson_target_set_hittable(vars->target, 1);
            lesson_clear_camera_invert(moby, 1, 1, 1);
        }
        if (vars->f38 == 0.0f) {
            message_request_after_delay(0x28F5, 0x26D, 500, 2);
        }
        if (lesson_target_is_aimed_at(vars->hero, vars->target, 0)) {
            lesson_reset_step_timers(moby);
            func_00474368(moby, 7, -1);
        }
        break;
    case 7:
        message_cancel_pal(0x28F5, 1);
        if (!lesson_turn_player_view_to_target(moby, 0)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            lesson_clear_camera_invert(moby, 1, 0x200, 1);
        }
        message_request_after_delay(0x31B4, 0x6F9, 500, 2);
        if (lesson_target_is_down(vars->target)) {
            lesson_reset_step_timers(moby);
            func_00474368(moby, 8, -1);
        }
        break;
    case 8:
        message_cancel_pal(0x31B4, 1);
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            lesson_target_set_hittable(vars->target, 0);
            vars->target = NULL;
            lesson_target_activate(moby_array[0] + vars->f1C);
            moby_array[0][vars->f1C].mode_flags &= ~0x4000;
            vars->line_delay = 0x21;
        }
        if (!message_request_once_per_level_pal(0x28F7, 0x26F, 2) && timer_tick_short(&vars->line_delay) && IS_QUIET()) {
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->target = object(vars->f1C);
            lesson_target_set_hittable(vars->target, 1);
            forget(0x269);
            forget(0x62A);
            lesson_clear_camera_invert(moby, 2, 2, 2);
        }
        if (vars->f38 == 0.0f) {
            message_request_after_delay(0x28F7, 0x26F, 500, 2);
        }
        if (lesson_target_is_aimed_at(vars->hero, vars->target, 0)) {
            lesson_reset_step_timers(moby);
            func_00474368(moby, 10, -1);
        }
        break;
    case 10:
        message_cancel_pal(0x28F7, 1);
        if (!lesson_turn_player_view_to_target(moby, 1)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            lesson_clear_camera_invert(moby, 1, 0x200, 1);
            moby_array[0][vars->f1C].mode_flags |= 0x4000;
        }
        help_message_show_with_cooldown(0x31B4, 0x6F9, 500, 2);
        if (lesson_target_is_down(vars->target)) {
            lesson_reset_step_timers(moby);
            func_00474368(moby, 11, -1);
        }
        break;
    case 11:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            lesson_target_set_hittable(vars->target, 0);
            vars->target = NULL;
            alpha_mod_install(local_hero_get_pal(0)->inventory, 2, 3);
        }
        func_00474368(moby, 12, 3);
        break;
    case 12:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (IS_QUIET()) {
            func_00474368(moby, 13, 4);
        }
        break;
    case 13:
        if (!message_request_once_per_level_pal(0x2FC9, 0x69D, 2) && IS_QUIET()) {
            func_00474368(moby, 14, -1);
        }
        break;
    case 14:
        if (claim_first(&moby->fBE)) {
            lesson_restore_player_controls(moby);
        }
        message_request_after_delay(0x2F85, 0x65C, 750, 2);
        if (cuboid_contains_point(&local_hero_get_pal(vars->hero_index)->position, vars->fC, 0)) {
            message_request_after_delay(0x3096, 0x6D0, 500, 2);
        } else if (!area_contains_point(local_hero_get_pal(vars->hero_index)->position, vars->f20)) {
            moby->state_frames = 0;
        }
        if (cuboid_contains_point(&local_hero_get_pal(vars->hero_index)->position, vars->f58, 0)) {
            func_00474368(moby, 15, -1);
        }
        break;
    case 15:
        message_cancel_pal(0x3096, 1);
        message_cancel_pal(0x2F85, 1);
        func_00474368(moby, 16, 5);
        break;
    case 16:
        if (claim_first(&moby->fBE)) {
            ui_menu_enter_pending_page_level(0, 0x10, 1);
            ui_menu_enter_pending_page_level(1, 0x10, 1);
        }
        if (!message_request_once_per_level_pal(0x28F9, 0x271, 2)
            && (IS_QUIET()
                || (D_0021E8A4 == 0 && coop_campaign_active == 1 && moby_array[0][vars->f4].f20 > moby->f20))) {
            func_00474368(moby, 17, -1);
        }
        break;
    case 17:
        hint();
        if (claim_first(&moby->fBE)) {
            s32 i;

            for (i = 0; i < 3; i++) {
                lesson_target_activate(moby_array[0] + vars->f24[i]);
                lesson_target_set_hittable(moby_array[0] + vars->f24[i], 1);
            }
        }
        {
            s32 i;

            for (i = 0; i < 3; i++) {
                if (lesson_target_is_down(moby_array[0] + vars->f24[i])) {
                    func_00474368(moby, 18, -1);
                    break;
                }
            }
        }
        help_message_show_with_cooldown(0x28FB, 0x273, 1750, 2);
        if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
            message_request_once_pal(0x34EE, 0x7F9, 2);
        }
        break;
    case 18: {
        s32 all;
        s32 i;

        hint();
        all = 1;
        for (i = 0; i < 3; i++) {
            if (!lesson_target_is_down(moby_array[0] + vars->f24[i])) {
                all = 0;
            }
        }
        if (all) {
            func_00474368(moby, 19, -1);
        } else {
            message_request_after_delay(0x28FB, 0x273, 2250, 2);
        }
        break;
    }
    case 19:
        message_request_once_per_level_pal(0x28FC, 0x274, 2);
        func_00474368(moby, 20, 6);
        break;
    case 20:
        hint();
        message_cancel_pal(0x28FB, 1);
        if (cuboid_contains_point(&local_hero_get_pal(vars->hero_index)->position, vars->f54, 0)) {
            recent_weapons_try_add_level(moby_array[0] + vars->f50, 0x11, -1);
            message_request_after_delay(0x28FC, 0x274, 1500, 2);
            message_request_after_delay(0x3098, 0x6D2, 1500, 2);
        } else {
            message_cancel_pal(0x3098, 1);
            message_cancel_pal(0x28FC, 1);
            message_cancel_pal(0x28FB, 1);
        }
        if (vars->f30 != -1) {
            Handler *handler = class_vtable_get_pal(moby_array[0][vars->f30].class_id, 0x14, 8);

            if (handler == NULL || handler->f4 == NULL || !handler->f4(moby_array[0] + vars->f30)) {
                break;
            }
        }
        D_0021DEA7 |= 1 << vars->hero_index;
        break;
    }
    lesson_turret_filter_pad(moby);
}
