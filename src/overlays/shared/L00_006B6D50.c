/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern s32 func_00515410(u8 *, vu0_q, s32 *, vu0_q *, s32 *, f32 *, s32 *, s32, s32, s32);
extern void func_L00_006B6B10(u8 *);

/* Look for a rail the player can get on and store its point when it is close to his feet. */
void func_L00_006B6D50(u8 *p) {
    vu0_q point;
    s32 w48;
    s32 w52;
    f32 f56;
    s32 w60;
    f32 h;
    s32 type;
    s32 state;

    *(s32 *)(p + 0x4AC) = 0;
    if (*(s16 *)(p + 0x3FE) != 0) {
        return;
    }
    type = *(s32 *)(p + 0x25D4);
    if (type != 2 && type != 0 && type != 1 && type != 6) {
        state = *(s32 *)(p + 0x25CC);
        if (state != 1 && !(((u32)(state - 0x28) < 2 || state == 0x3F) &&
                            (*(s32 *)(p + 0x4B0) != 0 || *(s32 *)(p + 0x504) != 0))) {
            if (type != 4) {
                return;
            }
            if (p[0x1D0E] == 0 && *(s16 *)(p + 0x400) == 0) {
                return;
            }
        }
    }
    if (func_00515410(p, *(vu0_q *)(p + 0xA0), &w48, &point, &w52, &f56, &w60, 0, 0, 0) != 0) {
        if (*(s32 *)(p + 0x25CC) == 0x28) {
            return;
        }
        if (*(s32 *)(p + 0x25CC) == 0x3F && *(s32 *)(p + 0x504) != 0 && w48 == *(s32 *)(p + 0x4A0)) {
            return;
        }
        h = vu0_lane_z(*(vu0_q *)(p + 0xA0)) - vec_z(point);
        if (-0.5f < h) {
            if (h < 0.57f || *(s16 *)(p + 0x400) != 0) {
                *(vu0_q *)(p + 0x440) = point;
                *(s32 *)(p + 0x4A0) = w48;
                *(s32 *)(p + 0x4A4) = w52;
                *(f32 *)(p + 0x4A8) = f56;
                *(s32 *)(p + 0x4C4) = w60;
                *(s32 *)(p + 0x4AC) = 1;
            }
        }
    }
    func_L00_006B6B10(p);
}
