/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 func_0012D420();
int func_0012D420(void);
extern int func_0012D420();
extern s32 func_0012A718();
extern u8 D_001AEFC0[];
typedef struct {
    s32 command;
    s32 enabled;
} PadCallbackRequest;
extern s32 D_00167C20;
extern PadCallbackRequest D_001AF200;
extern void *D_001AF280;
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);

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
        while (func_0012A718(D_001AEFC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
        return previous;
    }
    /* Only the first registration needs to enable server notifications. */
    if (previous == 0) {
        request = &D_001AF200;
        request->command = 0x18;
        request->enabled = 1;
        while (func_0012A718(D_001AEFC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
    }
    restoreInterrupts = func_0012D420();
    D_001AF280 = CpuGp();
    D_00167C20 = callback;
    if (restoreInterrupts == 1) {
        func_0012D470();
    }
    return previous;
}
