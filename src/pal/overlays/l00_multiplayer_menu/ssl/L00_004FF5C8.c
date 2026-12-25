/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern void *func_L00_0051A068(void);
extern void *func_L00_00519EF0__pal(void);
extern void *func_L00_0051A2B0(void);
extern void *func_L00_0051A0D8(void);
extern void *func_L00_0051B978(void);
extern void *func_L00_0051B988__pal(void);
extern void *func_L00_0051B9B8(void);
extern void *func_L00_0051B968(void);
extern s32 evp_add_cipher(void *descriptor);
extern s32 evp_add_digest(void *descriptor);
extern void evp_add_digest_alias(const char *name, void *descriptor);
extern s32 func_L00_00519DE8(void);
extern s32 ssl_enable_algorithms(s64 flags);
extern void dh_register_default_method(void);
extern s32 func_L00_005266C8(void);
extern const char D_L00_004AC980[];
extern u8 D_L00_004AC988[];
extern u8 D_L00_004AC998[];
extern const char D_L00_004AC9A8[];
extern u8 D_L00_004AC9B0[];

s32 func_L00_004FF5C8(void)
{
    evp_add_cipher(func_L00_0051A068());
    evp_add_cipher(func_L00_00519EF0__pal());
    evp_add_cipher(func_L00_0051A2B0());
    evp_add_cipher(func_L00_0051A0D8());
    evp_add_digest(func_L00_0051B978());
    evp_add_digest(func_L00_0051B988__pal());
    evp_add_digest_alias(D_L00_004AC980, D_L00_004AC988);
    evp_add_digest_alias(D_L00_004AC980, D_L00_004AC998);
    evp_add_digest(func_L00_0051B9B8());
    evp_add_digest_alias(D_L00_004AC9A8, D_L00_004AC9B0);
    evp_add_digest(func_L00_0051B968());
    func_L00_00519DE8();
    ssl_enable_algorithms(2);
    dh_register_default_method();
    ssl_enable_algorithms(1);
    func_L00_005266C8();
    return 1;
}
