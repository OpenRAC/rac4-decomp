/* Not matching yet: BYTES 38/484 (tools/try_func.py func_01F0A870 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern void func_0011A5D0(u8 *, u8 *);
extern char *func_00122160(char *, char *);
extern s32 func_01EE38EC(s32);
extern s32 func_01EE3960(s32);
extern s32 func_01EE3A18(s32, const u8 *);
extern s32 func_01EE3A98(s32);
extern void *func_01EEDCD0(void *, const void *, s32);
extern s32 func_01EEE13C(void);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);
extern s32 func_01EF0550(s32, s32);
extern s32 func_01EF339C(s32, void *, void *);
extern void func_01F0C090(char *, s32);
extern char D_0019E5D8[];
extern u8 D_0019E630[];
extern u8 D_0019E638[];
extern u8 D_0019E640[];
extern u8 D_0019E648[];

typedef struct {
    s32 unk0;
    u8 buf0[0x101];
    s8 buf1[0x101];
    u8 pad[2];
    s32 unk208;
    s32 unk20C;
} S;

s32 func_01F0A870(S *arg0, s32 arg1) {
    u8 *temp_s4;
    s8 *temp_s0;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    s32 var_s3;
    void *sp0;
    s32 *temp_v0_2;
    s8 *temp_v0_3;
    s8 *var_s0_2;

    temp_s4 = (u8 *)arg0 + 4;
    temp_s0 = (s8 *)arg0 + 0x105;
    temp_v0 = func_01EE3960(arg1);
    sp0 = NULL;
    var_s3 = temp_v0;
    func_0011A518(temp_s4, 0, 0x101);
    func_0011A518((u8 *)temp_s0, 0, 0x101);
    func_01EEDCD0(temp_s0, (const void *)func_01EE3A18(arg1, D_0019E630), 0x101);
    var_s0 = 0;
    if (arg0->buf1[0] == 0) {
        func_01F0C090(D_0019E5D8, 0x105);
    }
    if (var_s3 != 0) {
        do {
            if (func_01EE3A98(var_s3) != 0) {
                var_s0 += 1;
                func_01EF339C(var_s3, D_0019E638, &sp0);
                if (sp0 == NULL) {
                    func_01F0C090(D_0019E5D8, 0x10F);
                }
                func_0011A5D0(temp_s4, (u8 *)sp0);
                func_0011A5D0(temp_s4, D_0019E640);
                sp0 = NULL;
            }
            var_s3 = func_01EE38EC(var_s3);
        } while (var_s3 != 0);
    }
    if (var_s0 == 0) {
        func_01F0C090(D_0019E5D8, 0x116);
    }
    arg0->unk20C = var_s0;
    if (arg0->unk208 != 0) {
        func_01EF0550(func_01EEE13C(), arg0->unk208);
    }
    var_s0_2 = (s8 *)arg0 + 4;
    arg0->unk208 = func_01EF04A4(func_01EEE13C(), arg0->unk20C * 4, 0, 0, (s32)D_0019E648);
    var_s1 = 0;
    if (arg0->unk20C > 0) {
        do {
            temp_v0_2 = (s32 *)((var_s1 * 4) + arg0->unk208);
            var_s1 += 1;
            *temp_v0_2 = (s32)var_s0_2;
            temp_v0_3 = (s8 *)func_00122160((char *)var_s0_2, (char *)D_0019E640);
            *temp_v0_3 = 0;
            var_s0_2 = temp_v0_3 + 1;
        } while (var_s1 < arg0->unk20C);
    }
    return 1;
}
