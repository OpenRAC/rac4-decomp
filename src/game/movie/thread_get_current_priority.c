#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern int get_thread_id(void);
extern void refer_thread_status(int, void *);

/* Calls `get_thread_id` and passes result to `refer_thread_status`, returns value written to buffer. */
int thread_get_current_priority(void) {
    int buf[12];
    int tmp = get_thread_id();
    refer_thread_status(tmp, buf);
    return buf[6];
}
