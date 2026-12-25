/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern u8 D_001AEFC0[];
extern s32 D_001AF200[];
extern s32 D_00167C18[];
extern s32 D_00167C24[];
extern s32 func_0013C2E8(s32 enabled);
extern void sif_remove_cmd_handler(s32 command);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

/* Shuts the pad library down: removes the callback, sends request 15 and unregisters the command
   handler. Returns 1 on success or if it was never initialized. */
s32 pad_end(void)
{
    s32 result;

    if (D_00167C18[0] == 0) {
        return 1;
    }
    func_0013C2E8(0);
    D_001AF200[0] = 15;
    if (sce_sif_call_rpc(D_001AEFC0, 1, 0, D_001AF200, 0x80,
                      D_001AF200, 0x80, 0, 0) < 0) {
        return 0;
    }
    sif_remove_cmd_handler((s32)0x80000019u);
    result = D_001AF200[3];
    if (result == 1) {
        D_00167C18[0] = 0;
    }
    D_00167C24[0] = 0;
    return result;
}
