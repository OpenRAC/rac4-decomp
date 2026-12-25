/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "pal/menu_buffer_handle.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_00504E00. */
typedef struct {
    u8 pad00[8];
    s32 keyLength;
    s32 ivLength;
} PalDerivedBufferSizes;

typedef struct PalDigestConfig PalDigestConfig;
extern PalMenuBufferHandle *func_L00_0051AC40(void);
extern void func_L00_0051ACB8(PalMenuBufferHandle *);
extern s32 func_L00_00519990(PalMenuBufferHandle *, PalDigestConfig *);
extern void func_L00_00519A78(PalMenuBufferHandle *, const u8 *, u32);
extern void func_L00_00519AA8(PalMenuBufferHandle *, u8 *, u32 *);
extern void *libc_memset(void *, s32, u32);

/* Derives a key and IV from a password and optional 8-byte salt by repeatedly hashing them.
   Returns the key length, or 0 on failure. */
s32 EVP_BytesToKey(const PalDerivedBufferSizes *sizes, PalDigestConfig *config, const u8 *salt, const u8 *input, s32 length, u32 iterations, u8 *key, u8 *iv)
{
    PalMenuBufferHandle *handle;
    u8 digest[20];
    s32 ivRemaining, keyRemaining, block = 0;
    u32 digestLength = 0, i;

    keyRemaining = sizes->keyLength;
    ivRemaining = sizes->ivLength;
    if (input == NULL) {
        return keyRemaining;
    }
    handle = func_L00_0051AC40();
    if (handle == NULL) {
        return 0;
    }
    for (;;) {
        if (!func_L00_00519990(handle, config)) {
            func_L00_0051ACB8(handle);
            return 0;
        }
        if (++block != 1) {
            func_L00_00519A78(handle, digest, digestLength);
        }
        func_L00_00519A78(handle, input, length);
        if (salt != NULL) {
            func_L00_00519A78(handle, salt, 8);
        }
        func_L00_00519AA8(handle, digest, &digestLength);
        for (i = 1; i < iterations; i++) {
            func_L00_00519990(handle, config);
            func_L00_00519A78(handle, digest, digestLength);
            func_L00_00519AA8(handle, digest, &digestLength);
        }
        i = 0;
        if (keyRemaining != 0) {
            for (;;) {
                if (keyRemaining == 0) {
                    break;
                }
                if (i == digestLength) {
                    break;
                }
                if (key != NULL) {
                    *key++ = digest[i];
                }
                keyRemaining--;
                i++;
            }
        }
        if (ivRemaining != 0 && i != digestLength) {
            for (;;) {
                if (ivRemaining == 0) {
                    break;
                }
                if (i == digestLength) {
                    break;
                }
                if (iv != NULL) {
                    *iv++ = digest[i];
                }
                ivRemaining--;
                i++;
            }
        }
        if (keyRemaining == 0 && ivRemaining == 0) {
            break;
        }
    }
    func_L00_0051ACB8(handle);
    libc_memset(digest, 0, sizeof(digest));
    return sizes->keyLength;
}
