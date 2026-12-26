/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
} Class;

/* What the mission keeps: numbers of the objects that take part, and its timers. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 first_wave_index;
    s32 second_wave_index;
    s32 third_wave_index;
    s32 encounter_index;
    s32 group_index;
    s32 platform_index;
    s32 f24;
    f32 lerp_step;
    union {
        s16 f2C[10];
        struct {
            s32 pad;
            s32 f30;
        } s;
    } f2C;
} LinkedGroupMissionVars;

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x69 - 0x36];
    u8 state_type;
    u8 pad6A[0x98 - 0x6A];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    LinkedGroupMissionVars *pvars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x100 - 0xBF];
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x2318 - 0xB0];
    s32 weapon_id;
    u8 pad231C[0x2E24 - 0x231C];
    f32 pickup_radius;
    f32 pickup_height;
} Player;

/* Handlers registered for a class of object. */
typedef struct {
    s32 (*f0)(Moby *);
    s32 (*f4)(Moby *);
    s32 (*f8)(Moby *);
} Handler;

typedef struct {
    u16 count;
    u16 pad2;
    u32 last_shown_time;
    u32 shown_levels_mask;
} HelpMessageRecord;

extern u8 D_00171E60[];
extern HelpMessageRecord message_records[];
extern u32 play_time_frames;
extern s32 current_level;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 D_0021E97C;
extern s32 current_mission;
extern Moby *moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];
extern Player *hero_pointers[];

