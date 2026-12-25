/* cflags: @ee29 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_cipher_methods_need_load;
extern s32 ssl_cipher_methods[], ssl_digest_methods[];
extern char D_004ACD10[], D_004ACD18[], D_004ACC88[], D_004ACD28[], D_004ACD30[], D_004ACC60[], D_004ACC58[];
extern s32 evp_get_cipher_by_name(char *);
extern s32 func_L00_0051A970(char *);
/* Initializes two tables from named entries. */
void func_L00_00506128(void)
{
    ssl_cipher_methods_need_load=0;
    ssl_cipher_methods[0]=evp_get_cipher_by_name(D_004ACD10);
    ssl_cipher_methods[1]=evp_get_cipher_by_name(D_004ACD18);
    ssl_cipher_methods[2]=evp_get_cipher_by_name(D_004ACC88);
    ssl_cipher_methods[3]=evp_get_cipher_by_name(D_004ACD28);
    ssl_cipher_methods[4]=evp_get_cipher_by_name(D_004ACD30);
    ssl_digest_methods[0]=func_L00_0051A970(D_004ACC60);
    ssl_digest_methods[1]=func_L00_0051A970(D_004ACC58);
}
