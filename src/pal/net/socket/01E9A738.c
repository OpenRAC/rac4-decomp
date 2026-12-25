/* cflags: @ee296 -O2 -G0 */
#include "pal/rpc_request.h"
#include "names/pal/core.h"

extern void kprintf(char *, ...);
extern char D_001941B0[];
extern char D_00194368[];
extern char D_00194218[];
extern s32 D_001AD3AC;
extern s32 D_001AD380;
extern s32 D_001AD200;

/* Request operation five and return the scalar reply. */
s32 func_01E9A738__pal(void)
{
    s32 *reply = &D_001AD200;

    if (D_001AD3AC == 0) {
        kprintf(D_001941B0, D_00194368);
        kprintf(D_00194218);
        return -1;
    }
    sce_sif_call_rpc(&D_001AD380, 5, 0, NULL, 0, reply, 4, NULL, NULL);
    return *reply;
}
