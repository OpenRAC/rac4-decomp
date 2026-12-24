/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q *corners;
    s32 f4;
    s32 f8;
} Quad;

extern u8 D_00242140[];
extern s32 D_00222B98;
extern void func_0044AD28(void);
extern void func_L00_005B5040(void *);
extern void func_0044CE08(s32, vu0_q *, s32, s32, s32, s32);

/* Moves the four corners of a quad by a matrix and draws it. */
void func_L01_0054FF10(Quad *quad, vu0_q *m, s32 arg2) {
    vu0_q out[5];
    s32 i;

    if (D_00242140[0] == 0) {
        func_0044AD28();
    } else {
        if (D_00222B98 != 8) {
            func_0044AD28();
            func_L00_005B5040(D_00242140);
        }
    }
    {
        s32 wait = 4;
        while (--wait != -1) {
        }
    }
    for (i = 0; i < 4; i++) {
        out[i] = vu0_turn_point(quad->corners[i], m, m[3]);
    }
    func_0044CE08(4, out, quad->f4, quad->f8, arg2, 1);
}
