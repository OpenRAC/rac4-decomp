/* cflags: -O2 -G8 -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 sound_handle;
    u8 pad14[0x34 - 0x14];
    s32 timer;
    f32 timer_step;
    f32 rise;
} TeamBarrierVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 modeBits;
    u8 pad36[0xAC - 0x36];
    TeamBarrierVars *vars;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} SoundVoice;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x2F14 - 0xB0];
    s32 team;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

extern Player local_heroes[];
extern s32 *hero_count_ptr;

extern void team_barrier_init(Moby *);
extern void team_barrier_spawn_beam_model(Moby *);
extern void moby_make_guber(Moby *, s32, s32);
extern void func_L41_00449850(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 sound_is_playing_on_moby(Moby *, s16);
extern void sound_stop_handle(s32);
extern SoundVoice *sound_from_handle(s16);
extern s32 timer_tick(s32 *);
extern f32 math_lerp_cosine(f32 start, f32 end, f32 t);
extern s32 team_barrier_get_team(Moby *);
extern void team_barrier_damage_enemies(Moby *);
extern void team_barrier_update_beam(Moby *);

static inline s32 first_time(Moby *moby) {
    u8 v = moby->fBE;
    if ((v ^ 1) & 1) {
        moby->fBE = v | 1;
        return 1;
    }
    return 0;
}

static inline s32 other_team_near(Moby *moby, s32 team) {
    s32 found = 0;
    s32 i;
    vu0_q offset[1];
    Player *player = local_heroes;

    for (i = 0; i < *hero_count_ptr; i++, player = &local_heroes[i]) {
        if (player->team != team) {
            offset[0] = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(player->pos, moby->pos)), vu0_ones());
            if (vu0_read_x(offset[0]) < 25.0f) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Runs the object's life cycle: rise, wait for a player of another team, stay active, sink. */
void team_barrier_update(Moby *moby) {
    TeamBarrierVars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        team_barrier_init(moby);
        team_barrier_spawn_beam_model(moby);
        moby_make_guber(moby, -1, 1);
        func_L41_00449850(moby);
        moby->modeBits &= 0xFFBE;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (first_time(moby)) {
            moby->modeBits &= 0xFFBE;
            vars->timer = 0x1E;
            vars->timer_step = 1.0f / 30.0f;
            sound_play_moby(0, 0, moby);
        }
        timer_tick(&vars->timer);
        vars->rise = math_lerp_cosine(1.0f, 0.0f, (f32)vars->timer * vars->timer_step);
        if (vars->rise >= 1.0f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2: {
        s32 team;

        if (first_time(moby)) {
            moby->modeBits &= 0xFFBE;
            vars->timer = 0x3C;
            vars->rise = 1.0f;
        }
        team = team_barrier_get_team(moby);
        if (other_team_near(moby, team) && team != 10) {
            team_barrier_damage_enemies(moby);
        }
        if (vars->sound_handle == -1 || sound_is_playing_on_moby(moby, vars->sound_handle) == 0) {
            vars->sound_handle = sound_play_moby(2, 4, moby);
        }
        timer_tick(&vars->timer);
        break;
    }
    case 3:
        if (first_time(moby)) {
            vars->timer = 0x1E;
            vars->timer_step = 1.0f / 30.0f;
            if (vars->sound_handle != -1) {
                SoundVoice *voice = sound_from_handle(vars->sound_handle);
                if (voice != 0 && moby == voice->moby && voice->f10 != 0) {
                    sound_stop_handle(vars->sound_handle);
                    vars->sound_handle = -1;
                }
            }
            vars->sound_handle = -1;
            sound_play_moby(1, 0, moby);
        }
        timer_tick(&vars->timer);
        vars->rise = math_lerp_cosine(0.0f, 1.0f, (f32)vars->timer * vars->timer_step);
        if (vars->rise <= 0.0f) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (first_time(moby)) {
            moby->modeBits |= 0x41;
            vars->rise = 0;
        }
        break;
    case 5:
        break;
    }
    team_barrier_update_beam(moby);
}
