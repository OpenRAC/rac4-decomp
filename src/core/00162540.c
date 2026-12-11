#include "common.h"

typedef struct {
    s32 f0;
    u8 *f4;
    s32 f8;
    s32 fC;
} Type1;

typedef struct {
    u8 pad0[0x225];
    u8 f225;
    u8 pad226[0x3F];
    u8 f265;
} Type2;

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_00161638(s32 arg0, s32 arg1);
extern s32 func_00161970(void);
extern s32 func_00162CA0(void *request, s32 param_a, s32 param_b, s32 param_c);

extern Type2 D_00172160[];
extern s32 D_0021DF60;
extern s32 D_2120D8[];
extern u8 D_21B2B0[];

s32 D_0021E09C = 0;
void *D_0021E0A4 = 0;
s32 D_0021E0D4 = 0;

/* Fills an audio/voice buffer from func_00162CA0 or func_00161638 according to D_2120D8. */
void func_00162540(Type1 *arg0) {
    s16 sp0;
    s32 mode;
    u8 *dst;
    s32 count;
    s32 len;
    s32 v;
    s32 ret;

    if (arg0 == NULL || D_00172160[0].f265 == 0) {
        return;
    }
    arg0->fC = 0;
    mode = D_2120D8[0];
    arg0->f0 = mode;
    if (mode == 1) {
        dst = arg0->f4;
        count = (D_0021DF60 == 0x1E) + 1;
        len = D_0021E0D4;
        while (--count != -1 && len < 0x20) {
            sp0 = 0;
            v = func_00161970();
            if (v != 0) {
                ret = func_00162CA0(D_0021E0A4, v, (s32)(D_21B2B0 + D_0021E0D4), (s32)&sp0);
                D_0021E09C = sp0;
                if (sp0 != 0) {
                    D_0021E0D4 += ret;
                }
            }
            len = D_0021E0D4;
        }
        if (len < 0x20) {
            D_00172160[0].f225 = 1;
            return;
        }
        func_0011A370(dst, D_21B2B0, len);
        arg0->fC = D_0021E0D4;
        D_00172160[0].f225 = 1;
        D_0021E0D4 = 0;
    } else {
        arg0->fC = func_00161638((s32)arg0->f4, arg0->f8);
    }
}
