/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "net_transfer_record.h"

extern void *func_01EC8EA8(void *arg0, s32 arg1);
extern void func_01EC90E0(void *arg0, s32 arg1);
extern void *func_01EC98E8(u32 arg0);

s32 func_01ECD2D0(s32 arg0) {
    NetGroupIndexContext *s0;
    void *s1;
    void *v1;

    s0 = D_001B7258.f138;
    if (s0 == 0) {
        return 8;
    }
    s1 = func_01EC8EA8(s0, s0->f404);
    if (s1 == 0) {
        return 0x15;
    }
    v1 = func_01EC98E8(arg0);
    if (v1 == 0) {
        return 0x1E;
    }
    if (*(s32 *)((u32)v1 + 0xC) != s0->f404) {
        return 8;
    }
    *(s32 *)((u32)s1 + 0x4) = arg0;
    func_01EC90E0(s0, -1);
    return 0;
}
