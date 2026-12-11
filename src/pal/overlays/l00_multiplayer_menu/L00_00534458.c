/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef s32 (*Transform)(u32 *, u32 *, u32 *, s32, const u32 *);
extern Transform D_L00_004A2FD0[8];
extern Transform D_L00_004A2FF0[8];
extern u32 func_L00_00546148(s32);

static inline s32 apply_transforms(s32 inverse, u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    s32 i = 0;
    s32 code = func_L00_00546148(operations);
    s32 count = (u32)code >> 28;

    for (; i < count; i++) {
        s32 slot = (code >> (i * 4)) & 15;
        if (inverse) {
            D_L00_004A2FD0[slot](start, end, base, limit, entries);
        } else {
            D_L00_004A2FF0[slot](start, end, base, limit, entries);
        }
    }
    return 0;
}

s32 func_L00_00533D30(u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    return apply_transforms(1, start, end, base, operations, limit, entries);
}

s32 func_L00_00534458(u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    return apply_transforms(0, start, end, base, operations, limit, entries);
}

extern s32 func_L00_00545C08(s32 offset, s32 count, s32 *offsets);

static inline u32 rotateLeft8(u32 value)
{
    return ((value << 8) & 0xFFFFFF00) | (value >> 24);
}

static inline u32 rotateRight8(u32 value)
{
    return (((s32)value >> 8) & 0x00FFFFFF) | ((value << 24) & 0xFF000000);
}

static inline u32 rotateLeft13(u32 value)
{
    return ((value << 13) & 0xFFFFE000) | (value >> 19);
}

static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
}

static inline u32 shuffleWord(u32 value)
{
    u32 middle = (value << 16) & 0x00FF0000;
    middle |= ((s32)value >> 8) & 0xFF;
    middle |= (value << 8) & 0xFF000000;
    middle |= ((s32)value >> 16) & 0xFF00;
    return middle;
}

static inline u32 restoreWord(u32 value)
{
    u32 middle = (value << 8) & 0xFF00;
    u32 outer;

    middle |= ((s32)value >> 8) & 0x00FF0000;
    outer = ((s32)value >> 16) & 0xFF;
    outer |= (value << 16) & 0xFF000000;
    return middle | outer;
}

typedef enum {
    XorFirst,
    XorSecond,
    RotateLeftThirteen,
    ShuffleAndRotate,
    RotateLeftByte,
    ShuffleBytes,
    RotateLeft13AndXor,
    RotateXorAndShuffle,
    RotateRightByte,
    RestoreBytes,
    XorAndRotateRight13,
    RestoreXorAndRotate,
    XorRotateAndRestore,
} WordTransform;

static inline s32 transformWords(u32 *cursor, u32 *end, u32 *base,
                                 s32 count, const u32 *offsets, WordTransform transform)
{
    for (; (s32)cursor < (s32)end; ++cursor) {
        if (func_L00_00545C08((s32)cursor - (s32)base, count, (s32 *)offsets) > 0) {
            u32 value = *cursor;

            switch (transform) {
            case RestoreXorAndRotate:
                *cursor = rotateRight8(restoreWord(value) ^ 0xA95128C3);
                break;
            case XorRotateAndRestore:
                *cursor = restoreWord(rotateRight13(rotateRight8(value ^ 0x09F8ED17)));
                break;
            case XorFirst:
                *cursor = value ^ 0x09F8ED17;
                break;
            case XorSecond:
                *cursor = value ^ 0xA95128C3;
                break;
            case RotateLeftThirteen:
                *cursor = rotateLeft13(value);
                break;
            case ShuffleAndRotate:
                *cursor = rotateLeft8(rotateLeft13(shuffleWord(value))) ^ 0x09F8ED17;
                break;
            case RotateLeftByte:
                *cursor = rotateLeft8(value);
                break;
            case ShuffleBytes:
                *cursor = shuffleWord(value);
                break;
            case RotateLeft13AndXor:
                *cursor = (rotateLeft13(value) ^ 0x09F8ED17);
                break;
            case RotateXorAndShuffle:
                *cursor = shuffleWord(rotateLeft8(value) ^ 0xA95128C3);
                break;
            case RotateRightByte:
                *cursor = rotateRight8(value);
                break;
            case RestoreBytes:
                *cursor = restoreWord(value);
                break;
            case XorAndRotateRight13:
                *cursor = rotateRight13(value ^ 0x09F8ED17);
                break;
            }
        }
    }
    return 0;
}

s32 func_L00_00533E08(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, XorFirst);
}

s32 func_L00_00533EA8(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, XorSecond);
}

s32 func_L00_00533F48(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateLeftThirteen);
}

s32 func_L00_00533FF8(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateLeftByte);
}

s32 func_L00_005340A8(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, ShuffleBytes);
}

s32 func_L00_00534180(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateLeft13AndXor);
}

s32 func_L00_00534240(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateXorAndShuffle);
}

s32 func_L00_00534340(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, ShuffleAndRotate);
}

s32 func_L00_00534730(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateRightByte);
}

s32 func_L00_005347F0(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RestoreBytes);
}

s32 func_L00_005348C8(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, XorAndRotateRight13);
}

s32 func_L00_005349A0(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RestoreXorAndRotate);
}

s32 func_L00_00534AB0(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, XorRotateAndRestore);
}
