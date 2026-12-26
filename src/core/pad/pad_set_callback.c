/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 disable_interrupts();
int disable_interrupts(void);
extern int disable_interrupts();
extern s32 sce_sif_call_rpc();
extern u8 pad_rpc_client[];
typedef struct {
    s32 command;
    s32 enabled;
} PadCallbackRequest;
extern s32 pad_event_callback;
extern PadCallbackRequest pad_rpc_buffer;
extern void *pad_event_callback_gp;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* pad_set_callback: Set the controller event callback and save its global pointer. Zero
 * disables events. Return the previous callback address. */
s32 pad_set_callback(s32 callback) {
    s32 previous;
    s32 restoreInterrupts;
    PadCallbackRequest *request;

    previous = pad_event_callback;
    if (callback == 0) {
        request = &pad_rpc_buffer;
        request->command = 0x18;
        pad_event_callback = 0;
        request->enabled = 0;
        while (sce_sif_call_rpc(pad_rpc_client, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
        return previous;
    }
    /* Only the first registration needs to enable server notifications. */
    if (previous == 0) {
        request = &pad_rpc_buffer;
        request->command = 0x18;
        request->enabled = 1;
        while (sce_sif_call_rpc(pad_rpc_client, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
    }
    restoreInterrupts = disable_interrupts();
    pad_event_callback_gp = CpuGp();
    pad_event_callback = callback;
    if (restoreInterrupts == 1) {
        enable_interrupts();
    }
    return previous;
}
