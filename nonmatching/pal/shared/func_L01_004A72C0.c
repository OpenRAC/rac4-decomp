/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 74/464 (34 words differ).
 * First differing words at +0x60, +0x74, +0x84, +0x88.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004A72C0 nonmatching/pal/shared/func_L01_004A72C0.c --diff
 */
#include "vu0.h"
typedef struct Obj Obj;
typedef struct {
    u8 pad[0x6bc];
    int *mode;
    int unused;
    Obj *current;
} Data;
struct Obj {
    u8 pad[16];
    vu0_q pos;
    u8 type, rest[0x46], busy, res, kind, tail[0x42];
    Data *data;
};
typedef struct {
    s32 a, b, state;
} Info;
extern Obj *D_L01_0028D320[];
extern u8 *D_L01_0021E888[];
extern Info *func_0048FEF8(Obj *);
Obj *func_L01_004A72C0(Obj *self, vu0_q pos) {
    Data *d = self->data;
    Obj *best, **it, *o;
    Info *info;
    f32 limit, range, dist;
    vu0_q v, ones;
    union {
        vu0_q q;
        f32 x;
    } slot;
    u8 ok;
    if (d->current && d->mode && *d->mode == 7)
        return d->current;
    best = NULL;
    limit = 64.0f;
    if (self->kind == 2)
        limit = 144.0f;
    o = D_L01_0028D320[0];
    it = D_L01_0028D320;
    if (!o)
        goto done;
    range = limit;
loop:
    if (o->type == 254)
        goto next;
    if (o->type == 253)
        goto next;
    info = func_0048FEF8(o);
    if (!info || info->state != 1)
        goto next;
    if (o->busy && o != d->current)
        goto next;
    v = o->pos;
    ones = vu0_ones();
    v = vu0_sub_xyz(pos, v);
    slot.q = vu0_reduce_xyz(vu0_square(v), ones);
    dist = vec_x(slot.q);
    ok = 0;
    if (dist < limit) {
        v = vu0_sub_xyz(o->pos, *(vu0_q *)(D_L01_0021E888[0] + 0xa0));
        slot.q = vu0_reduce_xyz(vu0_square(v), ones);
        if (vec_x(slot.q) < range && __builtin_fabsf(vec_z(pos) - *(f32 *)((u8 *)o + 0x18)) < 2.5f)
            ok = 1;
    }
    if (ok) {
        limit = dist;
        best = o;
    }
next:
    if ((o = *++it) != NULL)
        goto loop;
done:
    return best;
}
