/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc();
extern s32 obj_nid2obj(s32);

// Allocate an 8-byte record, store `obj_nid2obj`(0) in its first word and clear the second; report and return NULL on failure.
void *func_L00_005423D8(void) {
    s32 buf[12];
    s32 *temp_v0;

    temp_v0 = crypto_malloc(8);
    if (temp_v0 != 0) {
        temp_v0[0] = obj_nid2obj(0);
        temp_v0[1] = 0;
        return temp_v0;
    }
    buf[11] = 0x40;
    ERR_put_error(0xD, 0xCA, 0x21, 0, 0);
    return 0;
}
