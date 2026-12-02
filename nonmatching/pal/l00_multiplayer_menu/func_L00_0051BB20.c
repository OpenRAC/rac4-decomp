/* cflags: @ee29 -O2 -G0 */
/* PAL draft. BYTES 143/548 (64 words differ). The checksum and 18 mixing rounds are recovered. Pointer bases and scheduling differ in both loops.
 * Compare with: python tools/check_func.py --version pal func_L00_0051BB20 nonmatching/pal/l00_multiplayer_menu/func_L00_0051BB20.c --diff
 */
#include "common.h"

typedef struct {
    u32 words[16];
} BlockWords;

typedef struct {
    s32 pending;
    u8 partial[16];
    BlockWords checksum;
    BlockWords state;
} MenuBlockBuffer;

typedef union {
    u32 words[48];
    struct {
        BlockWords state;
        BlockWords block;
        BlockWords mixed;
    } parts;
} BlockScratch;

extern const u32 D_0049FFA8[];
extern void *func_0011A518(void *dest, s32 value, u32 size);

void func_L00_0051BB20(MenuBlockBuffer *context, u8 *block)
{
    BlockScratch scratch;
    BlockWords *state = &context->state;
    u32 *checksum = context->checksum.words;
    u32 *current = state->words;
    u32 *copy = scratch.words;
    u32 last = checksum[15];
    u32 value;
    s32 index;
    s32 round;
    s32 remaining;
    u32 *words;

    for (index = 0; index < 16; index++) {
        u32 byte = block[index];
        u32 previous = *current++;

        copy[0] = previous;
        copy[16] = byte;
        copy[32] = byte ^ previous;
        *checksum ^= D_0049FFA8[byte ^ last];
        last = *checksum++;
        copy++;
    }

    value = 0;
    round = 0;
    do {
        words = scratch.words;
        remaining = 40;
        do {
            value = words[0] ^= D_0049FFA8[value];
            value = words[1] ^= D_0049FFA8[value];
            value = words[2] ^= D_0049FFA8[value];
            value = words[3] ^= D_0049FFA8[value];
            value = words[4] ^= D_0049FFA8[value];
            value = words[5] ^= D_0049FFA8[value];
            value = words[6] ^= D_0049FFA8[value];
            value = words[7] ^= D_0049FFA8[value];
            words += 8;
            remaining -= 8;
        } while (remaining >= 0);
        value = (value + round) & 0xFF;
        round++;
    } while (round < 18);

    *state = scratch.parts.state;
    func_0011A518(&scratch, 0, sizeof(scratch));
}
