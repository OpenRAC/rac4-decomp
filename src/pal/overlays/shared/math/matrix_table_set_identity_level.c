/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
typedef vu0_q Matrix[4];
extern Matrix D_L00_0032C300[];
Matrix *matrix_table_level = D_L00_0032C300;
/* Sets the four matrices at `matrix_table_level` to identity. */
void matrix_table_set_identity_level(void)
{
    vu0_q tmp[1];
    int i;
    i = 0;
    do {
        int offset = i++ * sizeof(Matrix);
        vu0_q *m = (vu0_q *)(offset + (u32)matrix_table_level);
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
