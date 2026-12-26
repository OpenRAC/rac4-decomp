/* cflags: -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u16 id; char _p2[6]; } HudIdEntry;
extern HudIdEntry *hud_id_table;
/* Returns the index of an id in the table at `hud_id_table`. A missing id gives the index of the
   0xFFFF terminator, and -1 is returned from index 0x400 up. */
s32 hud_id_find_index(s32 id) {
    s32 i;
    for (i = 0; hud_id_table[i].id != 0xFFFF && hud_id_table[i].id != id; i++) {
    }
    if (i >= 0x400) {
        return -1;
    }
    return i;
}
