#include "common.h"
#include "names/game.h"

// Call the function pointer stored at offset 4 of the first argument, if it is not null.
void gui_screen_run_start(s32 *arg0) {
    void (*fp)(void) = *(void (**)(void))((s32 *)arg0 + 1);
    if (fp != 0) {
        fp();
    }
}
