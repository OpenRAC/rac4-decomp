/* Not matching yet: SIZE ours 596 / disc 652. Chunk scan and status accounting keep fewer temporaries and schedule branches differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00468E58 nonmatching/game/func_00468E58.c --diff
 */
#include "common.h"

typedef struct { u8 *data; s32 size; s32 id; s32 status; } Entry;
typedef struct { s32 id; s32 size; u8 data[0]; } Chunk;

extern u8 D_00171948[];
extern s32 D_0021F170;
extern s32 func_00468C38(const s32 *);
extern s32 func_00468B40(s32 *);
extern s32 func_0011A2DC(const void *, const void *, s32);
extern void func_00453718(void *, const void *, s32);

/* Compare the chunks against the selected state, then copy recognized chunks. */
s32 func_00468E58(const s32 *packet, const u8 *end, s32 slot, Entry *entries)
{
    const Chunk *chunk;
    Entry *entry;
    s32 differences = 0;
    s32 size = 8;

    if (!func_00468C38(packet)) {
        return 1;
    }
    chunk = (const Chunk *)(packet + 2);
    for (entry = entries; entry->data; ++entry) {
        entry->status = 0;
    }
    while ((const u8 *)chunk < end && chunk->id != -1) {
        for (entry = entries; entry->data && entry->id != chunk->id; ++entry) {
        }
        if (entry->data) {
            u8 *dst = entry->data + slot * entry->size;
            s32 length;
            if (entry->size == chunk->size) {
                length = entry->size;
                entry->status = 1;
            } else if (chunk->size < entry->size) {
                length = chunk->size;
                entry->status = -1;
            } else {
                length = entry->size;
                entry->status = -2;
            }
            if (func_0011A2DC(dst, chunk->data, length)) {
                ++D_0021F170;
            }
            if (entry->id != 6000) {
                func_00453718(dst, chunk->data, length);
            } else {
                length = chunk->size;
            }
            size += 8 + ((length + 3) & ~3);
        } else {
            ++differences;
        }
        chunk = (const Chunk *)(chunk->data + ((chunk->size + 3) & ~3));
    }
    if (size + 8 != func_00468B40((s32 *)entries)) {
        ++differences;
    }
    for (entry = entries; entry->data && entry->id != *(const s32 *)chunk->data; ++entry) {
        if (entry->status <= 0) {
            ++differences;
        }
    }
    *(s32 *)(D_00171948 + 0x28 + *(s32 *)(D_00171948 + 0x1B4) * 0xD4) = differences;
    return differences;
}
