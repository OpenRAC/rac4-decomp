/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
typedef vu0_q Matrix[4];
extern Matrix D_L00_0032C300[];
Matrix *D_00220030 = D_L00_0032C300;
/* Sets the four matrices at D_00220030 to identity. */
void func_L00_00673AE8(void)
{
    vu0_q tmp[1];
    int i;
    i = 0;
    do {
        int offset = i++ * sizeof(Matrix);
        vu0_q *m = (vu0_q *)(offset + (u32)D_00220030);
        vu0_q z, y, x;
        vu0_store_axis(&m[3]);
        z = vu0_rotate_lanes(m[3]);
        y = vu0_rotate_lanes(z);
        x = vu0_rotate_lanes(y);
        m[2] = z;
        m[1] = y;
        m[0] = x;
    } while (i < 4);
}
