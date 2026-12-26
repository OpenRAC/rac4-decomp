/* cflags: -mcheck-zero-division */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
extern s32 timer_elapsed(Type1 *);

/* Returns the timer's elapsed time divided by 1000, probably in seconds. */
s32 timer_elapsed_seconds(void *timer) {
    return timer_elapsed((Type1 *)timer) / 1000;
}
