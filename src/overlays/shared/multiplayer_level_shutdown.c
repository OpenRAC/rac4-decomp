#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x56C];
    s32 f56C;
    s32 f570;
    u8 pad01[0x5C0 - 0x574];
} Entry;

extern Entry main_pad[];
extern void net_set_player_join_callback(s32 arg);
extern void net_set_player_leave_callback(s32 arg);
extern void net_install_skip_handlers(void);

// Clear the two flag fields of every entry of the 8-entry table.
void multiplayer_level_shutdown(void) {
    Entry *p;
    s32 end;

    net_set_player_join_callback(0);
    net_set_player_leave_callback(0);
    net_install_skip_handlers();

    p = main_pad;
    end = (s32)p + 0x2E00;
    do {
        p->f56C = 0;
        p->f570 = 0;
        p++;
    } while ((s32)p < end);
}
