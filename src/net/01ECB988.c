/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

extern s32 func_01EA6EC0(NetTransferQueue *, u8 *, u32);
extern void *func_0011A370(void *, const void *, u32);
s32 func_01ECB988(u32 id, void *buf, s32 len) {
    s32 avail = 0;
    s32 r;
    Ent *e;
    NetGroupIndexContext *s;
    if (id >= ((NetTransferRecordTable *)D_00167F38)->f10C) {
        return 0x17;
    }
    if (buf == 0) {
        return 0x17;
    }
    if (len <= 0) {
        return 0x17;
    }
    r = func_01ECC410(&avail, id);
    if (r != 0) {
        return r;
    }
    if (avail < len) {
        return 0x1F;
    }
    e = func_01EC9A28(id);
    if (e == 0) {
        return 0x17;
    }
    s = D_001B7258.f138;
    if (s == 0) {
        return 8;
    }
    if (s->f404 != e->f0C) {
        return 9;
    }
    if (func_01EA6EC0(&e->queue, buf, len) != 0) {
        return 0x1F;
    }
    func_01EA70B0(&e->queue, 1);
    func_0011A370((void *)e->f10, (const void *)e->queue.f10, e->queue.f8);
    return 0;
}
