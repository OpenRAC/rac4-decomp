#include "common.h"

typedef struct Msg {
    char _p0[0x14];
    u32 x14;
    u8 x18[0x80];
} Msg;

extern void func_005BDDC8(void *, void *, s32);
extern s32 func_L00_006FB220(u32, void *);
extern u8 *func_L00_006AC900(s32, s32);
extern void func_00160B08(void *, void *);

// Network message handler: copies a misaligned message to the stack, works out its length,
// and passes it on to the player's link when the player has one (the same test as
// func_L00_007034B8, with the flag kept the same way).
s32 func_L00_00706ED8(s32 arg0, s32 arg1, s32 id, Msg *msg) {
    Msg copy;
    s32 n;
    s32 len;
    u8 *obj;
    s64 ok;

    if ((u32)msg & 3) {
        func_005BDDC8(&copy, msg, 0x98);
        msg = &copy;
    }
    n = func_L00_006FB220(msg->x14 >> 28, msg->x18);
    len = (msg->x14 & 0x1000000) ? n + 0x29 : n + 0x18;
    obj = func_L00_006AC900(id, (msg->x14 >> 25) & 1);
    ok = 0;
    if (obj != NULL && *(s32 *)(obj + 0x25CC) != 0x9B && *(u8 **)(obj + 0x2F28) != NULL) {
        s32 b = *(u32 *)(*(u8 **)(obj + 0x2F28) + 4) != 0;
        ok = b;
    }
    if ((ok & 0xFF) != 0) {
        func_00160B08(*(void **)(obj + 0x2F28), msg);
    }
    return len;
}
