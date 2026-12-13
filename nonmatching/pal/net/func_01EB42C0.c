/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 1/600 (1 words differ).
 * First differing word at +0x158.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EB42C0 nonmatching/pal/net/func_01EB42C0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 f08;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} PalNetTransform;

extern s32 func_01EA8F98(s32 *);
extern void func_01EAE360(s32 context, s32 key, s32 tag);
extern void func_01EAE460(s32 context, s32 data, s32 size);
extern s32 func_01EAE710(s32 key, s32 source, s32 destination, s32 size);
extern s32 func_01EB2EE0(s32 handle);
extern void func_01EB30C8(const void *source, s32 size, void *output, s32 out_size);
extern void func_01EB4A28(void *first, void *second);

u32 func_01EB42C0(PalNetTransform *primary, PalNetTransform *secondary, u8 *buffer, s32 size) {
    u32 checksum = 0;
    u32 result = 0;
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
            func_01EAE360(secondary->f14, secondary->f1C, result);
            func_01EAE460(secondary->f14, (s32)buffer, size);
        }
    } else if (func_01EB2EE0(primary->f2C) == 0 &&
               (primary->f14 != 0xFFFF || secondary == NULL || func_01EA8F98((s32 *)secondary->f10) != 0)) {
        result = (checksum & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            func_01EAE360(primary->f24, primary->f2C, result);
            func_01EAE460(primary->f24, (s32)buffer, size);
        }
    } else if (secondary != NULL && func_01EA8F98((s32 *)secondary->f10) == 0 &&
               (primary->f14 == 0xFFFF || func_01EB2EE0(secondary->f1C) != 0)) {
        result = (checksum & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            func_01EAE710(secondary->f10, (s32)buffer, (s32)buffer, size);
        }
    } else if (secondary->f08 != 0xFFFF && func_01EA8F98((s32 *)primary->f1C) == 0 &&
               primary->f14 != 0xFFFF && (primary->f10 == -1 || !(primary->f10 & 0x80000000))) {
        func_01EB4A28(first, second);
        if (func_01EA8F98((s32 *)first) == 0) {
            result = (checksum & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                func_01EAE710((s32)first, (s32)buffer, (s32)buffer, size);
            }
        }
    }
    return result;
}
