/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void func_00126BE0(s32);
extern void func_00126BC0(s32);
extern int func_00126BB0();
extern s32 sce_sif_call_rpc();
extern int func_00152DB8();
extern s32 headset_sema[];
extern s32 D_0016F8D8[];
extern void (*D_0016F8EC[])(s32);
extern s32 D_1B9300[];
extern s32 D_1B9340[];

/* Shuts the headset library down: finishes any pending transfer, tells the server (request
   0x16), and deletes the semaphore. Always returns 0. */
s32 func_001524D8(void) {
    s32 sema;
    s32 invalid_sema;

    sema = headset_sema[0];
    if (sema != -1) {
        func_00126BE0(sema);
        func_00152DB8(0, 0);
        if (D_0016F8D8[0] != 0) {
            if (D_0016F8EC[0] != 0) {
                D_0016F8EC[0](D_0016F8D8[0]);
            }
            D_0016F8D8[0] = 0;
        }
        sce_sif_call_rpc(D_1B9300, 0x16, 0, D_1B9340, 0x20, D_1B9340, 0, 0, 0);
        D_1B9300[9] = 0;
        func_00126BC0(headset_sema[0]);
        func_00126BB0(headset_sema[0]);
        invalid_sema = -1;
        headset_sema[0] = invalid_sema;
    }
    return 0;
}