extern s32 timer_tick_pal(s32 *);
extern s32 message_request_once_pal(s16, s16, s32);
extern s32 message_request_once_per_level_pal(s16, s16, s32);
extern s32 message_request_once_after_delay(s16, s16, u32, s32);
extern void message_stop_playback(void);
extern Handler *class_vtable_get_pal(s32, s32, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_lerp_cosine(f32, f32, f32);
extern Player *local_hero_get_pal(s32);
extern s32 hero_get_held_weapon_id(Player *);
extern s32 hero_equip_weapon_slot(Player *, s32);
extern void help_message_show_with_cooldown(s32, s32, s32, s32);
extern void recent_weapons_try_add_level(void *, s32, s32);
extern s32 func_L01_00460AC8(Moby *);
extern s32 encounter_is_finished(void *);
extern s32 spawn_wave_is_finished(void *);
extern void message_cancel_pal(s16, s32);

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

/* Changes the height of a place. */
static __inline__ void set_height(vu0_q *place, f32 z) {
    *place = vu0_set_z(*place, vu0_float_x(z));
}

/* Starts a timer of n frames and sets the part of a second that a frame takes. */
static __inline__ void start(s32 *time, f32 *step, s32 n) {
    *time = n;
    *step = 1.0f / 50.0f;
}

/* Counts an event and notes its time. */
static __inline__ void record(s32 idx) {
    HelpMessageRecord *stat = &message_records[idx];
    u32 now;

    if (stat->count <= 0xFFFE) {
        stat->count++;
    }
    now = play_time_frames;
    if (stat->last_shown_time < now) {
        stat->last_shown_time = now;
    }
    stat->shown_levels_mask = stat->shown_levels_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Moves the objects of a list to the height of the moment between two heights. */
static __inline__ void move_group(LinkedGroupMissionVars *vars, f32 from, f32 to) {
    u16 *member = moby_group_lists[vars->group_index];

    while ((vars->group_index & 0xFF) != 0xFF && vars->group_index <= moby_group_last_index && member != NULL
           && ((s16)member[-1] >= 0 || member == moby_group_lists[vars->group_index])) {
        Moby *rider = moby_array + (*member & 0x7FFF);

        member++;
        if (rider == NULL) {
            break;
        }
        set_height(&rider->position, math_lerp_cosine(from, to, vars->f24 * vars->lerp_step));
    }
}

/* Runs the script of a mission step by step: messages, waits for objects and players, and a platform that rises and sinks. */
void func_L01_00460070(Moby *moby) {
    LinkedGroupMissionVars *vars = moby->pvars;

    if (func_L01_00460AC8(moby)) {
        return;
    }
    if (current_mission == 8) {
        local_hero_get_pal(0)->pickup_radius *= 10.0f;
        local_hero_get_pal(0)->pickup_height *= 10.0f;
    }
    switch (moby->state_type) {
    case 0:
        if (!claim(&moby->fBE, 2)) {
            s32 all;

            if (vars->f0 != -1) {
                Handler *handler = class_vtable_get_pal(0xF6E, 0x14, 8);
                if (handler != NULL && handler->f4 != NULL && !handler->f4(moby_array + vars->f0)) {
                    break;
                }
            }
            record(0x668);
            message_cancel_pal(0x2F92, 1);
            message_request_once_after_delay(0x2F46, 0x628, 0x4B, 2);
            all = 1;
            {
                Player *player;
                s32 i;

                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player != NULL && !cuboid_contains_point(&player->position, vars->f4, 0)) {
                        all = 0;
                    }
                }
            }
            if (all) {
                func_00474368(moby, 2, 1);
            }
        }
        break;
    case 1:
    case 2:
        message_request_once_after_delay(0x2F46, 0x628, 0x4B, 2);
        if (claim(&moby->fBE, 2)) {
            {
                Player *player;
                s32 i;

                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player != NULL) {
                        vars->f2C.f2C[i] = player->weapon_id;
                    }
                }
            }
        }
        vars->f24++;
        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL) {
                    if (vars->f2C.f2C[i] != player->weapon_id) {
                        vars->f24 = 0;
                        vars->f2C.f2C[i] = player->weapon_id;
                    }
                    if (vars->f24 > 0x4E2) {
                        message_request_once_pal(0x3337, 0x782, 2);
                    }
                }
            }
        }
        break;
    }
    switch (moby->state) {
    case 2: {
        Handler *handler;

        if (claim_first(&moby->fBE)) {
            {
                Player *player;
                s32 i;

                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player != NULL) {
                        hero_equip_weapon_slot(player, 1);
                    }
                }
            }
        }
        handler = class_vtable_get_pal(0x20DC, 0x13, 0xC);
        if (handler != NULL && handler->f8 != NULL && !handler->f8(moby_array + vars->f8)) {
            func_00474368(moby, 3, 2);
        }
        break;
    }
    case 3:
        if (spawn_wave_is_finished(moby_array[vars->first_wave_index].pvars)) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        message_request_once_pal(0x30A7, 0x6E1, 2);
        if (D_0021E8A4 != 0 || coop_campaign_active != 1) {
            message_request_once_pal(0x331E, 0x769, 2);
        }
        if (spawn_wave_is_finished(moby_array[vars->second_wave_index].pvars)) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5: {
        s32 found;

        if (D_00171E60[0] == 0) {
            message_request_once_per_level_pal(0x345B, 0x7EC, 2);
        } else {
            message_request_once_per_level_pal(0x3330, 0x77B, 2);
        }
        found = 0;
        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL && player->weapon_id == 2) {
                    found = 1;
                }
            }
        }
        if ((D_0021E8A4 != 0 || coop_campaign_active != 1) && !found) {
            help_message_show_with_cooldown(0x309C, 0x6D6, 0x5DC, 2);
        }
        if (spawn_wave_is_finished(moby_array[vars->third_wave_index].pvars)) {
            func_00474368(moby, 6, -1);
        }
        break;
    }
    case 6:
        if (claim_first(&moby->fBE)) {
            message_stop_playback();
        }
        if ((D_0021E8A4 != 0 || coop_campaign_active != 1) && hero_get_held_weapon_id(hero_pointers[0]) != 3) {
            message_request_once_pal(0x309E, 0x6D8, 2);
        }
        if (encounter_is_finished(moby_array[vars->encounter_index].pvars)) {
            func_00474368(moby, 7, -1);
        }
        break;
    case 7: {
        Handler *handler;

        if (claim_first(&moby->fBE)) {
            message_stop_playback();
            if (vars->f2C.s.f30 != -1) {
                Handler *handler = class_vtable_get_pal(0xF6E, 0x13, 0xC);
                if (handler != NULL && handler->f4 != NULL) {
                    handler->f4(moby_array + vars->f2C.s.f30);
                }
            }
        }
        handler = class_vtable_get_pal(0xF6E, 0x14, 8);
        if (vars->f2C.s.f30 != -1 && handler != NULL && handler->f4 != NULL
            && !handler->f4(moby_array + vars->f2C.s.f30)) {
            break;
        }
        local_hero_get_pal(0)->pickup_radius *= 10.0f;
        local_hero_get_pal(0)->pickup_height *= 10.0f;
        D_0021E97C = 10;
        if (message_request_once_pal(0x2F9E, 0x673, 2)) {
            func_00474368(moby, 8, 3);
        }
        break;
    }
    case 8:
        if (claim_first(&moby->fBE)) {
            vars->f24 = 50;
            vars->lerp_step = 1.0f / 50.0f;
        }
        move_group(vars, 198.5f, 200.5f);
        if (timer_tick_pal(&vars->f24)) {
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        if (claim_first(&moby->fBE)) {
            Moby *lead;

            start(&vars->f24, &vars->lerp_step, 50);
            lead = moby_array + vars->platform_index;
            lead->position = vu0_set_z(lead->position, vu0_const_x(0x4346B9DB));
            lead->collision = lead->class_data->collision;
            lead->f31 = 1;
            lead->mode_flags &= 0xFFFC;
        }
        move_group(vars, 200.5f, 198.5f);
        set_height(&moby_array[vars->platform_index].position, math_lerp_cosine(200.72600f, 198.72600f, vars->f24 * vars->lerp_step));
        recent_weapons_try_add_level(moby_array + vars->platform_index, 0x11, -1);
        if (timer_tick_pal(&vars->f24)) {
            func_00474368(moby, 10, 4);
        }
        break;
    case 10:
        recent_weapons_try_add_level(moby_array + vars->platform_index, 0x11, -1);
        break;
    }
}
