/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x40];
    f32 f40;
    f32 f44;
    u8 pad48[0x38];
} DoorJoint;

typedef struct {
    u8 pad00[0xF0];
    s32 spawn_interval;
    void *fF4;
    void *wave;
    s32 timer;
    s32 wave_size;
    s32 spawned_count;
    u8 f108;
    u8 pad109[7];
    DoorJoint joints[3];
} WaveSpawnerVars;

typedef struct {
    u8 pad00[0xC];
    f32 bounding_radius;
    vu0_q pos;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x10];
    WaveSpawnerVars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 turn[3];
} Moby;

typedef struct {
    vu0_q pos;
    f32 f10;
    f32 f14;
} WaveSpawnParams;

extern vu0_q D_L05_00222630[];
vu0_q *D_L05_00222640 = D_L05_00222630;
extern s32 D_L00_00222390[2];

extern s32 wave_spawner_init(Moby *);
extern s32 wave_spawner_take_damage(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 math_lerp_cosine(f32, f32, f32);
extern s32 timer_tick_pal(s32 *);
extern void func_00474368(Moby *, s32, s32);
extern s32 spawn_wave_count_class(void *, s32);
extern s32 spawn_wave_is_finished(void *);
extern s32 spawn_wave_has_free_pool_slot(void *);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern void encounter_wave_spawn_one(void *, void *, vu0_q, void *, s32, WaveSpawnParams *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void joint_layer_update(Moby *, DoorJoint *, s32, f32, f32);
extern void moby_update_bounds(Moby *);



/* Whether the state is new: only the first call after a change says so. */
static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void clear_wave(Moby *moby, WaveSpawnerVars *vars) {
    vars->f108 = 0;
    vars->fF4 = NULL;
    vars->wave = NULL;
    func_00474368(moby, 4, -1);
}

static __inline__ void set4(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

/* Updates a spawner with three doors: they open in 37 frames, a wave comes out one by one in rows of four, 3 apart, and
 * spread over a quarter of a circle, then they close again; when it is destroyed it blows up and vanishes.
 * extra.pos is read before it is set, as on the disc (lqc2 $vf1, 0xC0($sp)): only its w is left. */
void wave_spawner_update(Moby *moby) {
    WaveSpawnerVars *vars = moby->vars;

    if (wave_spawner_init(moby)) {
        return;
    }
    if (wave_spawner_take_damage(moby)) {
        return;
    }
    switch (moby->state) {
    case 2: {
        f32 part;

        if (first_frame(moby)) {
            vars->timer = 37;
            sound_play_moby_pal(2, 0, moby);
        }
        part = vars->timer * 0.027027028f;
        vars->joints[0].f40 = math_lerp_cosine(2.443461f, 0.0f, part);
        vars->joints[1].f40 = math_lerp_cosine(2.443461f, 0.0f, part);
        vars->joints[2].f44 = math_lerp_cosine(-2.443461f, 0.0f, part);
        if (timer_tick_pal(&vars->timer)) {
            func_00474368(moby, 3, -1);
        }
        break;
    }
    case 3:
        if (first_frame(moby)) {
            vars->spawned_count = 0;
            vars->wave_size = spawn_wave_count_class(vars->wave, -1);
        }
        vars->joints[0].f40 = 2.443461f;
        vars->joints[1].f40 = 2.443461f;
        vars->joints[2].f44 = -2.443461f;
        if (spawn_wave_is_finished(vars->wave)) {
            clear_wave(moby, vars);
        } else if (timer_tick_pal(&vars->timer) && spawn_wave_has_free_pool_slot(vars->wave)) {
            f32 turn[4];
            WaveSpawnParams extra;
            f32 sc[2];
            s32 vf15;
            s32 acc;
                            s32 rows = vars->wave_size / 4 + (vars->wave_size % 4 > 0);
            s32 row = vars->spawned_count / 4;
            f32 radius = (row + 1) * 3.0f;
            s32 in_row;
            f32 angle;
            vu0_q offset;
            vu0_q from;

            in_row = row == rows - 1 && vars->wave_size != 4 ? vars->wave_size % 4 : 4;
            angle = 90.0f / in_row * (vars->spawned_count % 4);
            angle = angle_add_pal(angle * 0.017453292f, angle_sub_pal(moby->turn[2], 0.7853982f));
            {
                const vu0_q *m = moby->basis;
                vu0_q v = *D_L05_00222640, x = m[0], y = m[1], z = m[2];

                offset = vu0_turn4_row(v, x, y, z, vu0_unit_r(), acc);
            }
            set4(turn, 0.0f, 0.0f, angle, 0.0f);
            vu0_lanes_xy(vu0_c60_acc(angle, vf15, acc), sc);
            from = vu0_add_xyz(offset, moby->pos);
            extra.pos = vu0_set_xyz(extra.pos, vu0_join(vu0_quad_floats(sc[1] * radius, sc[0] * radius), vu0_pair_const_q(0, 0)));
            extra.pos = vu0_add_xyz(extra.pos, moby->pos);
            extra.f10 = 3.0f;
            extra.f14 = 0.3f;
            encounter_wave_spawn_one(vars->fF4, vars->wave, from, turn, 4, &extra);
            vars->timer = (vars->spawn_interval * 5 + 2) / 6;
            vars->spawned_count++;

            if (spawn_wave_is_finished(vars->wave)) {
                clear_wave(moby, vars);
            }
        }
        break;
    case 4: {
        f32 part;

        if (first_frame(moby)) {
            vars->timer = 37;
            sound_play_moby_pal(3, 0, moby);
        }
        part = vars->timer * 0.027027028f;
        vars->joints[0].f40 = math_lerp_cosine(0.0f, 2.443461f, part);
        vars->joints[1].f40 = math_lerp_cosine(0.0f, 2.443461f, part);
        vars->joints[2].f44 = math_lerp_cosine(0.0f, -2.443461f, part);
        if (timer_tick_pal(&vars->timer)) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    case 5:
        sound_play_moby_pal(0, 0, moby);
        explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)D_L00_00222390);
        moby_spawn_particles_pal(moby, 0xFFFF, *(vu0_q *)D_L00_00222390, 1, 0x23, -1.0f, 7.0f, 10.0f, 8.0f, 11.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        moby->collision = 0;
        moby->flags |= 3;
        moby->f31 = 0;
        break;
    }
    joint_layer_update(moby, &vars->joints[0], 0, 0.0432f, 0.43200004f);
    joint_layer_update(moby, &vars->joints[1], 1, 0.0432f, 0.43200004f);
    joint_layer_update(moby, &vars->joints[2], 2, 0.0432f, 0.43200004f);
    moby_update_bounds(moby);
    moby->bounding_radius *= 2.0f;
}
