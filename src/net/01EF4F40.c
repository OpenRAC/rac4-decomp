/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { u8 b[8]; } Type1;
extern s32 func_01EA7D98();
extern s32 func_01EA8C08(u8 *out, Type1 value);
extern s32 func_01EA8C68();
extern s32 func_01EEE070(s32 arg0);
extern void *func_01F07FE4(void);
extern s32 func_01F0808C(void *, u8 *, u8 *);
extern s32 func_01F0833C(void *, u8 *, u8 *);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019C8C0[];

/* Decode a record from arg1 into arg0's slot at 0x80 and report whether it was filled. */
void *func_01EF4F40(u8 *arg0, u8 *arg1, s32 arg2, s32 *arg3) {
    u8 buf[8];
    u8 out[0x20];
    Type1 copy;
    s32 r;

    *arg3 = 0;
    if (arg1 == 0 || arg2 == 0) {
        *(s32 *)arg0 = 3;
    }
    if (*(s32 *)arg0 != 0) {
        return 0;
    }
    if (func_01EEE070(*(s8 *)arg1) != 0) {
        if (func_01EA8C68(buf, arg1) != 0) {
            func_01F0C090(D_0019C8C0, 0x74);
        }
        *arg3 = 1;
    } else if (func_01F0833C(func_01F07FE4(), arg1, buf) != 0) {
        *arg3 = 1;
    } else {
        r = func_01EA7D98(arg1, buf);
        copy = *(Type1 *)buf;
        func_01EA8C08(out, copy);
        if (r != 0) {
            return 0;
        }
        func_01F0808C(func_01F07FE4(), arg1, buf);
        *arg3 = 1;
    }
    *(u64 *)(arg0 + 0x88) = *(u64 *)buf;
    return arg0 + 0x80;
}
