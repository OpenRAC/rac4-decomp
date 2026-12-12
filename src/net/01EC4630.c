/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 func_01EA6FD0(s32, s32, s32);
extern s32 func_01EA71C8(void *object, s32 *out);
extern void func_01EA76E8(void *arg0);
extern s32 *func_01EC5248(u32 i);
extern s32 func_01EC6F70(s32, s32, s32, s32);
extern s32 func_01EC72E0(s32);
extern s32 func_01EC7920(s32, void *, s32, s32);
extern s32 D_0016954C;

/* Runs the state step for a record: retries two pending entries, then calls its handler. */
void func_01EC4630(u32 arg0, s32 arg1)
{
    s8 loc;
    s32 sp4;
    s32 *temp_v0;
    s32 temp_t6;
    s32 temp_s1;
    s32 temp_s2;
    s32 *var_s0;
    u32 var_s1;

    temp_v0 = func_01EC5248(arg0);
    if (temp_v0 == NULL) {
        return;
    }
    temp_t6 = temp_v0[2];
    if (temp_t6 == 1) {
        return;
    }
    temp_s2 = temp_v0[0x27];
    if (temp_s2 != 0) {
        if (temp_t6 == 8) {
            sp4 = 0;
            temp_s1 = temp_s2 + 0x6C;
            func_01EA71C8((void *)temp_s1, &sp4);
            if (sp4 != 0) {
                func_01EC72E0(sp4);
                if (func_01EA6FD0(D_0016954C, temp_s1, sp4) == 0) {
                    func_01EC6F70(temp_s2, D_0016954C, sp4, 0x2710);
                    if (func_01EA71C8((void *)temp_s1, &sp4) == 0 && sp4 != 0) {
                        func_01EC72E0(sp4);
                        if (func_01EA6FD0(D_0016954C, temp_s1, sp4) == 0) {
                            func_01EC6F70(temp_s2, D_0016954C, sp4, 0x2710);
                        }
                    }
                }
            }
        }
        loc = arg1;
        temp_v0[2] = 9;
        func_01EC7920(temp_s2, &loc, 1, 0x20);
    }
    var_s1 = 0;
    temp_v0[2] = 0xA;
    var_s0 = &temp_v0[0x25];
    do {
        temp_s2 = *var_s0;
        var_s0++;
        if (temp_s2 != 0) {
            func_01EA76E8((void *)((s32 *)temp_s2)[7]);
        }
        var_s1 += 1;
    } while (var_s1 < 2U);
    temp_v0[2] = 1;
}
