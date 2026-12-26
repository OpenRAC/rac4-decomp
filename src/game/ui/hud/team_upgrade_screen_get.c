#include "common.h"
#include "names/game.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void team_upgrade_screen_enter(void);
extern void team_upgrade_screen_close(void);
extern void team_upgrade_screen_update(void);

s32 D_002216CC = 0;
s32 D_002216D0 = 0;
s32 D_002216D4 = 0;
s32 D_002216D8 = 0;
extern u8 D_309368[];
extern u8 D_309380[];
extern u8 D_309398[];
extern u8 D_3093B0[];
extern WordTable4 D_0021F750;

// On first use register the four blocks D_309368, D_309380, D_309398 and
// D_3093B0 through `gui_screen_init` (with the callbacks `team_upgrade_screen_enter`,
// `team_upgrade_screen_close`, `team_upgrade_screen_update`), each guarded by its own flag, then return word
// index of the table D_0021F750.
s32 team_upgrade_screen_get(s32 index) {
    WordTable4 copy;
    if (D_002216CC == 0) {
        gui_screen_init(D_309368, (void *)team_upgrade_screen_enter, (void *)team_upgrade_screen_close,
                      (void *)team_upgrade_screen_update, 0, 0);
        D_002216CC = 1;
    }
    if (D_002216D0 == 0) {
        gui_screen_init(D_309380, (void *)team_upgrade_screen_enter, (void *)team_upgrade_screen_close,
                      (void *)team_upgrade_screen_update, 0, 0);
        D_002216D0 = 1;
    }
    if (D_002216D4 == 0) {
        gui_screen_init(D_309398, (void *)team_upgrade_screen_enter, (void *)team_upgrade_screen_close,
                      (void *)team_upgrade_screen_update, 0, 0);
        D_002216D4 = 1;
    }
    if (D_002216D8 == 0) {
        gui_screen_init(D_3093B0, (void *)team_upgrade_screen_enter, (void *)team_upgrade_screen_close,
                      (void *)team_upgrade_screen_update, 0, 0);
        D_002216D8 = 1;
    }
    copy = D_0021F750;
    return copy.f0[index];
}
