/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    void *x0;
    s32 x4;
} Type2;

extern s32 sce_sif_check_stat_rpc(Type2 *p);
extern s32 D_0016F964[];
extern Type2 D_001B9380;
extern s32 D_001B9538;

/* Polls request completion: mode 0 waits until it is done, otherwise checks once; on completion stores the result word in *out when out is given. */
s32 func_00152DB8__pal(s32 mode, s32 *out) {
    s32 r;

    if (D_0016F964[0] == -1) {
        return 0x8000000A;
    }
    if (mode == 0) {
        while (sce_sif_check_stat_rpc(&D_001B9380) != 0) {
        }
        if (out != 0) {
            *out = D_001B9538;
        }
        return 0;
    }
    r = sce_sif_check_stat_rpc(&D_001B9380);
    if (r == 0) {
        if (out != 0) {
            *out = D_001B9538;
        }
    }
    return r;
}
