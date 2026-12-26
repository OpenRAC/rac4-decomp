/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern u128 height_map_origin;
extern u128 D_002223C0;
extern u128 D_002223D0;
extern u128 height_map_cell_size;
u128 *height_map = 0;

// Copy four consecutive 16-byte vectors from arg0 into four globals, then store the advanced pointer.
void height_map_header_set(u128 *arg0) {
    height_map_origin = *arg0++;
    D_002223C0 = *arg0++;
    D_002223D0 = *arg0++;
    height_map_cell_size = *arg0++;
    height_map = arg0;
}
