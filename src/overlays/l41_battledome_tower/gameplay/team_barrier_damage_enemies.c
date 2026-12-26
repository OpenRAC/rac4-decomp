/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[4];
    void *source;
    s32 flags;
    u8 f18;
    u8 f19;
    s16 classId;
    f32 amount;
    s32 f20;
    s32 pad24[3];
} Damage;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x9C];
    u16 classId;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    u32 uid;
    u8 pad4[0x2F10];
    s32 team;
} Guber;

typedef struct {
    u8 pad0[0x20];
    struct {
        Moby *moby;
        u8 pad4[0x2C];
    } list[1];
} Hits;

extern Hits coll_line_hits;
extern u32 guber_uid_type_mask_l41;
extern s32 guber_uid_type_shift_l41;

extern s32 team_barrier_get_team(Moby *);
extern s32 coll_test_line_mobys(vu0_q *, vu0_q *, s32, Moby *, s32, Hits *);
extern Guber *moby_get_guber(Moby *);
extern void moby_damage_queue(Moby *, Damage *);

/* Hurts everything of another team that touches one of three lines across the object, at three heights. */
void team_barrier_damage_enemies(Moby *moby) {
    Damage damage;
    vu0_q start;
    vu0_q end;
    vu0_q *basis = moby->basis;
    vu0_q half = vu0_const_x(0x3FC00000);
    s32 i;
    s32 k;

    damage.source = moby;
    damage.flags = 0x811;
    damage.amount = 25.0f;
    damage.f18 = 1;
    damage.classId = moby->classId;
    damage.f20 = 0;
    damage.f19 = 0;
    for (i = 0; i < 3; i++) {
        vu0_q up;
        vu0_q pos;
        s32 team;
        s32 count;
        Hits *hits;

        switch (i) {
        case 0:
            pos = moby->pos;
            up = vu0_scale_xyz(basis[2], vu0_lit_x(0.45f));
            start = vu0_add_xyz(vu0_add_xyz(pos, vu0_scale_xyz(basis[1], half)), up);
            end = vu0_add_xyz(vu0_sub_xyz(pos, vu0_scale_xyz(basis[1], half)), up);
            break;
        case 1:
        default:
            pos = moby->pos;
            up = vu0_scale_xyz(basis[2], vu0_lit_x(1.1f));
            end = vu0_add_xyz(vu0_add_xyz(pos, vu0_scale_xyz(basis[1], half)), up);
            start = vu0_add_xyz(vu0_sub_xyz(pos, vu0_scale_xyz(basis[1], half)), up);
            break;
        case 2:
            pos = moby->pos;
            up = vu0_scale_xyz(basis[2], vu0_lit_x(1.8f));
            start = vu0_add_xyz(vu0_add_xyz(pos, vu0_scale_xyz(basis[1], half)), up);
            end = vu0_add_xyz(vu0_sub_xyz(pos, vu0_scale_xyz(basis[1], half)), up);
            break;
        }
        team = team_barrier_get_team(moby);
        hits = &coll_line_hits;
        count = coll_test_line_mobys(&start, &end, 1, moby, 0, hits);
        for (k = 0; k < count; k++) {
            Moby *target = hits->list[k].moby;
            Guber *guber = moby_get_guber(target);

            if (guber == NULL || ((guber->uid & guber_uid_type_mask_l41) >> guber_uid_type_shift_l41) != 0 || guber->team != team) {
                moby_damage_queue(target, &damage);
            }
        }
    }
}
