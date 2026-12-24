/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xBC];
    s16 class_id;
} Moby;

extern Moby *D_0023F918[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void *func_0046D428(s32, s32, s32);
extern s32 func_00445488(void);

/* Says whether something solid lies behind the moving object; ground of some kinds close behind it counts as nothing. */
s32 func_L41_00417528(u8 *moby) {
    vu0_q dir, start, end, step;
    u8 *vars = *(u8 **)(moby + 0xAC);

    start = *(vu0_q *)(moby + 0x10);
    dir = *(vu0_q *)(vars + 0x30);
    vu0_normalize(&dir);
    start = vu0_add_xyz(start, dir);
    end = *(vu0_q *)(moby + 0x10);
    step = vu0_resize_at((vu0_q *)(vars + 0x30), -1.0f);
    end = vu0_add_xyz(end, step);
    if (func_00441088(&start, &end, 0x1002, moby, 0) ) {
        s32 kind = 0;

        if (D_0023F918[0] != 0) {
            kind = (s32)func_0046D428(D_0023F918[0]->class_id, 6, 0xD0);
        }
        if (kind == 0) {
            kind = func_00445488();
            switch (kind) {
            case 0:
            case 1:
            case 3:
            case 5:
            case 6:
            case 8:
            case 11:
            case 12:
            case 13:
                return 0;
            }
        }
    }
    end = *(vu0_q *)(moby + 0x10);
    step = vu0_resize_at((vu0_q *)(vars + 0x30), -30.0f);
    end = vu0_add_xyz(end, step);
    return func_00441088(&start, &end, 0x1002, moby, 0) != 0;
}
