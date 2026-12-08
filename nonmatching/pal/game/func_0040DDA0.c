/* PAL SCES_532.85 near miss.
 * Stock checker verdict is BYTES 96/120 (27 words differ).
 *
 * Main, frontbin, and level 00 contain this routine. There are no symbol
 * relocations. Command flags and kind arithmetic use 32-bit unsigned words so
 * the range comparison has defined wraparound. The loop assumes a readable
 * command stream that reaches a matching flag or the end of the current block.
 * Retail keeps the depth and command kind in different registers and places
 * the next-command loads in branch delay slots that the candidate does not
 * reproduce.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_0040DDA0 \
 *   nonmatching/pal/game/func_0040DDA0.c --diff
 */
#include "common.h"

typedef struct {
    u32 flags;
    u8 pad04[0x10];
} Command;

/* Find the flagged command before reaching the end of the current block. */
s32 func_0040DDA0(const Command *command)
{
    s32 depth = 0;
    do {
        u32 flags = command->flags;
        u32 kind = flags & ~0x200;
        ++command;
        if (flags & 0x8800)
            return 1;
        if (flags & 0x20) {
            if (kind - 0x30 >= 2 && (flags & 0x1400) != 0x1000)
                continue;
            ++depth;
        } else if (kind == 0x103) {
            --depth;
        }
        if (depth <= 0)
            return 0;
    } while (1);
}
