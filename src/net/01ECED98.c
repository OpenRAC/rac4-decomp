/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

extern void func_01EA06A8(s32 *);

/* Looks up the record for the byte at arg3; for a type-2 record it runs the hook from its table and either flags the record active or resets it. */
s32 func_01ECED98(NetGroupIndexContext *arg0, s32 arg1, s32 arg2, u8 *arg3) {
    s32 sp0;
    Ent *s1;
    u8 **pd;
    void (**hooks)(s32, u8);
    void (*fp)(s32, u8);

    sp0 = 0x100;
    if (arg0 == NULL) {
        return -1;
    }
    s1 = func_01EC9A28(*arg3);
    if (s1 == NULL) {
        return 1;
    }
    if (s1->f0 == 2) {
        pd = &D_00167F38;
        hooks = *(void (***)(s32, u8))(*pd + 0x174);
        fp = hooks[s1->f03];
        if (fp != NULL) {
            fp(arg2, *arg3);
        }
        func_01EC9B08(&sp0, arg0);
        if (arg0->f404 == sp0 && s1->f05 != 0 && (*(s32 **)(*pd + 0x178))[s1->f03] != 0) {
            s1->f04 = 1;
        } else {
            s1->f0 = 1;
            if (s1->f02 != 0) {
                func_01EA06A8(&s1->f10);
                func_01EA6D00(&s1->queue);
                s1->f10 = 0;
                s1->f14 = 0;
            }
        }
    }
    return 1;
}
