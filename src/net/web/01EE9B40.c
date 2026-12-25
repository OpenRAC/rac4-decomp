/* cflags: -mno-split-addresses */
#include "network_registry_cleanup.h"


/* Runs func_01EE99A0 and func_01EE9A70 on the page, probably clearing both element lists. */
void func_01EE9B40(s32 page) {
    func_01EE99A0((NetworkRegistryContext *)(u32)page);
    func_01EE9A70((NetworkRegistryContext *)(u32)page);
}
