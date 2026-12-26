/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

extern void crypto_set_ex_data(u8 *);

/* Passes the block at offset 0x2C of the object on to its handler. */
void x509_store_ctx_set_ex_data(u8 *object)
{
    crypto_set_ex_data(object + 0x2C);
}
