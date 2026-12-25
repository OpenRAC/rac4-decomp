/* Not matching yet: BYTES 22/1004 (10 words differ) (tools/try_func.py func_L01_00423DE8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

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

extern s32 D_00221184;
extern u8 *D_0021E808;
extern f32 D_00223B8C;
extern u8 *D_00247800[];
extern vu0_q D_00242360[];
extern s32 D_002239D0;
extern s32 D_00222A9C;
extern Arc D_00396410[];

extern s16 func_004EDE40(void *);
extern void func_004EDD90(void *, void *, s32);
extern s32 func_004534D0(void *);
extern s32 func_L00_005A7230(void *, s32, u8 *, s32, f32);
extern void *func_00476690(void *);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern void func_L01_00424660(u8 *, vu0_q *, s32);
extern void func_004742B0(void *, u8 *, s32, vu0_q, f32);
extern void func_00474488(u8 *, void *);
extern f32 func_00472690(void);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void func_L01_004248A8(u8 *);
extern void func_L01_004241D8(void *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_0046BDD0(void *);

static __inline__ s32 kind_of(u8 *moby) { return (*(u8 **)(moby + 0x24))[0x46]; }
static __inline__ void scatter(vu0_q *v, f32 a, f32 b, f32 c) { *v = func_004FE850(&D_002239D0, a, b, c); }

static __inline__ void add_to(vu0_q *v, const vu0_q *b) { *v = vu0_add_xyz(*v, *b); }

/* Updates a cloud that reaches out to nearby enemies with arcs, hurting each
 * one, and adds a last arc towards a random point. When its timer ends it frees
 * its arcs and removes itself. The hit's direction is resized before it is set,
 * as on the disc: its result is overwritten. */
void func_L01_00423DE8(u8 *cloud) {
    vu0_q saved[2];
    Hit hit;
    vu0_q offset;
    vu0_q point;
    vu0_q to;
    u8 *vars = *(u8 **)(cloud + 0xAC);

    if (func_004EDE40(0)) {
        func_004EDD90(cloud + 0x10, cloud + 0x10, 0);
    }
    if (!func_004534D0(vars)) {
        s32 count = func_L00_005A7230(cloud + 0x10, 1, cloud, 0, D_00223B8C);
        f32 first;
        s32 kind;
        vu0_q *hitp;
        vu0_q step;

        if (count) {
            if (count > 0) {
                u8 **hits = D_00247800;
                s32 left = count;
                do {
                    u8 *record = func_00476690(*hits);
                    if (record && (*(u16 *)(*hits + 0x34) & 0x4000) &&
                        *hits != *(u8 **)(D_0021E808 + 0x2EF0) && *hits &&
                        *(u8 **)(*hits + 0x24) && kind_of(*hits) == 5) {
                        vu0_q delta;
                        vu0_q push, dir;

                        func_004EA1C8((vu0_q *)(cloud + 0x10), &offset, 0);
                        offset = vu0_resize_copy_in(offset, *(f32 *)(record + 0x14), saved);
                        point = vu0_add_xyz(*(vu0_q *)(*hits + 0x10), offset);
                        kind = 5;
                        func_L01_00424660(cloud, &point, kind);
                        delta = vu0_sub_xyz(*(vu0_q *)(*hits + 0x10), *(vu0_q *)(cloud + 0x10));
                        push = vu0_copy(vu0_resize_in(delta, 1.5f, saved));
                        hit.dir = vu0_resize_copy_in(hit.dir, 2.0f, saved);
                        func_004742B0(&hit, cloud, 0x8800, push, 1.0f);
                        hit.dir = push;
                        hit.flags = 1;
                        hit.dir = vu0_set_w(hit.dir, vu0_w_bits(0x45AFDF66));
                        kind = 5;
                        hit.kind = kind;
                        hit.strength = 3;
                        hit.target_class = *(u16 *)(*hits + 0xBC);
                        func_00474488(*hits, &hit);
                    }
                } while (--left, hits++, left != 0);
            }
        }
        first = func_00472690();
        scatter(&to, D_00223B8C, first, func_00472690());
        to = vu0_add_xyz(to, *(vu0_q *)(cloud + 0x10));
        if (func_00441088((vu0_q *)(cloud + 0x10), &to, 0, cloud, 0)) {
            to = D_00242360[0];
        }
        func_L01_00424660(cloud, &to, 5);
        func_L01_004248A8(cloud);
        func_004493E8(&D_00222A9C, func_L01_004241D8, cloud);
    } else {
        s32 i;

        for (i = 0; i < D_00221184; i++) {
            D_00396410[i].owner = 0;
        }
        func_0046BDD0(cloud);
    }
}
