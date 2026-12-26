/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { s32 a[7]; } Seven;
typedef struct {
    Seven order;
    vu0_q points[8];
} Work;
extern Seven station_boss_turret_order;
extern u8 *station_turret_spawn(u8 *, vu0_q, s32, s32, s32);

/* Entry n of the table turned and moved by the four rows of m, the result kept in the last entry. */
static __inline__ vu0_q xform(Work *w, vu0_q *m, s32 n)
{
    s32 acc;
    vu0_q v = *(w->points + n);
    vu0_q r = vu0_turn4_row(v, m[0], m[1], m[2], m[3], acc);

    w->points[7] = r;
    return r;
}

/* Places the boss at formation point boss_slot of seven, using its matrix and origin, and spawns
   a turret at each of the first six other points whose order number is next in line. */
void station_boss_spawn_turrets(u8 *moby, s32 boss_slot)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    Work work;
    vu0_q point;
    vu0_q zero;
    u8 **turrets;
    s32 left;
    s32 i;

    work.order = station_boss_turret_order;
    left = 6;
    do {
        left--;
    } while (left != -1);
    zero = vu0_z_const(0);
    work.points[0] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0xC0F00000));
    work.points[1] = pcpyld_asm(zero, vu0_xy_const(0, 0xC0A00000));
    work.points[2] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0xC0200000));
    work.points[3] = pcpyld_asm(zero, vu0_xy_const(0, 0));
    work.points[4] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0x40200000));
    work.points[5] = pcpyld_asm(zero, vu0_xy_const(0, 0x40A00000));
    i = 0;
    work.points[6] = pcpyld_asm(zero, vu0_xy_const(0xC08A9062, 0x40F00000));
    point = xform(&work, (vu0_q *)(vars + 0x7B0), boss_slot);
    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(point, *(vu0_q *)(vars + 0x7F0));
    turrets = (u8 **)(vars + 0x6B0);
    for (; i < 6; i++) {
        if (i != boss_slot && *(s32 *)(vars + 0x800) == work.order.a[i]) {
            s32 k = i - (boss_slot < i);
            vu0_q t;

            point = xform(&work, (vu0_q *)(vars + 0x7B0), i);
            t = vu0_add_xyz(point, *(vu0_q *)(vars + 0x7F0));
            {
                u8 *spawned = station_turret_spawn(moby, t, 0, i - 3, vars[0x289]);
                u8 **slot = turrets + k;

                *slot = spawned;
            }
            *(s32 *)(vars + 0x800) += 1;
        }
    }
}
