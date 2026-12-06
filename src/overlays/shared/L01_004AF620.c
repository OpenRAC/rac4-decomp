/* cflags: -mno-split-addresses */
#include "common.h"

extern u8 *func_006658C0(s32);
extern s32 func_L00_006CB868(void *, s32);
extern void func_L00_006FF698(s32, s32, s32);
extern s32 func_L00_006FF700(s32, s32);
extern void func_L01_004AF530();
extern s32 D_0021E824;
extern s32 D_0021E828;

typedef struct {
    u8 pad0[0x88];
    s32 f88[2];
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

// Store arg2 in slot arg1 of the linked record and update helper state.
void func_L01_004AF620(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Type2 *linked;
    u8 *q;
    s32 s3;
    s32 alt;
    s32 s0;
    s32 v;

    if (arg0 == 0) {
        return;
    }
    linked = arg0->fAC;
    q = func_006658C0(arg1);
    alt = (arg1 ^ 1) & 1;
    s3 = *(s32 *)(q + 0x26E4);
    if (arg3 == -1) {
        arg3 = func_L00_006FF700(s3, arg2);
    }
    if (linked->f88[arg1] == arg2 || (D_0021E824 == 0 && D_0021E828 == 1 && linked->f88[alt] == arg2)) {
        s0 = func_L00_006FF700(s3, arg2);
        v = func_L00_006FF700(s3, arg2) + arg3;
        func_L00_006FF698(s3, arg2, s0 < v ? s0 : v);
    } else {
        if (linked->f88[arg1] != -1) {
            if (D_0021E824 == 0 && D_0021E828 == 1) {
                if (linked->f88[alt] != linked->f88[arg1]) {
                    func_L01_004AF530(arg0, arg1);
                }
            } else {
                func_L01_004AF530(arg0, arg1);
            }
        }
        func_L00_006FF698(s3, arg2, arg3);
        func_L00_006CB868(q, arg2);
        *(s32 *)(q + 0x3EC) = 0, linked->f88[arg1] = arg2;
    }
}
