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

extern s32 D_00221234;
extern u8 *D_0021E808;
extern f32 D_L01_00223C8C;
extern u8 *sphere_hit_mobys[];
extern vu0_q D_L01_00242460[];
extern s32 D_L01_00223AD0;
extern s32 D_L01_00222B9C;
extern Arc D_L01_00396410[];
extern s16 func_004EEE78(void *);
extern void func_004EEDC8__pal(void *, void *, s32);
extern s32 func_00453CE8(void *);
extern s32 coll_test_sphere(void *, s32, u8 *, s32, f32);
extern void *func_00476F70(void *);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void func_L01_004252B0(u8 *, vu0_q *, s32);
extern void func_00474B88(void *, u8 *, s32, vu0_q, f32);
extern void moby_damage_queue(u8 *, void *);
extern f32 func_00472F70(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void func_L01_004248A8(u8 *);
extern void func_L01_004241D8(void *);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_0046C6B0(void *);
static __inline__ s32 kind_of(u8 *moby) { return (*(u8 **)(moby + 0x24))[0x46]; }
static __inline__ void scatter(vu0_q *v, f32 a, f32 b, f32 c) { *v = func_004FF8C0(&D_L01_00223AD0, a, b, c); }
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) { *out = *v; }

/* Updates a cloud that reaches out to nearby enemies with arcs, hurting each
 * one, and adds a last arc towards a random point. When its timer ends it frees
 * its arcs and removes itself. hit.dir is read before it is set, as on the disc:
 * it is resized to 2 for the first call, then overwritten by the push. */
void func_L01_00424A38(u8 *cloud) {
    vu0_q saved[2];
    Hit hit;
    vu0_q offset;
    vu0_q point;
    vu0_q to;
    u8 *vars = *(u8 **)(cloud + 0xAC);

    if (func_004EEE78(0)) {
        func_004EEDC8__pal(cloud + 0x10, cloud + 0x10, 0);
    }
    if (!func_00453CE8(vars)) {
        s32 count = coll_test_sphere(cloud + 0x10, 1, cloud, 0, D_L01_00223C8C);
        f32 first;
        s32 kind;

        if (count) {
            s32 i;

            for (i = 0; i < count; i++) {
                u8 *class_record = func_00476F70(sphere_hit_mobys[i]);
                if (class_record && (*(u16 *)(sphere_hit_mobys[i] + 0x34) & 0x4000) &&
                    sphere_hit_mobys[i] != *(u8 **)(D_0021E808 + 0x2EF0) && sphere_hit_mobys[i] &&
                    *(u8 **)(sphere_hit_mobys[i] + 0x24) && kind_of(sphere_hit_mobys[i]) == 5) {
                    vu0_q delta;
                    vu0_q push, dir;

                    func_004EB0F8((vu0_q *)(cloud + 0x10), &offset, 0);
                    offset = vu0_resize_copy_in(offset, *(f32 *)(class_record + 0x14), saved);
                    point = vu0_add_xyz(*(vu0_q *)(sphere_hit_mobys[i] + 0x10), offset);
                    kind = 4;
                    func_L01_004252B0(cloud, &point, kind);
                    delta = vu0_sub_xyz(*(vu0_q *)(sphere_hit_mobys[i] + 0x10), *(vu0_q *)(cloud + 0x10));
                    dir = vu0_resize_in(delta, 1.5f, saved);
                    copy_to(&push, &dir);
                    hit.dir = vu0_resize_copy_in(hit.dir, 2.0f, saved);
                    func_00474B88(&hit, cloud, 0x8800, push, 1.0f);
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
        first = func_00472F70();
        scatter(&to, D_L01_00223C8C, first, func_00472F70());
        to = vu0_add_xyz(to, *(vu0_q *)(cloud + 0x10));
        if (coll_test_line((vu0_q *)(cloud + 0x10), &to, 0, cloud, 0)) {
            to = D_L01_00242460[0];
        }
        func_L01_004252B0(cloud, &to, 4);
        func_L01_004248A8(cloud);
        func_00449A28(&D_L01_00222B9C, func_L01_004241D8, cloud);
    } else {
        s32 i;

        for (i = 0; i < D_00221234; i++) {
            D_L01_00396410[i].owner = 0;
        }
        func_0046C6B0(cloud);
    }
}
