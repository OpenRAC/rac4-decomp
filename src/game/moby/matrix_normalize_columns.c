/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Stores one lane of a vector, picked by its number. */
static __inline__ void store_lane(f32 *to, vu0_q v, s32 lane) {
    vu0_q saved[1];

    v = vu0_turn_to(v, lane * 4);
    saved[0] = v;
    vu0_store_x(to, v);
}

/* Gives each column of the 3x3 part of a matrix, whose rows are four floats long, the length 1; a column of zeros stays zero.
 * column is read before it is set, as on the disc: only its w is left. */
void matrix_normalize_columns(f32 *matrix) {
    s32 i;
    vu0_q column;

    for (i = 0; i < 3; i++, matrix++) {
        vu0_q low = vu0_load_pair(matrix[0], matrix[4]);
        vu0_q high = vu0_load_pair(matrix[8], 0);

        column = vu0_set_xyz(column, vu0_join(low, high));
        vu0_normalize(&column);
        store_lane(&matrix[0], column, 0);
        store_lane(&matrix[4], column, 1);
        store_lane(&matrix[8], column, 2);
    }
}
