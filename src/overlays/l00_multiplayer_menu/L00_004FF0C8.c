/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
/* C adapted from rac3-decomp func_L39_004C32C8 */

extern s32 func_00519B68(void);
extern s32 func_005199F0(void);
extern s32 func_00519DB0(void);
extern s32 func_00519BD8(void);
extern void *func_0051B478(void);
extern void *func_0051B488(void);
extern void *func_0051B4B8(void);
extern void *func_0051B468(void);
extern s32 func_L00_0051A800(s32 value);
extern void func_L00_0051A868(void *);
extern void func_L00_0051A9B8(s32 arg0, s32 arg1);
extern s32 func_L00_005198E8(void);
extern s32 func_L00_00519468(void);
extern s32 func_L00_005261C8(void);
extern s32 func_L00_00500D08(s32);
extern char D_004AC980[];
extern char D_004AC988[];
extern char D_004AC998[];
extern char D_004AC9A8[];
extern char D_004AC9B0[];

/* Initialize multiplayer menu components and associate their data. */
s32 func_L00_004FF0C8(void) {
    func_L00_0051A800(func_00519B68());
    func_L00_0051A800(func_005199F0());
    func_L00_0051A800(func_00519DB0());
    func_L00_0051A800(func_00519BD8());
    func_L00_0051A868(func_0051B478());
    func_L00_0051A868(func_0051B488());
    func_L00_0051A9B8((s32)D_004AC980, (s32)D_004AC988);
    func_L00_0051A9B8((s32)D_004AC980, (s32)D_004AC998);
    func_L00_0051A868(func_0051B4B8());
    func_L00_0051A9B8((s32)D_004AC9A8, (s32)D_004AC9B0);
    func_L00_0051A868(func_0051B468());
    func_L00_005198E8();
    func_L00_00500D08(2);
    func_L00_00519468();
    func_L00_00500D08(1);
    func_L00_005261C8();
    return 1;
}
