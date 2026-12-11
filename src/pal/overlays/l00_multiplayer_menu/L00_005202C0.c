/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004E3FC0, func_L39_004E4160, func_L39_004E4218. */
#include "pal/l00_big_integer.h"

typedef struct {
    u8 pad00[0x10C];
    s32 parameter;
} PalModularOperation;

typedef struct {
    u8 pad00[4];
    s32 (*decode)(u8 *output, u32 *outputLength, u8 *input, s32 inputLength, s32 keyLength, s32 mode);
} PalKeyMethods;

typedef struct {
    u8 pad00[4];
    PalBigInteger modulus;
    u8 pad18[0x34];
    s32 parameter;
    u8 pad50[4];
    s32 **implementation;
    const PalKeyMethods *methods;
} PalPublicKey;

typedef struct {
    u8 pad00[8];
    PalPublicKey *key;
} PalPublicKeyContext;

extern void func_L00_00538680(PalBigInteger *);
extern s32 func_L00_00537F68(PalBigInteger *);
extern void *func_L00_005381D8(void);
extern PalBigInteger *func_L00_00538590(const u8 *, s32, PalBigInteger *);
extern s32 func_L00_00538C40(s32 **, void *, s32 *, s32 *, s32, s32);
extern s32 func_L00_005386D0(s32 *, u8 *);
extern void func_L00_00538258(void *);
extern void func_L00_00538038(PalBigInteger *);
extern void *func_0011A518(void *, s32, u32);

s32 func_L00_005202C0(PalPublicKeyContext *context, s32 mode, u8 *output, u32 *outputLength, s32 outputCapacity, const u8 *input, s32 inputLength, s32 decodeMode)
{
    PalBigInteger inputValue;
    PalBigInteger outputValue;
    PalPublicKey *key;
    PalModularOperation *operation;
    s32 keyLength;
    s32 byteCount;
    s32 status;

    status = 1;
    operation = NULL;
    if (mode != 4 && mode != 9) {
        return 2;
    }
    func_L00_00538680(&inputValue);
    func_L00_00538680(&outputValue);
    key = context->key;
    keyLength = (func_L00_00537F68(&key->modulus) + 7) / 8;
    if ((u32)outputCapacity < (u32)keyLength) {
        status = 1;
        goto cleanup;
    }
    if ((u32)keyLength < (u32)inputLength) {
        status = 1;
        goto cleanup;
    }
    operation = func_L00_005381D8();
    if (operation == NULL) {
        goto cleanup;
    }
    operation->parameter = key->parameter;
    if (func_L00_00538590(input, inputLength, &inputValue) == NULL) {
        goto cleanup;
    }
    status = func_L00_00538C40(key->implementation, &outputValue, (s32 *)&inputValue, NULL, 0, (s32)operation);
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
        func_L00_00538258(operation);
    }
    func_L00_00538038(&outputValue);
    func_L00_00538038(&inputValue);
    return status;
}

s32 func_L00_00520460(void *context, u8 *output, s32 capacity, const u8 *input, s32 inputLength)
{
    s32 i;
    s32 paddingLength;
    u8 *payload;

    if (capacity < inputLength + 11) {
        return 1;
    }
    payload = output + capacity - inputLength;
    for (i = inputLength - 1; i >= 0; i--) {
        payload[i] = input[i];
    }
    payload = output;
    paddingLength = capacity - 3 - inputLength;
    *payload++ = 0;
    *payload++ = 1;
    func_0011A518(payload, 0xFF, paddingLength);
    payload[paddingLength] = 0;
    return 0;
}

s32 func_L00_00520518(u8 *output, u32 *outputLength, const u8 *input, s32 inputLength, s32 keyLength)
{
    s32 i;
    const u8 *cursor;
    const u8 *end;

    if (inputLength >= keyLength || inputLength < 10) {
        goto invalid;
    }
    cursor = input;
    end = input + inputLength;
    if (*cursor != 1) {
        goto invalid;
    }
    cursor++;
    for (i = 0; i < 8; i++) {
        if (*cursor++ != 0xFF) {
            goto invalid;
        }
    }
    while (cursor != end && *cursor == 0xFF) {
        cursor++;
    }
    if (cursor == end || *cursor++ != 0) {
        goto invalid;
    }
    *outputLength = end - cursor;
    while (cursor != end) {
        *output++ = *cursor++;
    }
    return 0;

invalid:
    return 2;
}
