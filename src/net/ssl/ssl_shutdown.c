/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

void cert_free_all();
extern s32 D_0016A934[];
extern s32 D_0016A938[];
extern s32 D_0016A93C[];
extern s32 D_0016A940[];

/* Frees all certificates and forgets the allocation routines. Returns 0. */
s32 ssl_shutdown(void) {
    cert_free_all();
    D_0016A93C[0] = 0;
    D_0016A938[0] = 0;
    D_0016A934[0] = 0;
    D_0016A940[0] = 0;
    return 0;
}
