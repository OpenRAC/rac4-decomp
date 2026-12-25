/* cflags: -mno-split-addresses */
#include "network_registry_cleanup.h"

s32 func_01EE992C(s32);

/* Runs func_01EE99A0 on the page and creates the pending list's document. */
void func_01EE9900(s32 page) {
    func_01EE99A0((NetworkRegistryContext *)(u32)page);
    func_01EE992C(page);
}
