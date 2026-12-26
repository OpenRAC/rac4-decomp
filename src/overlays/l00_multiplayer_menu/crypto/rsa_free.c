/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void func_004FAD28(void *); /* extern */
s32 crypto_add_lock(void *, s32, s32, s32 *, s32); /* extern */
void crypto_method_ctx_free(s32); /* extern */
void crypto_attrs_free(s32); /* extern */
extern s32 str_rsa_pk_c[];
/* Drops a reference to an RSA object and on the last one frees its method context, attributes,
   data block and itself. */
void rsa_free(void *rsa) {
    s32 field;
    if (rsa == 0) return;
    field = crypto_add_lock((u8 *)rsa + 0x10, -1, 9, str_rsa_pk_c, 0xDB);
    if (field > 0) return;
    field = *(s32 *)((u8 *)rsa + 0xC);
    if (field != 0) crypto_method_ctx_free(field);
    field = *(s32 *)((u8 *)rsa + 4);
    if (field != 0) crypto_attrs_free(field);
    field = *(s32 *)((u8 *)rsa + 0x18);
    if (field != 0) func_004FAD28((void *)field);
    func_004FAD28(rsa);
}
