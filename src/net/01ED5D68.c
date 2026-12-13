/* cflags: @ee296 -Os -G0 */
#include "common.h"

#include "net_request.h"

extern void *func_0011A518(void *, s32, u32);
extern s32 func_01ED94A8(void);
extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s16 D_00169CD8;

/* Clears the service name and shuts down active request state. */
s32 func_01ED5D68(void)
{
    func_0011A518(D_00169CE0, 0, sizeof(D_00169CE0));
    if (D_00169CD0 == 1) {
        func_01ED94A8();
        D_00169CD4 = D_00169CD8 = D_00169CD0 = 0;
        return 0;
    }
    return -15;
}
