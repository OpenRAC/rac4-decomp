/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} BigNum;

typedef struct {
    u8 pad00[0x10C];
    s32 parameter;
} Operation;

typedef struct {
    u8 pad00[4];
    s32 (*decode)(u8 *output, u32 *outputLength, u8 *input, s32 inputLength, s32 keyLength, s32 mode);
} KeyMethods;

typedef struct {
    u8 pad00[4];
    BigNum modulus;
    u8 pad18[0x34];
    s32 parameter;
    u8 pad50[4];
    s32 **implementation;
    const KeyMethods *methods;
} PublicKey;

typedef struct {
    u8 pad00[8];
    PublicKey *key;
} KeyContext;

extern void bn_init(BigNum *);
extern s32 bn_num_bits(BigNum *);
extern void *bn_ctx_new(void);
extern BigNum *bn_bin2bn(const u8 *, s32, BigNum *);
extern s32 bn_mod_exp_dispatch(s32 **, void *, s32 *, s32 *, s32, s32);
extern s32 func_L00_005386D0(s32 *, u8 *);
extern void bn_ctx_free(void *);
extern void bn_free(BigNum *);

/* Public-key decrypt for modes 4 and 9: raises the input to the key's exponent and strips the
 * padding into output. Returns 2 for another mode, else the method's status. */
s32 func_L00_0051FDC0(KeyContext *context, s32 mode, u8 *output, u32 *outputLength, s32 outputCapacity, const u8 *input, s32 inputLength, s32 decodeMode)
{
    BigNum inputValue;
    BigNum outputValue;
    PublicKey *key;
    Operation *operation;
    s32 keyLength;
    s32 byteCount;
    s32 status;

    status = 1;
    operation = NULL;
    if (mode != 4 && mode != 9) {
        return 2;
    }
    bn_init(&inputValue);
    bn_init(&outputValue);
    key = context->key;
    keyLength = (bn_num_bits(&key->modulus) + 7) / 8;
    if ((u32)outputCapacity < (u32)keyLength) {
        status = 1;
        goto cleanup;
    }
    if ((u32)keyLength < (u32)inputLength) {
        status = 1;
        goto cleanup;
    }
    operation = bn_ctx_new();
    if (operation == NULL) {
        goto cleanup;
    }
    operation->parameter = key->parameter;
    if (bn_bin2bn(input, inputLength, &inputValue) == NULL) {
        goto cleanup;
    }
    status = bn_mod_exp_dispatch(key->implementation, &outputValue, (s32 *)&inputValue, NULL, 0, (s32)operation);
    if (status != 0) {
        goto cleanup;
    }
    byteCount = func_L00_005386D0((s32 *)&outputValue, output);
    if (keyLength < byteCount) {
        goto cleanup;
    }
    status = key->methods->decode(output, outputLength, output, byteCount, keyLength, decodeMode);
    if (status != 0) {
        goto cleanup;
    }
    status = 0;

cleanup:
    if (operation != NULL) {
        bn_ctx_free(operation);
    }
    bn_free(&outputValue);
    bn_free(&inputValue);
    return status;
}
