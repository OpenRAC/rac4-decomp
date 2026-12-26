/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q position;
    f32 damage;
    u8 pad14[4];
    s32 frames;
    f32 radius;
    f32 outer;
    f32 speed;
    f32 limit;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    void *owner;
} Moby;

typedef struct {
    u8 pad00[0xA];
    u8 damage;
} Weapon;

typedef struct {
    u8 pad00[0x30];
} Record;

extern void sound_stop_moby_voices(Moby *, s32);
extern void moby_delete_pal(Moby *);
extern void callback_list_append_pal(void *, void *, Moby *);
extern Weapon *moby_get_damage_vars_pal(void *);
extern void damage_record_init_pal(void *, void *, s32, vu0_q, f32);
extern s32 coll_test_line(void *, void *, s32, void *, void *);
extern f32 angle_add_pal(f32, f32);
extern void damage_ring_draw(Moby *);
extern s32 D_L01_00222B98;
extern s32 D_L00_00222390[2];

/* The point at an angle on a circle in the ground plane. */
static __inline__ vu0_q rim(f32 angle, f32 radius, f32 *sc) {
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return vu0_join(vu0_quad_floats(sc[1] * radius, sc[0] * radius), vu0_pair_const_q(0, 0));
}

/* Widens a damage ring each frame until its limit: a line round it at the ground and one half a unit lower. */
void damage_ring_update(Moby *moby) {
    Vars *vars = moby->vars;
    f32 damage, heading, step;
    s32 i, j;

    switch (moby->state) {
    case 0:
        vars->position = moby->position;
        moby->state = 3;
        vars->frames = 0;
        break;
    case 3: {
        Record record;
        f32 pair[2];
        struct {
            vu0_q to, from;
        } line;
        vu0_q low, drop;

        vars->frames++;
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        sound_stop_moby_voices(moby, 1);
        if (vars->radius > vars->limit) {
            moby_delete_pal(moby);
            return;
        }
        callback_list_append_pal(&D_L01_00222B98, damage_ring_draw, moby);
        damage = 2.0f;
        step = vars->speed * 0.020000001f;
        vars->radius += step;
        vars->outer += step;
        if (moby->owner != 0) {
            Weapon *weapon = moby_get_damage_vars_pal(moby->owner);

            if (weapon != 0) {
                damage = weapon->damage;
            }
        }
        if (vars->damage != 0.0f) {
            damage = vars->damage;
        }
        heading = 0.5235988f;
        damage_record_init_pal(&record, moby, 0x400001, *(vu0_q *)D_L00_00222390, damage);
        drop = vu0_const_x(0x3F000000);
        line.from = vu0_set_xyz(line.from, rim(0.0f, vars->radius, pair));
        line.from = vu0_add_xyz(line.from, moby->position);
        for (i = 0; i < 12; i++) {
            line.to = vu0_set_xyz(line.to, rim(heading, vars->radius, pair));
            line.to = vu0_add_xyz(line.to, moby->position);
            coll_test_line(&line.from, &line.to, 9, moby->owner, &record);
            heading = angle_add_pal(heading, 0.5235988f);
            line.from = line.to;
        }
        low = moby->position;
        low = vu0_set_w(low, vu0_w_const(0x3F80));
        low = vu0_sub_z(low, drop);
        line.from = vu0_set_xyz(line.from, rim(heading, vars->radius, pair));
        line.from = vu0_add_xyz(line.from, low);
        heading = 0.5235988f;
        for (j = 0; j < 13; j++) {
            line.to = vu0_set_xyz(line.to, rim(heading, vars->radius, pair));
            line.to = vu0_add_xyz(line.to, low);
            coll_test_line(&line.from, &line.to, 9, moby->owner, &record);
            heading = angle_add_pal(heading, 0.5235988f);
            line.from = line.to;
        }
        break;
    }
    }
}
