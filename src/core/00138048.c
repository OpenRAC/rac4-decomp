/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_0012A718();
extern int func_00126BC0();
extern volatile s32 D_00165FEC; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile s32 D_00166020; /* volatile: the disc callbacks, from the SIF interrupt */
extern s32 D_001671C0[];
extern u8 D_00167B40[];
extern s32 func_00137558(s32);
extern s32 func_00126BC0(s32);
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* mp_sce_cd_break: Request cancellation of the drive operation with special command 0x16.
 * Return the drive reply or zero on failure. */
s32 func_00138048(void) {
    s32 *reply;
    s32 result;

    if (func_00137558(0x1E) == 0)
        return 0;
    reply = D_001671C0;
    D_00166020 = 8;
    if (func_0012A718(D_00167B40, 0x16, 0, 0, 0, reply, 4, 0, 0) < 0) {
        func_00126BC0(D_00165FEC);
        D_00166020 = 0;
        return 0;
    }
    D_00166020 = 0;
    result = *(s32 *)((u32)reply | 0x20000000);
    func_00126BC0(D_00165FEC);
    return result;
}
