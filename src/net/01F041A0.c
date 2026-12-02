/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern s32 D_0019E050[];
extern s32 func_0011AB04(u8 *);
extern void *func_01EEDCD0(void *, const void *, s32);
extern s32 func_01EEE13C(void);
extern s32 func_01EF04A4(s32, s32, s32, s32, void *);
extern void func_01F0C090(char *, s32);

typedef struct {
    void *unk0;
    void *unk4;
} S;

void func_01F041A0(S *arg0, u8 *arg1, u8 *arg2) {
    s32 temp;

    if (arg0->unk0 != 0 || arg0->unk4 != 0) {
        func_01F0C090((char *)D_0019E050, 0x38);
    }
    temp = func_01EEE13C();
    arg0->unk0 = (void *)func_01EF04A4(temp, func_0011AB04(arg1) + 1, 0, 0x3A, D_0019E050);
    arg0->unk4 = (void *)func_01EF04A4(temp, func_0011AB04(arg2) + 1, 0, 0x3B, D_0019E050);
    if (arg1 == 0 || arg2 == 0) {
        func_01F0C090((char *)D_0019E050, 0x3E);
    }
    func_01EEDCD0(arg0->unk0, arg1, func_0011AB04(arg1) + 1);
    func_01EEDCD0(arg0->unk4, arg2, func_0011AB04(arg2) + 1);
}
