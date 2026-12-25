/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
typedef int u128 __attribute__((mode(TI)));

extern void func_00453608(void *, s32, s32);
extern u8 *func_0046B930(s32 arg0, s32 arg1);
extern void func_0047B9B8(void *, void *);
extern s32 func_L01_004332B8(u8 *arg0, u8 *arg1, s32 arg2);
extern void func_L01_00433478(u8 *, s32, s32, s32, u128 *, u8 *, u8 *);

u8 *func_L01_00433540(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) STACK_ARGS;

// Allocate an object of class 0x2018 with room for arg3 entries, fill its header and set up its two entries.
u8 *func_L01_00433540(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    u128 buf;
    u8 *obj;
    u8 *data;
    s32 size;

    size = (arg3 << 7) + 0x100;
    obj = func_0046B930(0x2018, size);
    if (obj != 0) {
        data = *(u8 **)(obj + 0xAC);
        func_0047B9B8(obj, 0);
        func_00453608(data, 0, size);
        *(s16 *)(data + 0) = arg2;
        data[4] = arg3;
        data[5] = 1;
        *(s32 *)(data + 0x1C) = arg8;
        data[6] = 1;
        if (arg4 != 0) {
            data[7] = 0;
            data[8] = 0;
            data[9] = 0;
            data[10] = 0;
            data[11] = 0;
        } else {
            data[7] = 1;
            data[10] = 2;
            data[11] = 6;
            data[8] = 0;
            data[9] = 0;
        }
        func_L01_004332B8(obj, data, arg5);
        func_L01_00433478(data + 0x40, arg6, arg0, 0, &buf, data + 0x20, data + 0x14);
        *(u128 *)(obj + 0x10) = buf;
        func_L01_00433478(data + 0x40, arg7, arg1, 1, &buf, data + 0x30, data + 0x18);
    }
    return obj;
}
