/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x124];
    f32 health;
    u8 pad128[0x26];
    s16 flash;
    u8 pad150[0x64];
    s32 f1B4;
    u8 pad1B8[0xA];
    u16 wait;
    u8 pad1C4[8];
    f32 range;
    u8 pad1D0[4];
    s32 target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x46];
    u8 f67;
    u8 pad68[0xC];
    u16 hits;
    u8 pad76[0x36];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 padBE[0x22];
    vu0_q velocity;
    u8 padF0[0x10];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Player;

extern Player *current_hero;
extern s32 tactical_map_ready;
extern s32 D_00222A90;
extern Moby *moby_array;
extern vu0_q camera_position[];
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_halfword(u16 *);
extern void moby_delete(void *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 big_blast_spawn(Moby *, vu0_q, vu0_q, s32, s32, f32);
extern void target_moby_paint_tactical_map(Moby *);
extern void target_init(Moby *);
extern void target_moby_spawn_attachments(void *);
extern s32 moby_disable_interaction(void *);
extern s32 moby_enable_interaction(void *);
extern s32 moby_handle_hit(void *);

/* Returns the length of the x, y and z parts of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Returns whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* A target that can be hit: takes hits and shows them, reports when the player is near, and breaks apart. */
void target_moby_update(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        target_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        f32 health;
        Moby *target;

        if (moby->f67 != 0) {
            moby->f67--;
        }
        if (vars->target >= 0 && (target = &moby_array[vars->target]) != 0 && target->state != 0xFE && target->state != 0xFD) {
            moby_enable_interaction(moby);
        } else {
            moby_disable_interaction(moby);
        }
        health = vars->health;
        if (vars->f1B4 > 0 && vars->f1B4 != 0x20DE) {
            u16 hits = moby->hits;

            timer_tick_halfword(&vars->wait);
            if (moby_handle_hit(moby)) {
                if (vars->wait == 0 && ((moby->kind == 0x2073 && hits != moby->hits) || moby->kind == 0x2639)) {
                    sound_play_moby(0, 0, moby);
                    vars->wait = 0x14;
                }
                if (vars->health <= 0.0f) {
                    moby_set_state(moby, 2, -1);
                }
            }
        }
        if (vars->health < health) {
            vars->flash = 0x11;
        }
        if (tactical_map_ready != 0 && below(length(vu0_sub_xyz(current_hero->position, moby->position)), vars->range)) {
            callback_list_append(&D_00222A90, target_moby_paint_tactical_map, moby);
        }
        break;
    }
    case 2: {
        vu0_q way;

        moby_disable_interaction(moby);
        way = vu0_sub_xyz(camera_position[0], moby->position);
        vu0_normalize(&way);
        big_blast_spawn(moby, moby->position, way, 1, 1, 5.0f);
        sound_play_moby(1, 0, moby);
        moby_break_into_pieces(moby, 0xFFFF, vu0_resize_copy(moby->velocity, 2.0f), 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0,
                      -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        target_moby_spawn_attachments(moby);
        moby_delete(moby);
        break;
    }
    }
}
