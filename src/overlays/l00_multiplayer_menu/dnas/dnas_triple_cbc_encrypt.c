/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/menu_transfer.h"
#include "names/levels.h"

extern s32 dnas_init_triple_cbc_encrypt(const void *, s32, s32, s32, Request **);
extern s32 func_L00_0050D260(Request *, void *, u32, u32);
extern s32 func_L00_0050D2C8(Request *);

/* Encrypts count units of the buffer with a three-key CBC request. Returns 0, or -1. */
s32 dnas_triple_cbc_encrypt(void *buffer, const void *key1, s32 key2, s32 key3, u32 position, s32 mode, u32 count)
{
    Request *request;

    if (dnas_init_triple_cbc_encrypt(key1, key2, key3, mode, &request) != 0 ||
        func_L00_0050D260(request, buffer, position, count) != 0) {
        return -1;
    }
    return func_L00_0050D2C8(request) == 0 ? 0 : -1;
}
