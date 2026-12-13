/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 31/456 (11 words differ).
 * First differing words at +0x4C, +0x50, +0x54, +0x58.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00591E30 nonmatching/pal/shared/func_L00_00591E30.c --diff
 */
#include "vu0.h"
typedef struct {
    int id, min, max, timer, handle, enabled;
} State;
typedef struct {
    u8 pad[8];
    State *s;
    f32 radius;
    u8 rest[48];
    vu0_q pos;
} Object;
typedef struct {
    u8 pad[16], active, rest[47];
    Object *owner;
} Entry;
typedef struct {
    u8 pad[24], flag, rest[7];
} Row;
extern vu0_q D_L00_0022CAC0;
extern Row *D_L00_002223EC;
extern Entry *func_004546C8(int);
extern int func_00453CE8(int *);
extern int func_L00_00670B18(int, int, Object *, int);
extern int func_00472E40(int);
extern void func_004E2A48(int);
void func_L00_00591E30(Object *o) {
    vu0_q tmp[2], d;
    State *s = o->s;
    Entry *e;
    f32 dist;
    int flags, active;
    if (!s->enabled)
        return;
    if (s->id < 0)
        return;
    d = vu0_sub_xyz(D_L00_0022CAC0, o->pos);
    tmp[1] = vu0_sqrt_x(tmp, vu0_dot_xyz(d, d));
    dist = vu0_read_x(tmp[1]);
    if (dist < o->radius) {
        flags = 0;
        active = 0;
        if (D_L00_002223EC[s->id].flag)
            flags |= 4;
        e = func_004546C8((s16)s->handle);
        if (e && o == e->owner && e->active)
            active = 1;
        if (!active && func_00453CE8(&s->timer)) {
            s->handle = func_L00_00670B18(s->id, flags, o, 1024);
            if (s->max > 0)
                s->timer = (int)((s->min + func_00472E40(s->max - s->min)) * 50.0f);
        }
    } else if (o->radius + 1.0f < dist) {
        e = func_004546C8((s16)s->handle);
        if (e && o == e->owner && e->active) {
            func_004E2A48(s->handle);
            s->handle = -1;
        }
    }
}
