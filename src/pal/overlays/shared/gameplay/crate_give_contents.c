/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad000[0x15A];
    s16 f15A;
    u8 pad15C[3];
    u8 f15F;
    u8 pad160[0x22C - 0x160];
    u8 f22C;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[4];
    s16 fB4;
    u8 padB6[6];
    s16 oclass;
} Moby;

typedef struct {
    u8 pad000[0x301];
    u8 f301;
    u8 pad302[2];
} Slot;

typedef struct {
    u8 unused[0x170];
    u8 *sprite_bytes;
} Sheets;

typedef struct {
    void (*spawn)(vu0_q *, s32, s32);
} Hook;

extern Slot level_progress[];
extern s32 current_level;
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;
extern u8 bolt_multiplier_bonus[];
extern s32 crate_bolts_by_level[];
extern u8 *hero_pointers_pal[];
extern Sheets particle_texture_table;
extern u8 D_L00_00222390[8];

extern void bolt_drops_spawn(Moby *, s32, s32);
extern f32 rand_range_signed_pal(f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);
extern s32 local_vehicle_suppresses_ammo_drops(void);
extern s32 ammo_pickup_choose_weapon(Moby *, s32 *);
extern Hook *class_vtable_get_pal(s32, s32, s32);

/* Gives out what a broken crate holds: bolts and the doubled-bolts timer with its sparks for class 0x1F7, a
   health boost for class 0x1FA, or pickups of the chosen weapon's ammo. */
void crate_give_contents(Moby *moby) {
    Vars *vars;
    s32 kind;
    u8 *particle;
    f32 size;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 count;
    s32 total;
    Hook *hook;
    s32 bolts;
    s32 busy;
    vu0_q position;
    vu0_q spot;
    vu0_q aim;

    vars = moby->vars;
    kind = vars->f15A == 0;
    if (moby->oclass == 0x1F5 || moby->oclass == 0x200 || moby->oclass == 0x1F7 || moby->oclass == 0x1FA ||
        moby->oclass == 0x1FF) {
        kind = 0;
    }
    if (kind != 0) {
        return;
    }
    if (moby->oclass != 0x1F5 && moby->oclass != 0x200) {
        if (moby->oclass == 0x1F7) {
            if (vars->f22C != 0) {
                Slot *slot = &level_progress[(current_level - 1) % 20];

                slot->f301 |= 1 << vars->f22C;
            }
            bolts = crate_bolts_by_level[current_level];
            if (bolt_multiplier_bonus[0] + 1 >= 2) {
                bolts *= bolt_multiplier_bonus[0] + 1;
            }
            bolt_drops_spawn(moby, bolts, 0x14);
            *(s16 *)(hero_pointers_pal[0] + 0x41C) = 150;
            if (multiplayer_match_mode == 0 && D_0021EE58 == 1) {
                *(s16 *)(hero_pointers_pal[1] + 0x41C) = 150;
            }
            position = moby->position;
            position = vu0_add_z(position, vu0_const_x(0x3F000000));
            size = 157500.0f;
            for (i = 0; i < 2; i++) {
                particle = particle_spawn_fading_ember(&position, D_L00_00222390, 0x32, 6, 0x302030,
                                         (s32)rand_range_signed_pal(1.0f, -1.0f), size * 6.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
                if (particle) {
                    particle[2] = particle_texture_table.sprite_bytes[1];
                }
            }
            for (j = 0; j < 2; j++) {
                particle = particle_spawn_fading_ember(&position, D_L00_00222390, 0x32, 0x7F, 0x403040,
                                         (s32)rand_range_signed_pal(1.0f, -1.0f), size * 5.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
                if (particle) {
                    particle[2] = particle_texture_table.sprite_bytes[0];
                }
            }
            for (k = 0; k < 30; k++) {
                vector_random_speed_pal(&spot, 1.5f, 2.0f);
                {
                    vu0_q middle = position;
                    spot = vu0_add_xyz(spot, middle);
                    aim = vu0_sub_xyz(middle, spot);
                }
                aim = vu0_resize_at(&aim, 0.40000004f);
                particle_spawn_ray(&spot, &aim, 0x25, 5.0f);
            }
        } else if (moby->oclass == 0x1FA) {
            hero_pointers_pal[0][0x2FB8] = 0;
            if (multiplayer_match_mode == 0 && D_0021EE58 == 1) {
                hero_pointers_pal[1][0x2FB8] = 1;
            }
        } else {
            kind = vars->f15F;
            busy = local_vehicle_suppresses_ammo_drops();
            if (busy == 0) {
                total = ammo_pickup_choose_weapon(moby, &kind);
                total = total > 0 ? total : 1;
                count = total;
                hook = class_vtable_get_pal(0xAE0, 0, 4);
                if (hook && hook->spawn) {
                    for (n = 0; n < count; n++) {
                        hook->spawn(&moby->position, -1, -1);
                    }
                }
            }
        }
    }
    if (moby->fB4 != 0) {
        moby->fB4 = 0;
    }
}
