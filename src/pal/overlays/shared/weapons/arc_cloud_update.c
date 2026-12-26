/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL counterpart of func_L01_00423DE8. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q dir;          /* 0x00 */
    u8 pad10[8];
    u8 kind;            /* 0x18 */
    u8 strength;        /* 0x19 */
    u16 target_class;   /* 0x1A */
    u8 pad1C[4];
    s32 flags;          /* 0x20 */
    u8 pad24[0xC];
} Hit;

typedef struct {
    u8 pad0[0x9C];
    s32 owner;          /* 0x9C */
    u8 padA0[0x10];
} Arc;

extern s32 arc_cloud_slot_count;
extern u8 *D_0021E808;
extern f32 arc_cloud_reach_radius;
extern u8 *sphere_hit_mobys[];
extern vu0_q D_L01_00242460[];
extern s32 D_L01_00223AD0;
extern s32 D_L01_00222B9C;
extern Arc arc_cloud_slots_l01[];
extern s16 hero_held_class_id_pal(void *);
extern void platform_carry_point(void *, void *, s32);
extern s32 timer_tick_pal(void *);
extern s32 coll_test_sphere(void *, s32, u8 *, s32, f32);
extern void *moby_get_damage_vars_pal(void *);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void arc_cloud_claim_slot(u8 *, vu0_q *, s32);
extern void damage_record_init_pal(void *, u8 *, s32, vu0_q, f32);
extern void moby_damage_queue(u8 *, void *);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void arc_cloud_update_arcs(u8 *);
extern void arc_cloud_draw_ntsc(void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void moby_delete_pal(void *);
static __inline__ s32 kind_of(u8 *moby) { return (*(u8 **)(moby + 0x24))[0x46]; }
static __inline__ void scatter(vu0_q *v, f32 a, f32 b, f32 c) { *v = vector_from_angles_pal(&D_L01_00223AD0, a, b, c); }
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) { *out = *v; }

/* Updates a cloud that reaches out to nearby enemies with arcs, hurting each
 * one, and adds a last arc towards a random point. When its timer ends it frees
 * its arcs and removes itself. hit.dir is read before it is set, as on the disc:
 * it is resized to 2 for the first call, then overwritten by the push. */
void arc_cloud_update(u8 *cloud) {
    vu0_q saved[2];
    Hit hit;
    vu0_q offset;
    vu0_q point;
    vu0_q to;
    u8 *vars = *(u8 **)(cloud + 0xAC);

    if (hero_held_class_id_pal(0)) {
        platform_carry_point(cloud + 0x10, cloud + 0x10, 0);
    }
    if (!timer_tick_pal(vars)) {
        s32 count = coll_test_sphere(cloud + 0x10, 1, cloud, 0, arc_cloud_reach_radius);
        f32 first;
        s32 kind;

        if (count) {
            s32 i;

            for (i = 0; i < count; i++) {
                u8 *class_record = moby_get_damage_vars_pal(sphere_hit_mobys[i]);
                if (class_record && (*(u16 *)(sphere_hit_mobys[i] + 0x34) & 0x4000) &&
                    sphere_hit_mobys[i] != *(u8 **)(D_0021E808 + 0x2EF0) && sphere_hit_mobys[i] &&
                    *(u8 **)(sphere_hit_mobys[i] + 0x24) && kind_of(sphere_hit_mobys[i]) == 5) {
                    vu0_q delta;
                    vu0_q push, dir;

                    up_vector_at((vu0_q *)(cloud + 0x10), &offset, 0);
                    offset = vu0_resize_copy_in(offset, *(f32 *)(class_record + 0x14), saved);
                    point = vu0_add_xyz(*(vu0_q *)(sphere_hit_mobys[i] + 0x10), offset);
                    kind = 4;
                    arc_cloud_claim_slot(cloud, &point, kind);
                    delta = vu0_sub_xyz(*(vu0_q *)(sphere_hit_mobys[i] + 0x10), *(vu0_q *)(cloud + 0x10));
                    dir = vu0_resize_in(delta, 1.5f, saved);
                    copy_to(&push, &dir);
                    hit.dir = vu0_resize_copy_in(hit.dir, 2.0f, saved);
                    damage_record_init_pal(&hit, cloud, 0x8800, push, 1.0f);
                    hit.dir = push;
                    hit.flags = 1;
                    hit.dir = vu0_set_w(hit.dir, vu0_w_bits(0x45AFDF66));
                    kind = 5;
                    hit.kind = kind;
                    hit.strength = 3;
                    hit.target_class = *(u16 *)(sphere_hit_mobys[i] + 0xBC);
                    moby_damage_queue(sphere_hit_mobys[i], &hit);
                }
            }
        }
        first = rand_angle_pal();
        scatter(&to, arc_cloud_reach_radius, first, rand_angle_pal());
        to = vu0_add_xyz(to, *(vu0_q *)(cloud + 0x10));
        if (coll_test_line((vu0_q *)(cloud + 0x10), &to, 0, cloud, 0)) {
            to = D_L01_00242460[0];
        }
        arc_cloud_claim_slot(cloud, &to, 4);
        arc_cloud_update_arcs(cloud);
        callback_list_append_pal(&D_L01_00222B9C, arc_cloud_draw_ntsc, cloud);
    } else {
        s32 i;

        for (i = 0; i < arc_cloud_slot_count; i++) {
            arc_cloud_slots_l01[i].owner = 0;
        }
        moby_delete_pal(cloud);
    }
}
