/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern s32 disable_interrupts();
int disable_interrupts(void);
extern int disable_interrupts();
extern s32 sce_sif_call_rpc();
extern u8 D_001AEFC0[];
typedef struct {
    s32 command;
    s32 enabled;
} PadCallbackRequest;
extern s32 D_00167C20;
extern PadCallbackRequest D_001AF200;
extern void *D_001AF280;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* pad_set_callback: Set the controller event callback and save its global pointer. Zero
 * disables events. Return the previous callback address. */
s32 func_0013C2E8(s32 callback) {
    s32 previous;
    s32 restoreInterrupts;
    PadCallbackRequest *request;

    previous = D_00167C20;
    if (callback == 0) {
        request = &D_001AF200;
        request->command = 0x18;
        D_00167C20 = 0;
        request->enabled = 0;
        while (sce_sif_call_rpc(D_001AEFC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
        return previous;
    }
    /* Only the first registration needs to enable server notifications. */
    if (previous == 0) {
        request = &D_001AF200;
        request->command = 0x18;
        request->enabled = 1;
        while (sce_sif_call_rpc(D_001AEFC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
    }
    restoreInterrupts = disable_interrupts();
    D_001AF280 = CpuGp();
    D_00167C20 = callback;
    if (restoreInterrupts == 1) {
        enable_interrupts();
    }
    return previous;
}
