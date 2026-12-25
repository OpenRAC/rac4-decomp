#include "common.h"
#include "names/levels.h"

extern void net_contexts_release_mp(void);

/* Calls `net_contexts_release_mp`. */
void func_L00_005662C8(void) {
    net_contexts_release_mp();
}
