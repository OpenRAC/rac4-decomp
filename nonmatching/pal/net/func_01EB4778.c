/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 134/532 (53 words differ).
 *
 * The case branches and saved-register order differ. The 0xE0000000 path retries the checksum, and the two 0x40-byte callback output areas must be valid.
 * The caller supplies the fifth argument in t0. Share the transform layout with 01EB42C0 when the address and handle types are established.
 * 9/11 checked references match at their offsets. 2/2 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB4778 nonmatching/pal/net/func_01EB4778.c --diff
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

/* Applies the indicated transform and rechecks the payload tag. */
s32 func_01EB4778(PalNetTransform *primary, PalNetTransform *secondary,
                  u32 tag, u8 *buffer, s32 size)
{
    s32 result = 0;
    u32 checksum = 0;
    u32 type;
    u8 workspace[0x100];
    u8 *first = workspace;
    u8 *second = workspace + 0x40;

    if (primary == NULL) {
        return -1;
    }
    switch (tag & 0xE0000000) {
    case 0xE0000000:
        func_01EAE798(primary->f1C, primary->f20, buffer, buffer, size);
        break;
    case 0x80000000:
        func_01EB4A28(first, second);
        func_01EAE798((s32)first, (s32)second, buffer, buffer, size);
        break;
    case 0x60000000:
        if (secondary != NULL && func_01EB2EE0(secondary->f1C) == 0) {
            func_01EAE360(secondary->f18, secondary->f1C, tag);
            func_01EAE4F0(secondary->f18, (s32)buffer, size);
        } else {
            result = -1;
        }
        break;
    case 0x20000000:
        if (func_01EB2EE0(primary->f2C) == 0) {
            func_01EAE360(primary->f28, primary->f2C, tag);
            func_01EAE4F0(primary->f28, (s32)buffer, size);
        } else {
            result = -1;
        }
        break;
    case 0:
        break;
    case 0x40000000:
    default:
        result = -1;
        break;
    }
    if (size != 0 && result == 0) {
        func_01EB30C8(buffer, size, &checksum, sizeof(checksum));
        type = tag & 0xE0000000;
        checksum = (checksum & 0x1FFFFFFF) | type;
        if (tag != checksum && type == 0xE0000000) {
            func_01EB4990(buffer, (u8 *)primary->f1C);
            func_01EB30C8(buffer, size, &checksum, sizeof(checksum));
            checksum = (checksum & 0x1FFFFFFF) | type;
        }
        if ((tag ^ checksum) != 0) {
            result = -2;
        }
    }
    return result;
}
