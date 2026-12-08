/* cflags: -fmove-all-movables */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Type2;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Type2 *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x86];
    s16 fBC;
} Moby;

extern void *func_00476690(void *object);
extern void *func_0046D428(s32 object_class, s32 selector, s32 unused);
extern f32 func_0047A298(u128 *pos, Moby *moby, f32 a, f32 b, f32 c, f32 d, s32 *blocked);
extern Moby *D_00264CE0[];

/* Returns the non-blocked moby of the NULL-terminated list D_00264CE0 with the smallest func_0047A298 distance; with check set, skips more mobys by flags, class id and func_0046D428. */
Moby *func_0047A470(u128 pos, s32 check, f32 a, f32 b, f32 c, f32 d)
{
    s32 i;
    Moby *m;
    Moby *best = NULL;
    f32 bestDist = 1e8f;
    f32 dist;
    s32 blocked;

    for (i = 0; (m = D_00264CE0[i]) != NULL; i++) {
        f32 *info = func_00476690(m);
        s32 *hook;

        if (info == NULL || *info == 0.0f) {
            continue;
        }
        if (check) {
            if (m->f34 & 2) {
                continue;
            }
            if (m == NULL || m->f20 == 0xFE || m->f20 == 0xFD || m->f31 == 0 || m->f24 == NULL
                || m->f24->f46 != 5) {
                continue;
            }
            if (m->fBC == 0x1A17 || m->fBC == 0x1B27 || m->fBC == 0x1AE6 || m->fBC == 0x1D87) {
                continue;
            }
            hook = func_0046D428(m->fBC, 6, 0xD0);
            if (hook != NULL && *hook == 1) {
                continue;
            }
        }
        dist = func_0047A298(&pos, m, a, b, c, d, &blocked);
        if (blocked == 0 && dist < bestDist) {
            bestDist = dist;
            best = m;
        }
    }
    return best;
}
