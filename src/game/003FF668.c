/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct S_004F4FD8 { u8 pad[0x30]; s32 *a; struct S_004F4FD8 *b; } S_004F4FD8;
s32 func_003FD5F8(S_004F4FD8 *);
s32 func_003FD630(void *);
s32 func_00407A68(void *, void *, void *, void *, void *, void *);

/* Validates the crypto handle a0 (func_003FD5F8) and a4 (func_003FD630), then forwards all six arguments to func_00407A68. Returns the first error code, otherwise that function's result. */
s32 func_003FF668(void *handle, void *a1, void *a2, void *a3, void *a4, void *a5) {
    s32 err;

    err = func_003FD5F8(handle);
    if (err != 0) {
        return err;
    }
    err = func_003FD630(a4);
    if (err != 0) {
        return err;
    }
    return func_00407A68(handle, a1, a2, a3, a4, a5);
}
