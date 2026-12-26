#include "common.h"
#include "names/core.h"

void sleep_thread();                                  /* extern */
void voice_headset_update();                                  /* extern */

/* Headset thread: waits in `sleep_thread` and then services the headset, forever. */
void voice_headset_thread(void) {
loop_1:
    sleep_thread();
    voice_headset_update();
    goto loop_1;
}
