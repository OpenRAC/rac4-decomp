/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct { s32 a[7]; } Seven;
typedef struct {
    Seven ids;
    vu0_q table[8];
} Work;
extern Seven station_boss_turret_order;
extern u8 *station_turret_spawn(u8 *, vu0_q, s32, s32, s32);

/* Entry n of the table turned and moved by the four rows of m, the result kept in the last entry. */
static __inline__ vu0_q xform(Work *w, vu0_q *m, s32 n)
{
    s32 acc;
    vu0_q v = *(w->table + n);
    vu0_q r = vu0_turn4_row(v, m[0], m[1], m[2], m[3], acc);

    w->table[7] = r;
    return r;
}

/* Places the object at the skipped slot of a row of seven points and spawns a model at every other slot
   whose number is next in line. */
void station_boss_spawn_turrets(u8 *object, s32 skip)
{
    u8 *state = *(u8 **)(object + 0xAC);
    Work l;
    vu0_q moved;
    vu0_q zero;
    u8 **slots;
    s32 left;
    s32 i;

    l.ids = station_boss_turret_order;
    left = 6;
    do {
        left--;
    } while (left != -1);
    zero = vu0_z_const(0);
    l.table[0] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0xC0F00000));
    l.table[1] = pcpyld_asm(zero, vu0_xy_const(0, 0xC0A00000));
    l.table[2] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0xC0200000));
    l.table[3] = pcpyld_asm(zero, vu0_xy_const(0, 0));
    l.table[4] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0x40200000));
    l.table[5] = pcpyld_asm(zero, vu0_xy_const(0, 0x40A00000));
    i = 0;
    l.table[6] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0x40F00000));
    moved = xform(&l, (vu0_q *)(state + 0x7B0), skip);
    *(vu0_q *)(object + 0x10) = vu0_add_xyz(moved, *(vu0_q *)(state + 0x7F0));
    slots = (u8 **)(state + 0x6B0);
    for (; i < 6; i++) {
        if (i != skip && *(s32 *)(state + 0x800) == (l.ids.a[i] * 5 + 2) / 6) {
            s32 k = i - (skip < i);
            vu0_q t;

            moved = xform(&l, (vu0_q *)(state + 0x7B0), i);
            t = vu0_add_xyz(moved, *(vu0_q *)(state + 0x7F0));
            {
                u8 *spawned = station_turret_spawn(object, t, 0, i - 3, state[0x289]);
                u8 **slot = slots + k;

                *slot = spawned;
            }
            *(s32 *)(state + 0x800) += 1;
        }
    }
}
