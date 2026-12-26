/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void *evp_des_cbc(void);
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
extern s32 dsa_register_default_methods(void);
extern s32 ssl_enable_algorithms(s64 flags);
extern void dh_register_default_method(void);
extern s32 rsa_register_sign_methods(void);
extern const char ssl_md5_alias_name[];
extern u8 str_ssl2_md5[];
extern u8 str_ssl3_md5[];
extern const char str_sha1[];
extern u8 str_ssl3_sha1[];

s32 ssl_register_algorithms(void)
{
    evp_add_cipher(evp_des_cbc());
    evp_add_cipher(func_L00_00519EF0__pal());
    evp_add_cipher(func_L00_0051A2B0());
    evp_add_cipher(func_L00_0051A0D8());
    evp_add_digest(func_L00_0051B978());
    evp_add_digest(func_L00_0051B988__pal());
    evp_add_digest_alias(ssl_md5_alias_name, str_ssl2_md5);
    evp_add_digest_alias(ssl_md5_alias_name, str_ssl3_md5);
    evp_add_digest(func_L00_0051B9B8());
    evp_add_digest_alias(str_sha1, str_ssl3_sha1);
    evp_add_digest(func_L00_0051B968());
    dsa_register_default_methods();
    ssl_enable_algorithms(2);
    dh_register_default_method();
    ssl_enable_algorithms(1);
    rsa_register_sign_methods();
    return 1;
}
