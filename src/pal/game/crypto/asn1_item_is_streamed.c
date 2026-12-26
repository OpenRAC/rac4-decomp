/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u32 flags;
    u8 pad04[0x10];
} Command;

/* Find the flagged command before reaching the end of the current block. */
s32 asn1_item_is_streamed(const Command *command)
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
