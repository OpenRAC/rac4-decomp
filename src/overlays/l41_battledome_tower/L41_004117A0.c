/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern u8 *D_0021DFF0;
extern void *func_L01_006B4FC0(void *, s32, s32, s32);
extern s32 func_L41_004114A8(void *);
extern s32 func_L41_00625378(void);
extern s32 func_00546A20(s32);
extern s32 func_001633D0(void);
extern void func_0053CAA8(void *, void *, s32);

static __inline__ s32 bit_of(s32 i)
{
    return 1 << i;
}

/* Sends the use event of a moby, delayed when the player is away from it, with the slot of the player that gets the item. */
void func_L41_004117A0(u8 *moby, u8 *player)
{
    s32 delay = 0;
    void *event;
    union {
        vu0_q distance;
        u8 slot[1];
    } u;

    if (player == 0) {
        delay = 250;
    } else {
                u.distance = vu0_sum_xyz(vu0_square(vu0_sub_xyz(*(vu0_q *)(player + 0xA0), *(vu0_q *)(moby + 0x10))), vu0_ones());
        if (!(vu0_read_x(u.distance) < 4.0f)) {
            delay = 250;
        }
    }
    event = func_L01_006B4FC0(moby, 0, 0, delay);
    if (func_L41_004114A8(moby) != 0) {
        s32 allowed = *(s32 *)(D_0021DFF0 + 0x3C);
        s32 k = 0;
        s32 n = func_L41_00625378();
        s32 j;
        s32 me;

        if (func_00546A20(2) != 0) {
            n--;
        }
        if (n >= 2) {
            k = func_001633D0() % n;
        }
        me = 2;
        for (j = 0; j < 20; j++) {
            if (j != me && (allowed & bit_of(j))) {
                if (k == 0) {
                    break;
                }
                k--;
            }
        }
        u.slot[0] = j;
        func_0053CAA8(event, u.slot, 1);
    }
}
