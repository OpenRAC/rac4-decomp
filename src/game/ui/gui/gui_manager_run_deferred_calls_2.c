/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E6E50 (NTSC-U func_003E6D08, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

typedef struct { u8 pad[0x5C]; void (*calls[4])(void); s32 call_count; } Type1;
typedef struct { s32 f0; Type1 *data; } GuiManager;
/* Runs and clears the callbacks queued at +0x5C of the manager's data (up to 4) and resets their
   count. */
void gui_manager_run_deferred_calls_2(GuiManager *manager) {
    s32 i;
    for (i = 0; i < manager->data->call_count; i++) {
        if (manager->data->calls[i]) {
            manager->data->calls[i]();
            manager->data->calls[i] = 0;
        }
    }
    manager->data->call_count = 0;
}
