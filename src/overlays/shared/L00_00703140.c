#include "common.h"

extern void func_L00_005BCBF0(void *, void *, s32);
extern void func_00160AF8(void *, void *);
extern void *func_L00_006A90E0(void *, s32);
extern s32 func_L00_006F75F0(u32, void *);

/* Decode a 0x18-byte record (realigned if needed), derive its result and forward it to the slot's handler. */
s32 func_L00_00703140(s32 unused0, s32 unused1, void *arg2, u8 *arg3) {
    u8 buffer[0x98];
    u8 *data;
    s32 v;
    s32 result;
    void *p;
    void *ptr;
    struct { u8 b; } flag;

    data = arg3;
    if ((u32)arg3 & 3) {
        func_L00_005BCBF0(buffer, arg3, 0x98);
        data = buffer;
    }
    v = func_L00_006F75F0((u32)*(s32 *)(data + 0x14) >> 28, data + 0x18);
    result = v + 0x18;
    if (*(u32 *)(data + 0x14) & 0x1000000) {
        result = v + 0x29;
    }
    p = func_L00_006A90E0(arg2, (*(u32 *)(data + 0x14) >> 25) & 1);
    flag.b = 0;
    if (p != 0) {
        if (*(s32 *)((u8 *)p + 0x25CC) != 0x9B) {
            ptr = *(void **)((u8 *)p + 0x2F28);
            if (ptr != 0) {
                flag.b = *(s32 *)((u8 *)ptr + 4) != 0;
            }
        }
    }
    if (flag.b != 0) {
        func_00160AF8(*(void **)((u8 *)p + 0x2F28), data);
    }
    return result;
}
