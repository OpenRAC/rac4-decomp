/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

s32 func_01ECC410(s32 *out, u32 id) {
    s32 v = 0;
    Ent *e;
    s32 r;
    if (out == 0) {
        return 0x17;
    }
    *out = 0;
    e = func_01EC9A28(id);
    if (e == 0) {
        return 0x17;
    }
    if (e->f0 != 2) {
        return 9;
    }
    if (e->f04 != 0) {
        return 9;
    }
    if (&e->queue == 0) {
        return 9;
    }
    if (func_01EA7248(&e->queue, &v) == 0) {
        *out = v;
        return 0;
    }
    return 9;
}
