#include "common.h"
#include "names/levels.h"

extern void net_contexts_release_mp(void);

/* Calls `net_contexts_release_mp`. */
void net_contexts_release_forward(void) {
    net_contexts_release_mp();
}
