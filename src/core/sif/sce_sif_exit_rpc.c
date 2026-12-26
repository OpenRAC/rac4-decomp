/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sif_rpc_initialized;
extern void sceSifExitCmd(void);

/* Shuts down SIF RPC: shuts down the command layer and clears the RPC initialized flag. */
void sceSifExitRpc(void) {
    sceSifExitCmd();
    sif_rpc_initialized = 0;
}
