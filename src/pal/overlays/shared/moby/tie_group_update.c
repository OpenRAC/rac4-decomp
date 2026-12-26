/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 update_dist;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    struct TieGroupVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Link {
    vu0_q basis[4];
    f32 *angle;
    Moby *parent;
    s16 index;
    u8 last;
    u8 bone;
    u8 flags;
    u8 copy;
    u8 period;
    u8 phase;
} Link;

typedef struct TieGroupVars {
    union {
        s64 both;
        s32 half[2];
    } id;
    s32 shrub_group;
    s16 chunk;
    s16 ready;
    f32 turn[3];
    s32 apart;
    f32 swing;
    f32 swing_speed;
    f32 rise;
    f32 rise_speed;
    f32 swing_reach;
    f32 swing_rate;
    f32 rise_reach;
    f32 rise_rate;
    Link links[80];
    Moby *lights[12];
    u8 owner[12];
    u8 count;
} TieGroupVars;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
} Tie;

typedef struct {
    u8 pad00[0x1D];
    u8 kind;
    u8 pad1E[0x20 - 0x1E];
} TieBounds;

typedef struct {
    u8 pad00[0x44];
    s16 id;
} TieClass;

extern void moby_delete_pal(Moby *);
extern void moby_links_build(Moby *, Link *, s32, s32, s32, s32, s32, s32);
extern Moby *moby_spawn_pal(s32, s32);
extern f32 math_sin(f32);
extern void moby_position_sine_bob(Moby *, f32 *, f32 *, f32, f32, f32);
extern void moby_wobble_pal(Moby *, f32 *, f32 *, f32, f32, f32);
extern void matrix_get_euler_angles_pal(vu0_q *, f32 *);
extern void moby_links_update(Moby *, Link *);
extern void moby_update_bounds(Moby *);
extern s32 tie_group_count;
extern s32 D_00266580[];
extern TieBounds *level_tie_bounds;
extern Tie *D_L00_00222EE0;
extern TieClass *D_L00_0032C400[];
extern s16 tie_group_light_classes[];

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void euler_moby(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = b[0];
    vu0_q y = b[1];
    vu0_q z = b[2];
    vu0_q v0 = a[0];
    vu0_q v1 = a[1];
    vu0_q v2 = a[2];
    s32 acc;

    out[0] = vu0_turn_row(v0, x, y, z, acc);
    out[1] = vu0_turn_row(v1, x, y, z, acc);
    out[2] = vu0_turn_row(v2, x, y, z, acc);
}

static __inline__ void set_rows(Moby *moby, const vu0_q *rows) {
    moby->basis[0] = rows[0];
    moby->basis[1] = rows[1];
    moby->basis[2] = rows[2];
}

static __inline__ void turn_links(Link *links, const vu0_q *turn) {
    s32 i = 0;

    do {
        multiply(links[i].basis, turn, links[i].basis);
    } while (links[i++].last != 1);
}

/* Runs a group of linked objects: finds them and gives some of them lights, then swings, lifts and turns the group
 * and puts every part and light in its place. */
void tie_group_update(Moby *moby) {
    TieGroupVars *group = moby->vars;
    s32 i;

    switch (moby->state) {
    case 0:
        if (group->id.both == -1 || group->id.half[0] >= tie_group_count) {
            moby_delete_pal(moby);
            return;
        }
        moby->update_dist = 0xFF;
        {
            s32 light;

            for (light = 0; light < 12; light++) {
                group->lights[light] = 0;
                group->owner[light] = 0xFF;
            }
        }
        group->count = 0;
        moby_links_build(moby, group->links, 80, group->id.half[1], group->id.half[0], group->shrub_group, 7, 0);
        if (group->links[0].last == 0) {
            moby_delete_pal(moby);
            return;
        }
        for (i = 0; i < 80 && group->links[i].last != 0; i++) {
            if (group->links[i].flags == 1) {
                TieBounds *bounds = &level_tie_bounds[group->links[i].index];
                s32 id = D_L00_0032C400[bounds->kind]->id;
                s32 j;

                for (j = 0; j < 5; j++) {
                    if (id == tie_group_light_classes[j * 2]) {
                        group->lights[group->count] = moby_spawn_pal(tie_group_light_classes[j * 2 + 1], 0);
                        if (group->lights[group->count] != 0) {
                            group->lights[group->count]->flags |= 0x100;
                            group->owner[group->count] = i;
                            group->count++;
                        }
                        break;
                    }
                }
            }
        }
        if (group->apart == 0) {
            group->links[0].copy = 1;
            moby->flags |= 0x104;
            euler_moby(moby, moby->angle);
        }
        if (group->swing != 0.0f) {
            group->swing *= 0.017453292f;
        }
        group->swing_speed = math_sin(group->swing) * group->swing_reach;
        group->ready = 1;
        moby->state = 1;
        break;
    case 1:
        if (group->ready == 0 || D_00266580[0] != group->chunk) {
            return;
        }
        if (group->swing_rate > 0.0f) {
            moby_position_sine_bob(moby, &group->swing, &group->swing_speed, group->swing_reach,
                              group->swing_rate * 0.017453292f * 0.020000001f, -1.0f);
        }
        if (group->rise_rate > 0.0f) {
            moby_wobble_pal(moby, &group->rise, &group->rise_speed, group->rise_reach * 0.017453292f,
                          group->rise_rate * 0.017453292f * 0.020000001f, 0.0069813174f);
            if (group->links[0].copy != 0) {
                euler_moby(moby, moby->angle);
            }
        }
        {
            f32 angle[3];
            vu0_q turn[3];

            if (group->apart == 0) {
                angle[0] = group->turn[0] * 0.017453292f * 0.020000001f;
                angle[1] = group->turn[1] * 0.017453292f * 0.020000001f;
                angle[2] = group->turn[2] * 0.017453292f * 0.020000001f;
                euler_basis(turn, angle);
                multiply(moby->basis, turn, moby->basis);
                if (group->rise_rate > 0.0f) {
                    matrix_get_euler_angles_pal(moby->basis, moby->angle);
                }
            } else {
                angle[0] = group->turn[0] * 0.017453292f * 0.020000001f;
                angle[1] = group->turn[1] * 0.017453292f * 0.020000001f;
                angle[2] = group->turn[2] * 0.017453292f * 0.020000001f;
                euler_basis(turn, angle);
                turn_links(group->links, turn);
            }
        }
        moby_links_update(moby, group->links);
        {
            s32 light;

            for (light = 0; light < group->count; light++) {
                Tie *tie = &D_L00_00222EE0[group->links[group->owner[light]].index];

                group->lights[light]->position = tie->position;
                set_rows(group->lights[light], tie->basis);
                moby_update_bounds(group->lights[light]);
            }
        }
        break;
    }
}
