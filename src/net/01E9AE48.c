/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s8 *func_0011A700(void *, s32);
extern s32 func_0011A8A0(void *, const u8 *);
extern s32 func_0011AB04(u8 *);
extern s32 func_0011AE00(char *, char *, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 D_001946B0[];
extern s32 D_00194780[];
extern s32 D_00194788[];
extern s32 D_00194790[];
extern s32 D_001947A0[];
extern s32 D_001947B0[];
extern s32 D_001947C0[];
extern s32 D_001947D0[];
extern s32 D_001947E0[];
extern s32 D_001947E8[];
extern s32 D_001947F8[];

/* Matches the request at arg0 against the table, and writes the reply code and its entry to arg1 and arg2. */
void func_01E9AE48(u8 *arg0, u8 *arg1, u8 *arg2)
{
    void *s2;
    s32 *p;
    s32 temp_v0;
    s32 v;
    u8 *s0;

    func_0011A518(arg2, 0, 0x1FC);
    if (func_0011AB04(arg0) != 0) {
        temp_v0 = (s32)func_0011A700(arg0, 0x20);
        s2 = (temp_v0 != 0) ? (void *)(temp_v0 + 1) : NULL;
        if (*(s32 *)(arg1 + 0x28) == 3) {
            func_0011AFC8((char *)(arg2 + 0x10C), (char *)arg0, 0x50);
            s0 = arg0 + 0x50;
            func_0011AFC8((char *)(arg2 + 0xC), (char *)s0, 0x20);
            func_0011AFC8((char *)(arg2 + 0x15C), (char *)s0, 0x20);
            func_0011AFC8((char *)(arg2 + 0x17C), (char *)(arg0 + 0x80), 0x80);
        } else if (*(s32 *)(arg1 + 0x28) == 4) {
            func_0011AFC8((char *)(arg2 + 0x8), (char *)(arg0 + 0x80), 0x80);
        }
        if (func_0011AE00((char *)arg0, (char *)D_00194780, 5) == 0) {
            if (func_0011A8A0(s2, (const u8 *)D_00194788) == 0) {
                *(s32 *)(arg1 + 0x2C) = -0x194;
            } else if (func_0011A8A0(s2, (const u8 *)D_00194790) == 0) {
                *(s32 *)(arg1 + 0x2C) = -0x191;
            } else if (func_0011A8A0(s2, (const u8 *)D_001947A0) == 0) {
                *(s32 *)(arg1 + 0x2C) = -0x191;
            } else if (func_0011A8A0(s2, (const u8 *)D_001947B0) == 0) {
                *(s32 *)(arg1 + 0x2C) = -0x191;
            } else if (func_0011A8A0(s2, (const u8 *)D_001947C0) == 0) {
                *(s32 *)(arg1 + 0x2C) = -0x192;
            } else {
                *(s32 *)(arg1 + 0x2C) = -0x1F3;
            }
            *(s32 *)arg2 = 0x12D;
        } else {
            if (func_0011A8A0(arg0, (const u8 *)D_001947D0) == 0) {
                *(s32 *)(arg1 + 0x2C) = -0x12E;
                return;
            }
            p = D_001946B0;
            if (p[0] != 0) {
                do {
                    if (func_0011A8A0(s2, (const u8 *)p[0]) == 0) {
                        if (func_0011AE00((char *)arg0, (char *)D_001947E0, 5) == 0) {
                            if (*(s32 *)(arg1 + 0x28) == 3) {
                                v = p[1];
                                *(s32 *)arg2 = v;
                            } else {
                                v = p[1];
                                *(s32 *)arg2 = v;
                            }
                            *(s32 *)(arg2 + 4) = v;
                        } else if (func_0011AE00((char *)arg0, (char *)D_001947E8, 0xA) == 0 || func_0011AE00((char *)arg0, (char *)D_001947F8, 7) == 0) {
                            *(s32 *)(arg1 + 0x2C) = p[2];
                        }
                        return;
                    }
                    p += 3;
                } while (p[0] != 0);
            }
        }
    }
}
