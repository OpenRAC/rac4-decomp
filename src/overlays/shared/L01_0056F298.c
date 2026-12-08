#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L00_005C8CF0(s32);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 func_L01_0056B640(void *, s32);
extern u8 *func_L01_0056C6C0(u128 arg0, void *arg1, void *arg2, u8 *arg3, u8 *arg4);

// Finds the first free slot in the table at arg1, runs the matching record, then calls its callback.
void func_L01_0056F298(u8 *arg0, u8 *arg1, u128 arg2, u128 *arg3, void *arg4, void *arg5) {
    u128 local;
    u128 *p = &local;
    s32 found;
    s32 i;
    u8 *rec;
    void *cb;
    s32 fn;
    s32 offset;

    *p = *arg3;
    found = -1;
    i = 0;
    do {
        if (func_L01_0056B640(arg1, i) == 0) {
            found = i;
        }
        i++;
        if (found != -1) {
            break;
        }
    } while (i < 8);
    if (found == -1) {
        return;
    }
    offset = found * 0x24 + 0x50;
    rec = func_L01_0056C6C0(arg2, p, arg1 + offset, arg1, arg0);
    if (rec == 0) {
        return;
    }
    if (rec[0x20] == 0xFE) {
        return;
    }
    if (rec[0x20] == 0xFD) {
        return;
    }
    *(s32 *)(arg1 + 0x178) |= 1 << found;
    cb = func_L00_005DEBD0(func_L00_005C8CF0(*(s16 *)(rec + 0xBC)), 0xD, 4);
    if (cb == 0) {
        return;
    }
    fn = *(s32 *)cb;
    if (fn == 0) {
        return;
    }
    ((void (*)(void *, void *, void *))fn)(rec, arg4, arg5);
}
