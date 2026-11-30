/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern void *func_L00_0051A068(void);
extern void *func_L00_00519EF0__pal(void);
extern void *func_L00_0051A2B0(void);
extern void *func_L00_0051A0D8(void);
extern void *func_L00_0051B978(void);
extern void *func_L00_0051B988__pal(void);
extern void *func_L00_0051B9B8(void);
extern void *func_L00_0051B968(void);
extern s32 func_L00_0051AD00(void *descriptor);
extern s32 func_L00_0051AD68(void *descriptor);
extern void func_L00_0051AEB8(const char *name, void *descriptor);
extern s32 func_L00_00519DE8(void);
extern s32 func_L00_00501208(s64 flags);
extern void func_L00_00519968(void);
extern s32 func_L00_005266C8(void);
extern const char D_L00_004AC980[];
extern u8 D_L00_004AC988[];
extern u8 D_L00_004AC998[];
extern const char D_L00_004AC9A8[];
extern u8 D_L00_004AC9B0[];

s32 func_L00_004FF5C8(void)
{
    func_L00_0051AD00(func_L00_0051A068());
    func_L00_0051AD00(func_L00_00519EF0__pal());
    func_L00_0051AD00(func_L00_0051A2B0());
    func_L00_0051AD00(func_L00_0051A0D8());
    func_L00_0051AD68(func_L00_0051B978());
    func_L00_0051AD68(func_L00_0051B988__pal());
    func_L00_0051AEB8(D_L00_004AC980, D_L00_004AC988);
    func_L00_0051AEB8(D_L00_004AC980, D_L00_004AC998);
    func_L00_0051AD68(func_L00_0051B9B8());
    func_L00_0051AEB8(D_L00_004AC9A8, D_L00_004AC9B0);
    func_L00_0051AD68(func_L00_0051B968());
    func_L00_00519DE8();
    func_L00_00501208(2);
    func_L00_00519968();
    func_L00_00501208(1);
    func_L00_005266C8();
    return 1;
}
