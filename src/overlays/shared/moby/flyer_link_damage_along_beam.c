/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x218];
    u8 damage;
    u8 pad219[0x57];
    vu0_q direction;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *pvars;
    u8 padB0[0xC];
    s16 class_id;
} Moby;

typedef struct {
    vu0_q f00;
    vu0_q f10;
    Moby *moby;
} Hit;

typedef struct {
    vu0_q direction;
    Moby *source;
    s32 damage_flags;
    u8 f18;
    u8 f19;
    s16 source_class;
    f32 damage;
    s32 f20;
    s32 f24;
    s32 f28;
} Damage;

extern Hit D_00240740[];

extern s32 coll_test_line_mobys(vu0_q *, vu0_q *, s32, Moby *, s32, Hit *);
extern void moby_damage_queue(Moby *, Damage *);
extern void sound_play_class_on_moby(s32, s32, s32, s32);

/* Damages every moby of another team that the line between two points hits. */
void flyer_link_damage_along_beam(s32 id, Moby *moby, vu0_q from, vu0_q to) {
    Vars *vars = moby->pvars;
    Hit *hit = D_00240740;
    s32 found = 0;
    s32 count = coll_test_line_mobys(&from, &to, 9, moby, 0, hit);
    Damage damage;
    s32 i;

    damage.source = moby;
    damage.damage_flags = 0x20001;
    damage.damage = vars->damage;
    damage.f20 = 0x20001;
    damage.f18 = 5;
    damage.f19 = 1;
    damage.source_class = moby->class_id;
    damage.f28 = 0;
    damage.direction = moby->pvars->direction;
    vu0_normalize(&damage.direction);
    for (i = 0; i < count; i++) {
        Moby *target = hit[i].moby;

        if (target->class_id != moby->class_id) {
            found = 1;
            if (damage.damage > 0.0f) {
                moby_damage_queue(target, &damage);
            }
        }
    }
    if (found) {
        sound_play_class_on_moby(5, 0, id, moby->class_id);
    }
}
