/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_record_validation.h"
#include "names/pal/levels.h"

extern s32 dnas_init_rc6_encrypt_mp(const void *, const void *, s32, Node **);
extern s32 dnas_init_rc6_decrypt_mp(const void *, const void *, s32, Node **);

s32 dnas_init_rc6_encrypt_key16_mp(const void *input, const void *parameters, Node **result)
{
    return dnas_init_rc6_encrypt_mp(input, parameters, 16, result);
}

s32 dnas_init_rc6_decrypt_key16_mp(const void *input, const void *parameters, Node **result)
{
    return dnas_init_rc6_decrypt_mp(input, parameters, 16, result);
}
