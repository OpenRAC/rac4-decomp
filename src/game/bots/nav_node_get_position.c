/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef int s128 __attribute__((mode(TI)));
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))

extern void *nav_graph;

/* Copy the indexed record's 16-byte field when the index is in range. */
void nav_node_get_position(s32 arg0, s128 *arg1) {
    s32 index = arg0 & 0xFFFF;
    if ((nav_graph != NULL) && (M2C_FIELD(nav_graph, s32 *, 0x3014) >= index)) {
        *arg1 = M2C_FIELD(((index << 5) + M2C_FIELD(nav_graph, s32 *, 0x3018)), s128 *, 0x10);
    }
}
