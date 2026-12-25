#include "common.h"
#include "names/pal/levels.h"

extern s32 rsa_method_private_encrypt(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 rsa_method_private_decrypt(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 rsa_method_public_encrypt(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 rsa_method_compare_signature(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_005202C0(void *, s32, s32, s32, s32, s32, s32, s32);

// Dispatches on the state in command to one of five handlers, passing all eight arguments
// on unchanged; any other state returns 2.
s32 func_L00_0051F9B0(void *ctx, s32 command, s32 out, s32 out_len, s32 capacity, s32 input, s32 input_len, s32 options)
{
    switch (command) {
    case 1:
    case 10:
        return rsa_method_private_encrypt(ctx, command, out, out_len, capacity, input, input_len, options);
    case 4:
        return func_L00_005202C0(ctx, command, out, out_len, capacity, input, input_len, options);
    case 2:
        return rsa_method_private_decrypt(ctx, command, out, out_len, capacity, input, input_len, options);
    case 3:
        return rsa_method_public_encrypt(ctx, command, out, out_len, capacity, input, input_len, options);
    case 9:
        return rsa_method_compare_signature(ctx, command, out, out_len, capacity, input, input_len, options);
    }
    return 2;
}
