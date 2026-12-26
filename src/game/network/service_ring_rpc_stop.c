#include "common.h"
#include "names/core.h"
#include "names/game.h"

void ring_rpc_shutdown();                                  /* extern */
extern s32 iop_module_release_ref(s32 *);

/* Releases an IOP module, calls `ring_rpc_shutdown` and returns 1. */
s32 service_ring_rpc_stop(s32 *module_id) {
    iop_module_release_ref(module_id);
    ring_rpc_shutdown();
    return 1;
}
