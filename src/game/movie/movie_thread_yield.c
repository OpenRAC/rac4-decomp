/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 rotate_thread_ready_queue(s32);
s32 thread_get_current_priority();

/* Calls `rotate_thread_ready_queue` with the result of `thread_get_current_priority`. */
void movie_thread_yield(void) {
    rotate_thread_ready_queue(thread_get_current_priority());
}
