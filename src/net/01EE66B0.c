/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern void func_01EE38C4(void **p);
extern void func_01EE90EC(void *a0);
extern void func_01EE955C(s32, s32);
extern void *func_01EE98D8(void *arg0, s32 arg1);
extern void func_01EEFA5C(void);
extern void func_01EF0C1C(void *a0);
extern void func_01EF0C54(void *arg0);

/* Tears down the object's pending state and resets its sub-block. */
void func_01EE66B0(s32 arg0, s32 arg1) {
    void **temp_v0;
    s32 temp_v0_2;
    s32 temp_s0;

    if (arg1 == 0) {
        if (*(s32 *)(arg0 + 0x5B10) != 0) {
            temp_v0 = *(void ***)(arg0 + 0x5B20);
            if (temp_v0 != NULL) {
                (*(void (**)(void **))(*(s32 *)temp_v0 + 0x18))(temp_v0);
                *(s32 *)(arg0 + 0x5B20) = 0;
            }
            func_01EE955C(arg0, 0);
        }
    }
    if (func_01EE98D8((void *)arg0, 0) != 0) {
        func_01EE90EC((void *)arg0);
    }
    temp_v0_2 = *(s32 *)(arg0 + 0x3A34);
    if (temp_v0_2 != 0) {
        func_01EE38C4((void **)temp_v0_2);
        *(s32 *)(arg0 + 0x3A34) = 0;
    }
    temp_s0 = arg0 + 0x5AFC;
    *(s32 *)(arg0 + 0x5B18) = 0;
    *(s32 *)(arg0 + 0x5B1C) = 0;
    func_01EF0C54((void *)temp_s0);
    func_01EF0C1C((void *)temp_s0);
    *(s32 *)(arg0 + 0x5B0C) = 0;
    func_01EEFA5C();
}
