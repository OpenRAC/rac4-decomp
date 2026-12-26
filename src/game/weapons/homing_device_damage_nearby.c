/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x16];
    u8 owner;
    u8 f17;
    u8 pad18[0x33 - 0x18];
    u8 team;
} HomingDeviceDamageVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    HomingDeviceDamageVars *vars;
    u8 padB0[0xBC - 0xB0];
    u16 classId;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    vu0_q push;
    Moby *source;
    s32 flags;
    u8 f18;
    u8 f19;
    s16 class_id;
    f32 amount;
    s32 f20;
    s32 pad24[3];
} DamageRecord;

typedef struct {
    s32 f0;
    s32 f4;
} Boost;

typedef struct {
    u32 handle;
    u8 pad4[0x25CC - 4];
    s32 state;
    u8 pad25D0[0x26E4 - 0x25D0];
    s32 weapons;
    u8 pad26E8[0x2F14 - 0x26E8];
    s32 team;
    u8 pad2F18[0x2F28 - 0x2F18];
    Boost *boost;
    u8 pad2F2C[0x2FB0 - 0x2F2C];
    f32 scale;
} Hero;

typedef struct {
    u8 pad0[0x2F];
    u8 damage_kind;
} Weapon;

typedef struct {
    u8 pad0[0x20];
    struct {
        Moby *moby;
        u8 pad4[0x2C];
    } list[1];
} Hits;

extern s32 is_online_game;
extern u32 object_id_type_mask;
extern s32 object_id_type_shift;
extern Hits shared_scratch_buffer;

extern Hero *hero_get_by_index(s32);
extern Hero *moby_get_guber(Moby *);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern Weapon *weapon_def_get(s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 coll_test_line_mobys(vu0_q *, vu0_q *, s32, Moby *, s32, Hits *);
extern void homing_device_set_hit_push(Moby *, Moby *, DamageRecord *, s32);
extern void moby_damage_queue(Moby *, DamageRecord *);

typedef struct {
    vu0_q *rows;
} Basis;

typedef struct {
    u8 on;
} Flag;

static __inline__ u8 boosted(Hero *hero) {
    Flag flag;

    flag.on = 0;
    if (hero != NULL && hero->state != 0x9B && hero->boost != NULL) {
        flag.on = hero->boost->f4 != 0;
    }
    return flag.on;
}

/* Hurts everything of another team that touches one of three lines across the object, with what the owner's weapon has fitted. */
void homing_device_damage_nearby(Moby *moby) {
    DamageRecord damage;
    vu0_q line[2];
    Basis basis;
    HomingDeviceDamageVars *vars = moby->vars;
    f32 scale = 1.0f;
    Hero *hero = hero_get_by_index(vars->owner);
    s32 strong;
    s32 i;
    s32 hit_index;

    if (boosted(hero)) {
        scale = hero->scale;
    }
    damage.source = moby;
    damage.flags = 0x801;
    if (is_online_game == 1) {
        if (vars->f17 == 0) {
            damage.amount = scale * 25.0f;
        } else {
            damage.amount = scale * 40.0f;
        }
    } else {
        damage.amount = weapon_get_level_value(hero->weapons, 8, 0, 1);
    }
    damage.f18 = 9;
    damage.f20 = 0;
    if (is_online_game == 1) {
        damage.f19 = 0;
    } else {
        damage.f19 = weapon_def_get(8, 0)->damage_kind;
    }
    damage.class_id = moby->classId;
    if (weapon_get_omega_mod(hero->weapons, 8) == 3) {
        damage.flags |= 0x800000;
    }
    if (weapon_get_omega_mod(hero->weapons, 8) == 7) {
        damage.flags |= 0x80;
    }
    if (weapon_get_omega_mod(hero->weapons, 8) == 8) {
        damage.flags |= 0x40;
    }
    if (weapon_get_omega_mod(hero->weapons, 8) == 6) {
        damage.flags |= 0x100;
    }
    if (weapon_get_omega_mod(hero->weapons, 8) == 5) {
        damage.flags |= 0x400;
    }
    strong = alpha_mod_installed_count(hero->weapons, 8, 4);
    damage.f19 += strong;
    for (i = 0, basis.rows = moby->basis; i < 3; i++) {
        vu0_q half;
        Hero *owner;
        s32 team;
        s32 hit_count;
        Hits *hits;

        switch (i) {
        case 0: {
            vu0_q pos;

            pos = moby->pos;
            line[0] = vu0_add_xyz(pos, basis.rows[1]);
            line[1] = vu0_sub_xyz(pos, basis.rows[1]);
            break;
        }
        case 1:
        default: {
            vu0_q pos;

            pos = moby->pos;
            half = vu0_lit_x(0.5f);
            line[1] = vu0_sub_xyz(vu0_add_xyz(pos, basis.rows[1]), vu0_scale_xyz(basis.rows[2], half));
            line[0] = vu0_sub_xyz(vu0_sub_xyz(pos, basis.rows[1]), vu0_scale_xyz(basis.rows[2], half));
            break;
        }
        case 2: {
            vu0_q pos;

            pos = moby->pos;
            half = vu0_lit_x(0.5f);
            line[0] = vu0_add_xyz(vu0_add_xyz(pos, basis.rows[1]), vu0_scale_xyz(basis.rows[2], half));
            line[1] = vu0_add_xyz(vu0_sub_xyz(pos, basis.rows[1]), vu0_scale_xyz(basis.rows[2], half));
            break;
        }
        }
        owner = hero_get_by_index(vars->owner);
        team = owner != NULL ? owner->team : vars->team;
        hits = &shared_scratch_buffer;
        hit_count = coll_test_line_mobys(&line[0], &line[1], 1, moby, 0, hits);
        for (hit_index = 0; hit_index < hit_count; hit_index++) {
            Moby *target = hits->list[hit_index].moby;

            if (is_online_game == 1) {
                Hero *other = moby_get_guber(target);

                if (other != NULL && ((other->handle & object_id_type_mask) >> object_id_type_shift) == 0 && other->team == team) {
                    continue;
                }
            }
            homing_device_set_hit_push(moby, target, &damage, strong);
            moby_damage_queue(target, &damage);
        }
    }
}
