/* cflags: -mvu0-use-vf0-vf13 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { u8 *data; s32 size; s32 tag; s32 status; } Entry;
typedef struct { u8 pad0[0x28]; s32 errors; u8 pad2C[0xD4 - 0x2C]; } Card;
typedef struct { Card c[2]; u8 pad1A8[0x1B4 - 0x1A8]; s32 current; } CardState;

extern CardState memcard_state;
s32 save_changed_chunk_count = 0;
extern s32 save_checksum_ok(u8 *);
extern s32 save_block_size(Entry *);
extern s32 libc_memcmp(const void *, const void *, s32);
extern void copy_aligned(void *, const void *, s32);

/* Copies each saved chunk back into its table entry and counts unknown, short or missing ones. */
s32 save_section_unpack(u8 *section, u8 *end, s32 index, Entry *table)
{
    s32 errors, total, i, n;
    u8 *dest, *src;

    if (save_checksum_ok(section) == 0) return 1;
    section += 8;
    errors = 0;
    total = 8;
    for (i = 0; table[i].data != 0; i++) table[i].status = 0;
    while (section < end && *(s32 *)section != -1) {
        for (i = 0; table[i].data != 0; i++) {
            if (table[i].tag == *(s32 *)section) break;
        }
        if (table[i].data != 0) {
            dest = table[i].data + index * table[i].size;
            if (((s32 *)section)[1] == table[i].size) {
                table[i].status = 1; n = table[i].size;
            } else if (((s32 *)section)[1] < table[i].size) {
                n = ((s32 *)section)[1]; table[i].status = -1;
            } else {
                table[i].status = -2; n = table[i].size;
            }
            src = section + 8;
            if (libc_memcmp(dest, src, n)) save_changed_chunk_count++;
            if (table[i].tag != 0x1770) {
                copy_aligned(dest, src, n);
                total += 8 + ((n + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)section)[1] + 3) & ~3);
            }
        } else {
            errors++;
        }
        section += 8 + ((((s32 *)section)[1] + 3) & ~3);
    }
    total += 8;
    if (total != save_block_size(table)) errors++;
    section += 8;
    for (i = 0; table[i].data != 0 && table[i].tag != *(s32 *)section; i++) {
        if (table[i].status <= 0) errors++;
    }
    memcard_state.c[memcard_state.current].errors = errors;
    return errors;
}
