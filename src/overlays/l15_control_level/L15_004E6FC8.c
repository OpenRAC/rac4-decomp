/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
typedef struct {
    Moby *f0;
    char _p4[0xEC];
    Moby *fF0;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q pos;
    u8 state;
    char _p21[0x8B];
    Vars *fAC;
};

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00453BA0(f32);
extern f32 func_00453B10(f32, f32);
extern u8 *D_00222694;
extern s32 D_002226E0;
extern s16 *D_00288B20[];

/* Find the widest gap in the list of mobys around the moby's circling centre, giving the heading of its
   middle to direction and its width to width. */
void func_L15_004E6FC8(Moby *moby, s32 index, f32 *direction, f32 *width)
{
    s16 *p;
    Vars *vars = moby->fAC;
    vu0_q ev = moby->pos;
    vu0_q cv = vars->fF0->pos;
    f32 heading = func_004539F0(vec_x(ev) - vec_x(cv), vec_y(ev) - vec_y(cv));
    f32 lowest = 6.282185078f;
    f32 highest = 0.0f;

    p = D_00288B20[index];
    if ((index & 0xFF) == 0xFF) goto done;
    if (D_002226E0 < index) goto done;
    if (p == NULL) goto done;
    do {
        Moby *ent = (Moby *)((u32)D_00222694 + ((((u16)*p) & 0x7FFFU) << 8));
        if (ent == NULL) {
            break;
        }
        if (ent->state != 7 && ent != moby) {
            vu0_q at = ent->pos;
            vu0_q from = vars->fF0->pos;
            f32 delta = func_00453B58(func_004539F0(vec_x(at) - vec_x(from), vec_y(at) - vec_y(from)), heading);
            if (delta < 0.0f) {
                delta += 6.282185078f;
            }
            if (delta < lowest) {
                lowest = delta;
            }
            if (highest < delta) {
                highest = delta;
            }
        }
        ++p;
        if ((index & 0xFF) == 0xFF) break;
        if (D_002226E0 < index) goto done;
        if (p == NULL) goto done;
    } while (p[-1] >= 0 || p == D_00288B20[index]);
done:
    if (highest < lowest) {
        *direction = func_00453B58(heading, 0.785398185f);
        *width = 1.57079637f;
    } else {
        *width = 6.282185078f - (highest - lowest);
        *direction = func_00453B10(heading, func_00453BA0(highest));
    }
}
