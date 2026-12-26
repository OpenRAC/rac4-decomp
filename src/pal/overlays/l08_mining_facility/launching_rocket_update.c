/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    union { vu0_q q; f32 f[4]; } position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    Vars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xE0 - 0xBF];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad00[4];
    Moby *moby;
    u8 pad08[0x50 - 8];
} RocketPart;

typedef struct {
    vu0_q f0[4];
    RocketPart parts[5];
    s32 part_count;
    u8 pad1D4[0x1E0 - 0x1D4];
} RocketPartGroup;

struct Vars {
    u8 pad000[0xC];
    f32 speed;
    f32 f10;
    f32 f14;
    u8 pad018[0x20 - 0x18];
    RocketPartGroup groups[3];
    Moby *f5C0[8];
};

extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_position_sine_bob(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 sound_voice_is_active(s32, Moby *);
extern s32 launching_rocket_init_row(Moby *);
extern void launching_rocket_place_parts_l08(Moby *);
extern void launching_rocket_drop_spark_l08(Moby *);
extern void rocket_chain_pieces_update(Moby *);

/* Takes 1.2 steps off the alpha of every part. */
static __inline__ void fade_parts(Vars *vars) {
    s32 group, i;

    for (group = 0; group < 3; group++) {
        for (i = 0; i < vars->groups[group].part_count; i++) {
            if (vars->groups[group].parts[i].moby != 0) {
                vars->groups[group].parts[i].moby->alpha -= 1.2f;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (vars->f5C0[i] != 0) {
            vars->f5C0[i]->alpha -= 1.2f;
        }
    }
}

/* Removes every part. */
static __inline__ void remove_parts(Vars *vars) {
    s32 group, i;

    for (group = 0; group < 3; group++) {
        for (i = 0; i < vars->groups[group].part_count; i++) {
            if (vars->groups[group].parts[i].moby != 0) {
                moby_delete_pal(vars->groups[group].parts[i].moby);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (vars->f5C0[i] != 0) {
            moby_delete_pal(vars->f5C0[i]);
        }
    }
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->fBE ^ 1) & 1;

    if (fresh != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

/* Flies a rocket by its state: waiting, climbing faster and faster, fading out with all its parts, gone.
 * The do { } while (0) round the last call gives the disc's saved registers (s2 and s3). */
void launching_rocket_update(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q step;

    if (launching_rocket_init_row(moby)) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (!sound_voice_is_active(0, moby)) {
            sound_play_moby_pal(0, 4, moby);
        }
        if (!sound_voice_is_active(1, moby)) {
            sound_play_moby_pal(1, 4, moby);
        }
        if (moby->f31 != 0) {
            moby_position_sine_bob(moby, &vars->f10, &vars->f14, 0.25f, 0.052359879f, -1.0f);
        }
        rocket_chain_pieces_update(moby);
        if (moby->f31 != 0) {
            launching_rocket_place_parts_l08(moby);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            sound_stop_by_index(0, moby);
            sound_stop_by_index(1, moby);
            vars->speed = 0.0f;
        }
        if (!sound_voice_is_active(2, moby)) {
            sound_play_moby_pal(2, 4, moby);
        }
        moby_position_sine_bob(moby, &vars->f10, &vars->f14, 0.25f, 0.052359879f, -1.0f);
        vars->speed = smaller(0.060000002f, vars->speed + 0.0048f);
        step = vu0_resize_copy(moby->up_direction, vars->speed);
        moby->position.q = vu0_add_xyz(moby->position.q, step);
        rocket_chain_pieces_update(moby);
        launching_rocket_place_parts_l08(moby);
        if (vu0_load_f(&moby->position.f[2]) > 475.0f) {
            moby->alpha -= 1.2f;
            fade_parts(vars);
            if (moby->alpha == 0) {
                func_00474368(moby, 3, -1);
            }
        }
        break;
    case 3:
        sound_stop_by_index(2, moby);
        remove_parts(vars);
        moby_delete_pal(moby);
        return;
    }
    do {
        launching_rocket_drop_spark_l08(moby);
    } while (0);
}
