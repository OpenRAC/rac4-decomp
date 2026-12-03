/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(void *, const u8 *);
extern s32 func_0011AB04(u8 *);
extern s32 func_0011AE00(char *, char *, s32);
extern s32 func_01EE394C(s32 *arg0);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF30EC(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01EFC598(void *arg0, s32 arg1, s32 arg2);
extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 D_0019D490[];
extern s32 D_0019D4A0[];
extern s32 D_0019D4B8[];
extern s32 D_0019D4C8[];
extern s32 D_0019D4D8[];
extern s32 D_0019D4E8[];
extern s32 D_0019D500[];
extern s32 D_0019D518[];
extern s32 D_0019D530[];
extern s32 D_0019D540[];
extern s32 D_0019D548[];
extern s32 D_0019D550[];
extern s32 D_0019D560[];
extern s32 D_0019D568[];
extern s32 D_0019D578[];
extern s32 D_0019D580[];
extern s32 D_0019D590[];
extern s32 D_0019D5A0[];
extern s32 D_0019D5A8[];
extern s32 D_0019D5B8[];
extern s32 D_0019D5D0[];
extern s32 D_0019D5E8[];

/* Loads the object's tables from the config globals and sets its state flags. */
void func_01EFB8A8(s32 *arg0, s32 arg1, s32 arg2) {
    u8 buf[16];
    s32 sp10 = (s32)buf;
    s32 *p;
    s32 temp_v0_2;
    s32 temp_v0_3;

    p = arg0 + 182;
    ((void (*)(void))((s32 *)arg0[44])[29])();
    func_01EF308C(arg0[0], (s32)D_0019D490, p);
    if (*p >= 0x201) {
        func_01F0C090((char *)D_0019D4A0, 0x5C);
    }
    if (*p <= 0) {
        func_01F0C090((char *)D_0019D4A0, 0x60);
        *p = 0;
    }
    func_01EF328C(arg0[0], (s32)D_0019D4B8, arg0 + 12);
    func_01EF328C(arg0[0], (s32)D_0019D4C8, arg0 + 11);
    func_01EF328C(arg0[0], (s32)D_0019D4D8, arg0 + 319);
    func_01EF328C(arg0[0], (s32)D_0019D4E8, arg0 + 320);
    func_01EF328C(arg0[0], (s32)D_0019D500, arg0 + 321);
    func_01EF328C(arg0[0], (s32)D_0019D518, arg0 + 322);
    func_01EF308C(arg0[0], (s32)D_0019D530, arg0 + 177);
    func_01EF339C(arg0[0], D_0019D540, arg0 + 40);
    p = (s32 *)func_01EE3A18((void *)arg0[0], (const u8 *)D_0019D548);
    if (p != 0) {
        func_01EFC598(arg0, (s32)p, func_0011AB04((u8 *)p));
    }
    p = D_0019D550;
    if (func_01EE3A18((void *)arg0[0], (const u8 *)p) != 0) {
        func_01EF339C(arg0[0], p, &sp10);
        if (func_0011AE00((char *)sp10, (char *)D_0019D560, 4) == 0) {
            arg0[5] = 1;
        }
    }
    temp_v0_2 = func_01EE3A18((void *)arg0[0], (const u8 *)D_0019D568);
    if (temp_v0_2 != 0) {
        if (func_0011A8A0((void *)temp_v0_2, (const u8 *)D_0019D578) == 0) {
            arg0[317] = 1;
        } else {
            arg0[317] = 0;
        }
    }
    p = (s32 *)func_01EE3A18((void *)arg1, (const u8 *)D_0019D580);
    temp_v0_3 = func_01EE3A18((void *)arg1, (const u8 *)D_0019D590);
    if (p != 0) {
        if (temp_v0_3 != 0) {
            func_01F0C090((char *)D_0019D4A0, 0x9E);
        }
        if (func_0011A8A0((void *)p, (const u8 *)D_0019D5A0) == 0) {
            arg0[174] = 1;
            arg0[4] = 1;
        } else {
            arg0[174] = 0;
        }
    } else if (temp_v0_3 != 0) {
        if (func_0011A8A0((void *)temp_v0_3, (const u8 *)D_0019D578) == 0) {
            arg0[174] = 1;
            arg0[4] = 1;
        } else {
            arg0[174] = 0;
        }
    }
    func_01EF30EC(arg0[0], (s32)D_0019D5A8, arg0 + 4);
    p = arg0 + 323;
    func_01EF30EC(arg0[0], (s32)D_0019D5B8, arg0 + 38);
    if (func_01EF30EC(arg0[0], (s32)D_0019D5D0, p) == 0) {
        *p = 0;
    }
    p = arg0 + 324;
    if (func_01EF30EC(arg0[0], (s32)D_0019D5E8, p) == 0) {
        *p = 0;
    }
    ((void (*)(void *, s32, s32))((s32 *)arg0[44])[30])(arg0, func_01EE394C((s32 *)arg0[0]), arg2);
}
