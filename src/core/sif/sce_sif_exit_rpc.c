/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 D_0016469C;
extern void sceSifExitCmd(void);

/* Shuts down SIF RPC: shuts down the command layer and clears the RPC initialized flag. */
void sceSifExitRpc(void) {
    sceSifExitCmd();
    D_0016469C = 0;
}
