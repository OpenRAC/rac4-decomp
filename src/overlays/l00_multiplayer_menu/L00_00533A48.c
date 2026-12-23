/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef s32 (*Transform)(u32 *, u32 *, u32 *, s32, const u32 *);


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

s32 func_L00_00533A48(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateLeftThirteen);
}

s32 func_L00_00533AF8(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateLeftByte);
}

s32 func_L00_00533BA8(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, ShuffleBytes);
}

s32 func_L00_00533C80(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateLeft13AndXor);
}

s32 func_L00_00533D40(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateXorAndShuffle);
}

s32 func_L00_005342F0(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RestoreBytes);
}

s32 func_L00_005343C8(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, XorAndRotateRight13);
}

s32 func_L00_005344A0(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RestoreXorAndRotate);
}

s32 func_L00_005345B0(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, XorRotateAndRestore);
}
