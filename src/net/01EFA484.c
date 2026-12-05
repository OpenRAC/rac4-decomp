/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern char D_0019D240[];
extern u8 D_0019D448[];
extern s32 func_0011A8A0(const char *, const char *);
extern void *func_01EE394C(void *);
extern void *func_01EE3A18(void *, const u8 *);
extern void **func_01EFF990(void);
extern void func_01F0C090(char *, s32);

void *func_01EFA484(void *arg0, void *arg1, void **arg2) {
    void **var_s1;
    void *cur;
    void *found;
    void *r;
    void *fn;
    s32 i;

    if (arg1 == 0) {
        func_01F0C090(D_0019D240, 0x3A8);
    }
    if (arg2 == 0) {
        func_01F0C090(D_0019D240, 0x3A9);
    }
    var_s1 = func_01EFF990();
    goto check;
advance:
    arg1 = func_01EE394C(arg1);
    if (arg1 == 0) {
        return arg1;
    }
check:
    fn = *(void **)((u8 *)*var_s1 + 0x18);
    if (((s32 (*)(void **, void *))fn)(var_s1, arg1) == 0) {
        goto advance;
    }
    found = func_01EE3A18(arg1, D_0019D448);
    if (found == 0) {
        func_01F0C090(D_0019D240, 0x3BB);
    }
    var_s1 = arg2;
    i = 0;
loop10:
    cur = var_s1[0];
    if (cur != 0) {
        fn = *(void **)((u8 *)cur + 0xB0);
        fn = *(void **)((u8 *)fn + 0x3C);
        r = (void *)((s32 (*)(void *))fn)(cur);
        if (r == 0) {
            func_01F0C090(D_0019D240, 0x3C2);
        }
        if (func_0011A8A0((const char *)r, (const char *)found) == 0) {
            return var_s1[0];
        }
        i++;
    } else {
        i++;
    }
    var_s1++;
    if (i >= 0x100) {
        return 0;
    }
    goto loop10;
}
