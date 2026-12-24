/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

/* v by the four rows of m. */
static inline vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Scales a vector to a length on the ground plane, in the frame of the vehicle for its states 1 and 2. */
void func_00524CA0(u8 *obj, vu0_q *out, vu0_q *in, f32 length) {
    switch (obj[0x2659]) {
        case 0:
            *out = vu0_resize_xy(in, length);
            break;
        case 1:
        case 2:
            *out = turned(*in, (vu0_q *)(obj + 0x60));
            *out = vu0_resize_xy(out, length);
            *out = turned(*out, (vu0_q *)(obj + 0x20));
            break;
    }
}
