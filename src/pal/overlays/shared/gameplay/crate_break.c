/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 collision;
    u8 pad9C[0x10];
    struct CratePvars *vars;
    u8 padB0[0xC];
    s16 classId;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct CratePvars {
    u8 pad00[0x130];
    Moby *crate_above;
    Moby *crate_below;
    u8 pad138[4];
    s32 flags;
    u8 pad140[0x1E];
    u8 f15E;
    u8 pad15F[0x31];
    Moby *platform;
} CratePvars;

typedef struct {
    u8 pad00[0xE];
    u8 palette;
} Texture;

typedef struct {
    u8 pad00[2];
    u8 palette;
} Particle;

typedef struct {
    u8 pad00[0x20];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} Shake;

typedef struct {
    u8 pad00[0x40A];
    s16 damage_boost_timer;
    u8 pad40C[0x2BA4];
    f32 damage_multiplier;
} Player;

typedef struct {
    u8 pad00[0xC];
    void (*broken)(Moby *);
} Hook;

extern Texture *D_00298A58__pal[];
extern Player *D_003660F8__pal[];
extern Shake D_00230380__pal;
extern vu0_q camera_position;
extern s32 D_00222C50__pal[2];
extern s32 D_0022038C[2];
extern s32 game_frame_count;
extern struct { s32 f21E824; s32 f21E828; } D_0021E8A4__pal;
extern s32 D_00222E10;
extern s32 crate_break_sound_frame;
extern s32 D_00223C24;
s32 recent_crate_break_weight[1] = {0};
s32 crate_break_decay_frame[1] = {0};
s32 crate_break_puff_color = 0x40808080;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 moby_is_crate(Moby *);
extern void platform_get_point_delta(Moby *, Moby *, vu0_q *, vu0_q *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern void big_blast_spawn(Moby *, vu0_q, vu0_q, f32, s32, s32);
extern void int_move_toward(s32 *, s32, s32);
extern Particle *particle_spawn_jittered_puff(vu0_q *, s32, f32, f32, f32, f32, f32, s32);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

typedef struct {
    vu0_q q;
} Direction;

/* Breaks a crate: plays its sound, removes it from its stack, throws dust and pieces, hides it,
   and lets it explode or start the class 0x1F8 effect. */
void crate_break(Moby *crate, s32 explode) {
    CratePvars *pvars = crate->vars;
    vu0_q center;
    struct { vu0_q q; } offset;
    vu0_q toCamera;
    vu0_q eye;
    vu0_q lift;
    Moby *stacked;
    Particle *particle;
    vu0_q *place;
    vu0_q *delta;
    s32 elapsed;
    Direction direction;
    Moby *platform;
    s32 level;
    s32 i;

    if (abs_asm(game_frame_count - crate_break_sound_frame) >= 2) {
        if (crate->classId == 0x1FF) {
            sound_play_class_on_moby_pal(1, 0, crate, 0x1FF);
        } else {
            sound_play_moby_pal(0, 0, crate);
        }
        crate_break_sound_frame = game_frame_count;
    }
    if (abs_asm(game_frame_count - D_00223C24) >= 2) {
        D_00223C24 = game_frame_count;
    }
    if (pvars->crate_above != 0) {
        pvars->crate_above->vars->crate_below = pvars->crate_below;
        pvars->crate_above->vars->flags |= 0x24;
    }
    if (pvars->crate_below != 0) {
        moby_is_crate(pvars->crate_below->vars->crate_above);
        pvars->crate_below->vars->crate_above = pvars->crate_above;
        pvars->crate_below->vars->flags |= 0x24;
    }

    platform = pvars->platform;
    stacked = crate;
    place = &center;
    lift = vu0_lit_x(0.3f);
    do {
        CratePvars *v = stacked->vars;

        v->flags |= 0x20;
        stacked = v->crate_above;
    } while (stacked != 0);

    center = crate->position;
    center = vu0_add_z(center, lift);

    particle = particle_spawn_jittered_puff(place, 1, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f, crate_break_puff_color);
    if (particle != 0) {
        particle->palette = D_00298A58__pal[0x61]->palette;
    }
    for (i = 0; i < 5; i++) {
        Particle *next = particle_spawn_jittered_puff(place, 1, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f, crate_break_puff_color);

        if (next != 0) {
            next->palette = D_00298A58__pal[0x61]->palette;
        }
    }
    /* FAKEMATCH: nothing reads the direction, and neither the test nor the load of the platform leaves code: a struct set in both
     * ways is removed only behind the register allocation. The disc saves $s5 (0x40013C) and never writes or reads it:
     * here the platform holds it over the calls above. Which object the original looked at cannot be seen. */
    direction = (Direction){vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000))};
    if (platform != 0) {
        direction = (Direction){platform->position};
    }
    elapsed = abs_asm(game_frame_count - crate_break_decay_frame[0]);
    if (elapsed > 200) {
        crate_break_decay_frame[0] = game_frame_count;
        recent_crate_break_weight[0] = 0;
    } else if (game_frame_count != crate_break_decay_frame[0]) {
        int_move_toward(recent_crate_break_weight, 0, elapsed >> 2);
        crate_break_decay_frame[0] = game_frame_count;
    }
    if (D_00222E10 >= 0xFB && recent_crate_break_weight[0] < 5) {
        level = 4;
    } else if (D_00222E10 >= 0xC9 && recent_crate_break_weight[0] < 10) {
        level = 3;
    } else if (D_00222E10 >= 0x97 && recent_crate_break_weight[0] < 15) {
        level = 2;
    } else {
        level = 0;
        if (D_00222E10 >= 0x65) {
            level = recent_crate_break_weight[0] < 20;
        }
    }
    if (level != 0) {
        s32 pieces;

        recent_crate_break_weight[0] = recent_crate_break_weight[0] + level;
        pieces = 0;
        switch (crate->classId) {
        case 0x1F4:
        case 0x1FF:
            switch (level) {
            case 1:
                pieces = 1;
                break;
            case 2:
                pieces = 5;
                break;
            case 3:
            default:
                pieces = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            pieces = (1 << (level - 1)) - 1;
            if (pieces >= 0x10) {
                pieces = 15;
            }
            break;
        }
        if (pieces != 0) {

            delta = &offset.q;
            *delta = 0;

            if (pvars->platform != 0 && D_0022038C[0] == 0) {
                platform_get_point_delta(crate, pvars->platform, &crate->position, &offset.q);
            }
            moby_break_into_pieces(crate, pieces, offset.q, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
    }
    crate->state = 3;
    crate->f67 = 0xc;
    crate->flags |= 1;
    crate->collision = 0;
    if (explode != 0) {
        pvars->f15E = 1;
        explosion_spawn(vu0_add_xyz(vu0_resize_copy(crate->basis[2], 0.5f), crate->position), 0, 10, 10, 10, 10, 15, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_00222C50__pal);
    }
    if (crate->classId == 0x1F8) {
        toCamera = unit_of(vu0_sub_xyz(camera_position, eye));
        big_blast_spawn(crate, crate->position, toCamera, 5.0f, 1, 1);
        D_00230380__pal.f40 = 0.2f;
        D_00230380__pal.f48 = 75;
        D_00230380__pal.shake_amplitude = 0.3f;
        D_00230380__pal.shake_frames = 50;
        D_00230380__pal.shake_elapsed = 0;
        D_003660F8__pal[0]->damage_boost_timer = 1500;
        D_003660F8__pal[0]->damage_multiplier = 4.0f;
        if (D_0021E8A4__pal.f21E824 == 0 && D_0021E8A4__pal.f21E828 == 1) {
            D_003660F8__pal[1]->damage_boost_timer = 1500;
            D_003660F8__pal[1]->damage_multiplier = 4.0f;
        }
    }
    if (D_0021E8A4__pal.f21E824 == 0) {
        Hook *hook = class_vtable_get_pal(0x2682, 0, 0x28);

        if (hook != 0 && hook->broken != 0) {
            hook->broken(crate);
        }
    }
}
