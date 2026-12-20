/* cflags: @divpad */
#include "common.h"

typedef struct {
    s32 state, timer, f08, f0C, f10;
    f32 alpha;
} State;

extern State D_00355DA0[];
extern s32 D_00355330[];
extern s32 func_004534D0(s32 *);
extern void func_004F50D0(f32);

s32 func_0054B150(s32 next) {
    State *p = D_00355DA0;
    s32 result = 0;

    switch (p->state) {
    case 0:
        if (func_004534D0(&p->timer)) {
            p->state = 1;
            p->timer = 90;
        } else {
            p->alpha = (f32)p->timer / 90.0f;
        }
        break;
    case 1:
        if (func_004534D0(&p->timer)) {
            p->state = 2;
            p->timer = 30;
        }
        p->alpha = 0.0f;
        break;
    case 2:
        result = func_004534D0(&p->timer) != 0 ? next : 0;
        p->alpha = 1.0f - (f32)D_00355330[0] / 30.0f;
        break;
    }
    func_004F50D0(0.0f);
    return result;
}
