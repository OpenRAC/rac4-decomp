/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q sum;
    s32 ids[2];
    f32 weights[2];
    s32 count;
    u8 pad44[0xC];
} Chain;

typedef struct {
    Chain chains[5];
    u8 pad190[0x40];
    s32 count;
    u8 pad1D4[4];
    f32 rate;
    u8 pad1DC[4];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[3];
} Vars;

extern void spring_get_pull_l08(vu0_q *, void *, s32, f32, f32);

/* For each chain of the moby's three groups, adds up the points of its links and stores the sum. */
void rocket_chain_sum_forces_l08(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    vu0_q point;
    vu0_q sum;
    s32 i, j, k;

    for (j = 0; j < 3; j++) {
        for (i = 0; i < vars->groups[j].count; i++) {
            sum = 0;
            for (k = 0; k < vars->groups[j].chains[i].count; k++) {
                spring_get_pull_l08(&point, &vars->groups[j].chains[i], vars->groups[j].chains[i].ids[k],
                                  vars->groups[j].rate, vars->groups[j].chains[i].weights[k]);
                sum = vu0_add_xyz(sum, point);
            }
            *(vu0_q *)((u8 *)&vars->groups[j] + i * 0x50 + 0x20) = sum;
        }
    }
}
