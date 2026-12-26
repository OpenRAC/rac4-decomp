#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[2];
    u8 word[2];
    u8 pad04[2];
    u8 header[2];
    u8 pad08[0xC];
} InputRecord;

typedef struct {
    InputRecord records[4];
    u8 tail[0x11];
} InputPacket;

extern u8 remote_input_default_record[];
extern void copy_aligned(void *, const void *, u32);
extern s32 bits_read(u8 *buf, s32 *bitpos, u8 nbits);
extern f32 func_00135770(f32);

/* Decode the four records in place. The first word starts at 0xFFFF.
 * A changed word uses up to three bit flips or four literal nibbles.
 * The return value excludes the 17 bytes copied after the records. */
s32 net_unpack_input_records(u32 flags, void *data)
{
    InputPacket *out = data;
    u8 mask = flags;
    u8 buf[0x30];
    u16 value;
    s32 bitPos;
    s32 previousWord;
    s32 decoded;
    s32 changes;
    s32 startBit;
    s32 finished;
    s32 bytes;
    u8 *bits;

    copy_aligned(buf, out, 0x30);
    copy_aligned(&out->records[0], remote_input_default_record, 0x14);
    copy_aligned(&out->records[1], remote_input_default_record, 0x14);
    copy_aligned(&out->records[2], remote_input_default_record, 0x14);
    copy_aligned(&out->records[3], remote_input_default_record, 0x14);
    copy_aligned(out->records[0].header, &buf[0], 2);
    copy_aligned(out->records[1].header, &buf[2], 2);
    copy_aligned(out->records[2].header, &buf[4], 2);
    copy_aligned(out->records[3].header, &buf[6], 2);

    bits = buf + 8;
    previousWord = 0xFFFF;
    bitPos = 0;
    value = previousWord;

    decoded = 0;
    while (decoded < 4) {
        const s32 slot = decoded;

        if (decoded > 0) {
            const s32 previousSlot = decoded - 1;
            const InputRecord *previous = &out->records[previousSlot];

            previousWord = previous->word[0] | (previous->word[1] << 8);
        } else {
            bitPos = 0;
        }
        value = previousWord;
        if ((mask >> slot) & 1) {
            startBit = bitPos;
            changes = 0;
            do {
                changes++;
                value ^= 1 << bits_read(bits, &bitPos, 4);
                finished = bits_read(bits, &bitPos, 1) != 0;
            } while (!finished && changes < 3);
            if (changes == 3 && !finished) {
                bitPos = startBit;
                value = 0;
                value |= bits_read(bits, &bitPos, 4) << 12;
                bits_read(bits, &bitPos, 1);
                value |= bits_read(bits, &bitPos, 4) << 8;
                bits_read(bits, &bitPos, 1);
                value |= bits_read(bits, &bitPos, 4) << 4;
                bits_read(bits, &bitPos, 1);
                value |= bits_read(bits, &bitPos, 4);
            }
        }
        copy_aligned(out->records[slot].word, &value, 2);
        decoded = slot + 1;
    }

    bytes = (s32)func_00135770(bitPos * 0.125f) + 8;
    copy_aligned(out->tail, buf + bytes, 0x11);
    return bytes;
}
