/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x58];
    u8 damage;
    u8 pad59[0xB7];
    vu0_q tip_position;
    u8 pad120[0x478];
    f32 radius;
    u8 pad59C[0x14];
    s32 hit_sound_handle;
    s32 hit_sound_frames;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    union {
        vu0_q q;
        f32 f[4];
    } direction;
    Moby *source_moby;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 class_id;
    f32 damage;
    s32 f20;
    s32 f24;
    s32 f28;
} Damage;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Contact;

typedef struct {
    u8 pad0[0x10];
    u8 is_playing;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

extern Contact D_00242440;
extern Moby *sphere_hit_mobys_full[];
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_queue(Moby *, Damage *);
extern void sound_keep_playing_on_moby(s32 *, Moby *, s32);
extern s32 timer_tick_pal(s32 *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);

/* Whether the thing that was touched is one of the two kinds that react. */
static __inline__ s32 reacts(Contact *contact) {
    Moby *moby = contact->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ f32 dotp(vu0_q a, vu0_q *b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b[1]), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}
static __inline__ vu0_q *matrix(Moby *moby) { return moby->basis; }
/* Burns everything within an object's reach, pushing it to the side it stands on, and keeps the sound of a hit going. */
void hazard_emitter_damage_nearby(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q *center = &vars->tip_position;
    f32 reach = vars->radius;
    s32 count;
    s32 i;

    player_mobys_restore_collision_except(-1);
    count = coll_test_sphere(center, 9, moby, 0, reach);
    if (count != 0) {
        if (reacts(&D_00242440)) {
            Moby *touched = D_00242440.moby;

            if ((u8)(touched->state ^ 3) == 0) {
                func_00474368(touched, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    for (i = 0; i < count; i++) {
        Moby *target = sphere_hit_mobys_full[i];

        if (target != moby) {
            Damage damage;

            damage.source_moby = moby;
            damage.f14 = 0x20001;
            damage.damage = vars->damage;
            damage.f18 = 2;
            damage.f19 = 1;
            damage.class_id = moby->class_id;
            damage.f20 = 0x20001;
            damage.f28 = 0;
            if (dotp(vu0_sub_xyz(target->position, moby->position), moby->basis) < 0.0f) {
                damage.direction.q = vu0_neg_xyz(matrix(moby)[1]);
                vu0_unit_xy(&damage.direction.q);
                damage.direction.f[2] = 1.0f;
                damage.direction.f[3] = 5627.925f;
            } else {
                damage.direction.q = matrix(moby)[1];
                vu0_unit_xy(&damage.direction.q);
                damage.direction.f[2] = 1.0f;
                damage.direction.f[3] = 5627.925f;
            }
            if (damage.damage > 0.0f) {
                moby_damage_queue(sphere_hit_mobys_full[i], &damage);
                if (sphere_hit_mobys_full[i]->class_id == 0x23F7 || sphere_hit_mobys_full[i]->class_id == 0x268B) {
                    vars->hit_sound_frames = 50;
                }
            }
        }
    }
    if (vars->hit_sound_frames != 0) {
        sound_keep_playing_on_moby(&vars->hit_sound_handle, moby, 3);
        timer_tick_pal(&vars->hit_sound_frames);
    } else {
        Sound *sound = sound_from_handle(vars->hit_sound_handle);

        if (sound != 0 && moby == sound->moby && sound->is_playing != 0) {
            sound_stop_handle(vars->hit_sound_handle);
            vars->hit_sound_handle = -1;
        }
    }
}
