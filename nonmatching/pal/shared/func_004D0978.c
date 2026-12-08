/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 328 / disc 336.
 *
 * Stopped at 8 checks. p4.c is a best-sized valid candidate, SIZE 328/336 in main. It
 * preserves a guarded narrow/double-byte scan and trims without walking before the input
 * object. p2 and p7 also produce 328 bytes. p8's continue form shrinks the function to 300
 * bytes. p5 incorrectly bumps the first high-bit byte by two when the remaining truncation
 * span is only one byte and is rejected as a general implementation.
 *
 * The native symbol needs the __pal suffix because the US C name already owns a different
 * function. The direct main caller at 4D0460 passes capacity 48, a 0x34-byte destination
 * record and an input obtained from func_0045E850. It excludes the first resource-table
 * pointer using func_004D0560. That pointer comparison alone does not establish a nonempty
 * string or that the usable prefix contains a non-space byte. Retail can form input-1 and load
 * it when count is zero or the whole selected prefix consists of spaces. A source must
 * establish legal preceding-byte access or an input invariant before replicating that path.
 * The guarded variant changes the trim branch at 0xC8 and its loop ordering. The cap selection
 * and first-character scan are also scheduled differently at 0x34 through 0x98. The final four
 * stores are in retail order in p2.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_004D0978__pal nonmatching/pal/shared/func_004D0978.c --diff
 */
#include "core_string.h"

extern void func_00453E70(void *, s32);
extern char *func_0011AFC8(char *, const char *, u32);

/* Copies a bounded string, adding an ellipsis when it is truncated. */
void func_004D0978__pal(const u8 *input, char *output, u32 capacity)
{
    u32 count = 48;
    u32 length;
    s32 truncated = 0;
    s32 last;

    func_00453E70(output, capacity);
    length = func_0011AB04((const char *)input);
    if (count > capacity) {
        count = capacity;
    }
    if (length < count) {
        count = length;
    } else if (count >= 4) {
        u32 offset = 0;
        truncated = 1;
        count -= 4;
        while (offset < count) {
            if ((input[offset] & 0x80) != 0) {
                if (count - offset < 2) {
                    break;
                }
                offset += 2;
            } else {
                ++offset;
            }
        }
        count = offset;
    }
    while (count != 0 && input[count - 1] == ' ') {
        if (count > 1 && (input[count - 2] & 0x80) != 0) {
            break;
        }
        --count;
    }
    last = (s32)count - 1;
    func_0011AFC8(output, (const char *)input, last + 1);
    if (truncated) {
        output[last + 1] = '.';
        output[last + 2] = '.';
        output[last + 3] = '.';
        output[last + 4] = '\0';
    }
}
