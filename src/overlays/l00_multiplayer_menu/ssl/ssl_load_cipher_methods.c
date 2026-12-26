/* cflags: @ee29 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_cipher_methods_need_load;
extern s32 ssl_cipher_methods[], ssl_digest_methods[];
extern char str_des_cbc[], str_des_ede3_cbc[], str_cipher_rc4[], str_rc2_cbc[], str_idea_cbc[], str_digest_md5[], str_sha1_2[];
extern s32 evp_get_cipher_by_name(char *);
extern s32 obj_name_get_digest(char *);
/* Initializes two tables from named entries. */
void ssl_load_cipher_methods(void)
{
    ssl_cipher_methods_need_load=0;
    ssl_cipher_methods[0]=evp_get_cipher_by_name(str_des_cbc);
    ssl_cipher_methods[1]=evp_get_cipher_by_name(str_des_ede3_cbc);
    ssl_cipher_methods[2]=evp_get_cipher_by_name(str_cipher_rc4);
    ssl_cipher_methods[3]=evp_get_cipher_by_name(str_rc2_cbc);
    ssl_cipher_methods[4]=evp_get_cipher_by_name(str_idea_cbc);
    ssl_digest_methods[0]=obj_name_get_digest(str_digest_md5);
    ssl_digest_methods[1]=obj_name_get_digest(str_sha1_2);
}
