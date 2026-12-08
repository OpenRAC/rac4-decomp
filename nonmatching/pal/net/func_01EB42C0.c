/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 231/600 (81 words differ).
 *
 * The case dispatch, saved registers and fallback branches still differ. The high three tag bits select the transform and the low 29 bits carry its checksum.
 * The final fallback assumes a valid secondary record, as in the PAL body. Reconcile the scalar, address and callback types with the matching transform layout before landing.
 * 6/14 checked references match at their offsets. 8/8 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB42C0 nonmatching/pal/net/func_01EB42C0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[8];
    u16 f08;
    u8 pad0A[6];
    s32 f10;
    union { u16 key; s32 context; } f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} PalNetTransform;

extern s32 func_01EA8F98(void *);
extern void func_01EAE360(s32 context, s32 key, s32 tag);
extern void func_01EAE460(s32 context, s32 data, s32 size);
extern void func_01EAE4F0(s32 context, s32 data, s32 size);
extern s32 func_01EAE710(s32 key, s32 source, s32 destination, s32 size);
extern u32 func_01EAE798(s32 first, s32 second, u8 *source, u8 *destination, u32 size);
extern s32 func_01EB2EE0(s32 handle);
extern void func_01EB30C8(const void *source, s32 size, void *output, s32 out_size);
extern void func_01EB4990(u8 *data, u8 *key);
extern void func_01EB4A28(void *first, void *second);

/* Selects an available transform and returns its type and payload tag. */
u32 func_01EB42C0(PalNetTransform *primary, PalNetTransform *secondary,
                  u8 *buffer, s32 size)
{
    u32 checksum = 0;
    u32 result = 0;
    s32 cipher;
    u8 first[0x40];
    u8 second[0x40];

    if (size != 0 && buffer != NULL) {
        func_01EB30C8(buffer, size, &checksum, sizeof(checksum));
        checksum &= 0x1FFFFFFF;
    } else {
        size = 0;
    }
    if (primary == NULL) {
        return 0;
    }
    if (secondary != NULL && func_01EB2EE0(secondary->f1C) == 0) {
        result = (checksum & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            func_01EAE360(secondary->f14.context, secondary->f1C, result);
            cipher = secondary->f14.context;
            goto apply;
        }
        return result;
    }
    if (func_01EB2EE0(primary->f2C) == 0 &&
        (primary->f14.key != 0xFFFF || secondary == NULL ||
         func_01EA8F98((void *)secondary->f10) != 0)) {
        result = (checksum & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            func_01EAE360(primary->f24, primary->f2C, result);
            cipher = primary->f24;
            goto apply;
        }
        return result;
    }
    if (secondary != NULL && func_01EA8F98((void *)secondary->f10) == 0 &&
        (primary->f14.key == 0xFFFF || func_01EB2EE0(secondary->f1C) != 0)) {
        result = (checksum & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            func_01EAE710(secondary->f10, (s32)buffer, (s32)buffer, size);
        }
        return result;
    }
    if (secondary->f08 != 0xFFFF &&
        func_01EA8F98((void *)primary->f1C) == 0 &&
        primary->f14.key != 0xFFFF &&
        (primary->f10 == -1 || primary->f10 >= 0)) {
        func_01EB4A28(first, second);
        if (func_01EA8F98(first) == 0) {
            result = (checksum & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                func_01EAE710((s32)first, (s32)buffer, (s32)buffer, size);
            }
        }
    }
    return result;
apply:
    func_01EAE460(cipher, (s32)buffer, size);
    return result;
}
