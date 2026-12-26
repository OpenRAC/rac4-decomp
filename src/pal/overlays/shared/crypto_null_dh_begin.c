/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004DB660.c, func_L39_004DBF58 through func_L39_004DC118. */
typedef struct {
    u8 pad00[0x1C];
    u8 *state;
} MenuBlockOperation;

typedef struct {
    u8 pad00[0x80];
    s32 f80;
} MenuBlockOperationState;

extern void func_L00_0051A4D0(u8 *, s32, s32 *, u8 *, s32);
extern s32 err_get_error_values(u8 *, s32, s32, s32);
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);

/* Runs the operation's cipher over the input, writes the output and its length, and returns 0. */
s32 crypto_encrypt_update(MenuBlockOperation *operation, u8 *input, s32 length, s32 output, s32 *written)
{
    func_L00_0051A4D0(operation->state, output, written, input, length);
    return 0;
}

s32 crypto_decrypt_begin(MenuBlockOperation *operation, const s32 *options, const s32 *input)
{
    s32 parameter = 0;

    if (options != NULL) {
        parameter = options[1];
        if (parameter != 0 && options[0] != ((MenuBlockOperationState *)operation->state)->f80) {
            return 0x2727;
        }
    }
    if (err_get_error_values(operation->state, 0, parameter, input[1]) != 0) {
        return 0;
    }
    return 0x2711;
}

s32 crypto_decrypt_update(MenuBlockOperation *operation, u8 *input, s32 length, s32 output, s32 *written)
{
    func_L00_0051A4D0(operation->state, output, written, input, length);
    return 0;
}

s32 crypto_null_encrypt_begin(void)
{
    return 0;
}

/* Copies len bytes from src to dst unchanged and sets the output length. Returns 0, or 0x2711 if
   the copy fails. */
s32 crypto_null_encrypt_update(MenuBlockOperation *operation, const void *input, u32 length, void *output, u32 *written)
{
    if (libc_memcpy(output, input, length) != NULL) {
        *written = length;
        return 0;
    }
    return 0x2711;
}

s32 crypto_null_encrypt_final(void)
{
    return 0;
}

s32 crypto_null_decrypt_update(MenuBlockOperation *operation, const void *input, u32 length, void *output, u32 *written)
{
    if (libc_memcpy(output, input, length) != NULL) {
        *written = length;
        return 0;
    }
    return 0x2711;
}

s32 crypto_null_decrypt_final(void)
{
    return 0;
}

s32 func_L00_005183D0(MenuBlockOperation *operation, void *output, u32 *written)
{
    if (libc_memset(output, 0, 0x80) == NULL) {
        return 0x2711;
    }
    *written = 0x80;
    return 0;
}

s32 func_L00_00518418(MenuBlockOperation *operation, const void *input, const void *parameters, void *output, u32 *written)
{
    if (libc_memset(output, 0, 0x100) == NULL) {
        return 0x2711;
    }
    *written = 0x100;
    return 0;
}

s32 crypto_null_dh_begin(void)
{
    return 0;
}
