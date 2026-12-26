#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 net_malloc_handler[];
extern void *libc_malloc(s32);

/* Allocates with the multiplayer-menu handler stored in `net_malloc_handler`, or with `libc_malloc`
   when it is NULL. */
void *net_malloc(s32 size) {
    void *(*handler)(s32) = (void *(*)(s32))net_malloc_handler[0];

    if (handler == 0) {
        return libc_malloc(size);
    }
    return handler(size);
}
