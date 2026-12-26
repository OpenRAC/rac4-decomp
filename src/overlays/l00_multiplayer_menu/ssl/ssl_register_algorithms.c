/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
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
extern s32 dsa_register_default_methods(void);
extern s32 dh_register_default_method(void);
extern s32 rsa_register_sign_methods(void);
extern s32 ssl_enable_algorithms(s32);
extern char ssl_md5_alias_name[];
extern char str_ssl2_md5[];
extern char str_ssl3_md5[];
extern char str_sha1[];
extern char str_ssl3_sha1[];

/* Initialize multiplayer menu components and associate their data. */
s32 ssl_register_algorithms(void) {
    evp_add_cipher(func_00519B68());
    evp_add_cipher(func_005199F0());
    evp_add_cipher(func_00519DB0());
    evp_add_cipher(func_00519BD8());
    evp_add_digest(func_0051B478());
    evp_add_digest(func_0051B488());
    evp_add_digest_alias((s32)ssl_md5_alias_name, (s32)str_ssl2_md5);
    evp_add_digest_alias((s32)ssl_md5_alias_name, (s32)str_ssl3_md5);
    evp_add_digest(func_0051B4B8());
    evp_add_digest_alias((s32)str_sha1, (s32)str_ssl3_sha1);
    evp_add_digest(func_0051B468());
    dsa_register_default_methods();
    ssl_enable_algorithms(2);
    dh_register_default_method();
    ssl_enable_algorithms(1);
    rsa_register_sign_methods();
    return 1;
}
