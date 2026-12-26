#include "common.h"
#include "names/game.h"

// Call the function pointer stored at offset 8 of the argument, if it is not null.
void gui_screen_run_stop(void *arg0) {
    void (*fp)(void) = *(void (**)(void))((s32 *)arg0 + 2);

    if (fp != 0) {
        fp();
    }
}
