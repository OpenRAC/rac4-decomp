#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 net_malloc_handler[];
extern void libc_malloc(void);

/* Calls the multiplayer-menu handler stored in `net_malloc_handler`, falling back to `libc_malloc` when it is NULL. */
void net_malloc(void) {
    void (*handler)(void) = (void (*)(void))net_malloc_handler[0];

    if (handler != 0) {
        handler();
        return;
    }
    libc_malloc();
}
