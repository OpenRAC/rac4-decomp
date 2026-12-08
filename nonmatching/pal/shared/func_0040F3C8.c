/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 47/424 (16 words differ).
 *
 * Best near: p6.c, BYTES 47/424 (16 words differ) at main 0040F3C8. The routine trims leading
 * zero bytes in the top word, checks capacity and emits remaining bytes with most-significant
 * first ordering. The input must describe at least one valid, readable aligned word. The
 * caller operates on an initialized word-storage object. The near uses unsigned u64 shifts and
 * keeps the lower-word pointer within the backing array.
 *
 * The guarded trim loop with an explicit end test and a separate output-byte loop index
 * reproduced the middle part. The remaining discrepancies start at the initial
 * count-to-address sequence, where retail stores the byte count before loading the words
 * pointer. The short top-word prefix and final loop setup diverge, including slti versus slt
 * and an extra inserted nop before the lower-word loop. The contiguous extraction and write
 * sequence in that loop matches after its load. The explicit byte-count traversal and indexed
 * alternative regressed the result. Eight checks are exhausted.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_0040F3C8__pal nonmatching/pal/shared/func_0040F3C8.c --diff
 */
typedef struct {
    s32 reserved;
    s32 count;
    const u64 *words;
} WordStorage;

/* Export the nonzero suffix of the top word followed by the lower words. */
s32 func_0040F3C8__pal(const WordStorage *storage, u32 capacity, u32 *length, u8 *output)
{
    s32 count = storage->count;
    const u64 *word;
    u64 value;
    s32 byteIndex = 7;
    u8 byte;
    *length = (u32)count * 8;
    word = storage->words + count;
    value = *--word;
    byte = (value >> 56) & 0xFF;
    if (byte == 0) {
        do {
            --byteIndex;
            byte = (value >> (byteIndex * 8)) & 0xFF;
            --*length;
            if (byteIndex <= 0) {
                break;
            }
        } while (byte == 0);
        if (!byte) {
            if (*length != 1) {
                return 0x104;
            }
            if (capacity < *length) {
                return 0x105;
            }
            *output = 0;
            return 0;
        }
    }
    if (capacity < *length) {
        return 0x105;
    }
    *output++ = byte;
    {
        s32 outIndex = byteIndex - 1;
        while (outIndex >= 0) {
            *output++ = (value >> (outIndex * 8)) & 0xFF;
            --outIndex;
        }
    }
    if (count > 1) {
        byteIndex = count - 1;
        do {
        value = word[-1];
        --word;
        --byteIndex;
        *output++ = (value >> 56) & 0xFF;
        *output++ = (value >> 48) & 0xFF;
        *output++ = (value >> 40) & 0xFF;
        *output++ = (value >> 32) & 0xFF;
        *output++ = (value >> 24) & 0xFF;
        *output++ = (value >> 16) & 0xFF;
        *output++ = (value >> 8) & 0xFF;
        *output++ = value & 0xFF;
        } while (byteIndex != 0);
    }
    return 0;
}
