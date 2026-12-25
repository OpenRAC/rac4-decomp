/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                  const void *send, s32 sendSize,
                  void *receive, s32 receiveSize,
                  void (*complete)(void *), void *argument);

extern void kprintf(char *, ...);
extern char D_001941B0[];
extern char D_001942E8[];
extern char D_00194218[];
extern s32 D_001AD3AC;
extern s32 D_001AD380;
extern s32 D_001AD200;

/* Request operation five and return the scalar reply. */
s32 func_01E9A738(void)
{
    s32 *reply = &D_001AD200;

    if (D_001AD3AC == 0) {
        kprintf(D_001941B0, D_001942E8);
        kprintf(D_00194218);
        return -1;
    }
    sce_sif_call_rpc(&D_001AD380, 5, 0, NULL, 0, reply, 4, NULL, NULL);
    return *reply;
}
