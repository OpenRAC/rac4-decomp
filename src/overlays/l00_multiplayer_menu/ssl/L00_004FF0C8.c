/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C32C8 */

extern s32 func_00519B68(void);
extern s32 func_005199F0(void);
extern s32 func_00519DB0(void);
extern s32 func_00519BD8(void);
extern void *func_0051B478(void);
extern void *func_0051B488(void);
extern void *func_0051B4B8(void);
extern void *func_0051B468(void);
extern s32 evp_add_cipher(s32 value);
extern void evp_add_digest(void *);
extern void evp_add_digest_alias(s32 arg0, s32 arg1);
extern s32 func_L00_005198E8(void);
extern s32 dh_register_default_method(void);
extern s32 func_L00_005261C8(void);
extern s32 ssl_enable_algorithms(s32);
extern char D_004AC980[];
extern char D_004AC988[];
extern char D_004AC998[];
extern char D_004AC9A8[];
extern char D_004AC9B0[];

/* Initialize multiplayer menu components and associate their data. */
s32 func_L00_004FF0C8(void) {
    evp_add_cipher(func_00519B68());
    evp_add_cipher(func_005199F0());
    evp_add_cipher(func_00519DB0());
    evp_add_cipher(func_00519BD8());
    evp_add_digest(func_0051B478());
    evp_add_digest(func_0051B488());
    evp_add_digest_alias((s32)D_004AC980, (s32)D_004AC988);
    evp_add_digest_alias((s32)D_004AC980, (s32)D_004AC998);
    evp_add_digest(func_0051B4B8());
    evp_add_digest_alias((s32)D_004AC9A8, (s32)D_004AC9B0);
    evp_add_digest(func_0051B468());
    func_L00_005198E8();
    ssl_enable_algorithms(2);
    dh_register_default_method();
    ssl_enable_algorithms(1);
    func_L00_005261C8();
    return 1;
}
